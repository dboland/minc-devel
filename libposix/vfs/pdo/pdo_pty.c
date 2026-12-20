/*
 * Copyright (c) 2026 Daniel Boland <dboland@xs4all.nl>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the copyright holders nor the names of its 
 *    contributors may be used to endorse or promote products derived 
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS 
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF 
 * THE POSSIBILITY OF SUCH DAMAGE.
 *
 */

#include <winbase.h>

/****************************************************/

BOOL 
pty_TIOCGWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = con_TIOCGWINSZ(Terminal, WinSize);
			break;
		case FS_TYPE_PDO:
			*WinSize = Terminal->WinSize;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
pty_TIOCSWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = con_TIOCSWINSZ(Terminal, WinSize);
			break;
		case FS_TYPE_PDO:
			Terminal->WinSize = *WinSize;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
pty_TIOCSETA(WIN_TTY *Terminal, BSD_TERMIO *Attribs)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = con_TIOCSETA(Terminal, Attribs);
			break;
		case FS_TYPE_PDO:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(TRUE);
}
BOOL 
pty_TIOCFLUSH(WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = con_TIOCFLUSH(Terminal);
			break;
		case FS_TYPE_PDO:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
pty_TIOCDRAIN(WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = con_TIOCDRAIN(Terminal);
			break;
		case FS_TYPE_PDO:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
pty_PTMGET(WIN_TTY *Terminal, WIN_DEVICE *Device, BSD_PTMGET *Result)
{
	BOOL bResult = FALSE;
	SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, TRUE};

	if (!Terminal){
		return(FALSE);
	}else if (CreatePipe(&Device->Input, &Device->Output, &sa, WIN_MAX_INPUT)){
		Device->Event = CreateEvent(&sa, FALSE, FALSE, NULL);
		Device->Index = Terminal->Index;
		win_strlcpy(Result->MName, Device->Name, 16);
		win_strlcpy(Result->SName, Terminal->Name, 16);
		bResult = TRUE;
	}else{
		WIN_ERR("CreatePipe(): %s\n", win_strerror(GetLastError()));
	}
	return(bResult);
}
BOOL 
pty_TIOCSCTTY(WIN_TTY *Terminal, WIN_DEVICE *Device)
{
	BOOL bResult = FALSE;
	HANDLE hOutput = NULL;
	SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, TRUE};

	if (!Terminal){
		return(FALSE);
	}else if (CreatePipe(&Terminal->Input, &hOutput, &sa, WIN_MAX_INPUT)){
		Terminal->Event = Device->Event;
		/* cross-connect the outputs */
		Terminal->Output = Device->Output;
		Device->Output = hOutput;
//		Device->FSType = FS_TYPE_TERMINAL;
//vfs_ktrace(L"pty_TIOCSCTTY", STRUCT_TTY, Terminal);
		bResult = TRUE;
	}else{
		WIN_ERR("CreatePipe(): %s\n", win_strerror(GetLastError()));
	}
	return(bResult);
}

/****************************************************/

BOOL 
pty_poll(HANDLE Handle, BSD_POLLFD *Info, DWORD *Result)
{
	BOOL bResult = TRUE;
	DWORD dwAvail = 0;
	SHORT sResult = BSD_POLLERR;
	SHORT sMask = Info->Events | BSD_POLLIGNORE;
	DWORD dwMessage = 0;

	if (!PeekNamedPipe(Handle, NULL, 0, NULL, &dwAvail, &dwMessage)){
		bResult = FALSE;
	}else if (dwAvail || dwMessage){
		sResult = BSD_POLLIN;
	}else{
		sResult = BSD_POLLOUT;
	}
	if (Info->Result = sResult & sMask){
		*Result += 1;
	}
	return(bResult);
}
BOOL 
pty_read(WIN_TASK *Task, WIN_TTY *Terminal, LPSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = input_read(Task, Terminal->Input, Buffer, Size, Result);
			break;
		case FS_TYPE_PDO:
			bResult = ReadFile(Terminal->Input, Buffer, Size, Result, &ovl);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
pty_write(WIN_TTY *Terminal, LPCSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
			bResult = screen_write(Terminal->Output, Buffer, Size, Result);
			break;
		case FS_TYPE_PDO:
			bResult = WriteFile(Terminal->Output, Buffer, Size, Result, &ovl);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}

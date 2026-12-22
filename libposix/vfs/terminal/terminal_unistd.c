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
TTYGetString(WIN_TASK *Task, WIN_TTY *Terminal, LPSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};
	DWORD dwCount;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = input_read(Terminal->Input, Buffer, Size, Result);
			break;
		case DEV_TYPE_PTY:	/* PTY slave */
			bResult = pty_read(Terminal, Buffer, Size, Result);
			break;
		case DEV_TYPE_PCCOM:
			bResult = ReadFile(Terminal->Input, Buffer, Size, Result, &ovl);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
TTYPutString(WIN_TTY *Terminal, LPCSTR Buffer, DWORD Size)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};
	DWORD dwCount;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = screen_write(Terminal->Output, Buffer, Size, &dwCount);
			break;
		case DEV_TYPE_PTY:	/* PTY slave */
			bResult = pty_write(Terminal, Buffer, Size, &dwCount);
			break;
		case DEV_TYPE_PCCOM:
			bResult = WriteFile(Terminal->Output, Buffer, Size, &dwCount, &ovl);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
TTYLineFeed(WIN_TTY *Terminal, BSD_TERMIO *Attribs)
{
	UINT oFlags = Attribs->OFlags;
//	UINT lFlags = Attribs->LFlags;
	UINT uiFlags = BSD_OPOST | BSD_ONLCR;
	DWORD dwCount;
	BOOL bResult;

	if ((oFlags & uiFlags) == uiFlags){		/* ssh.exe */
		bResult = TTYPutString(Terminal, "\r\n", 2);
	}else{
		bResult = TTYPutString(Terminal, "\n", 1);
	}
	return(bResult);
}
BOOL 
TTYCarriageReturn(WIN_TTY *Terminal, BSD_TERMIO *Attribs)
{
	BOOL bResult;
	UINT uiFlags = BSD_OPOST | BSD_OCRNL;
	DWORD dwCount;

	if ((Attribs->OFlags & uiFlags) == uiFlags){
		bResult = TTYPutString(Terminal, "\n", 1);
	}else{
		bResult = TTYPutString(Terminal, "\r", 1);
	}
	return(bResult);
}

/****************************************************/

BOOL 
tty_read(WIN_TASK *Task, WIN_TTY *Terminal, LPSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = TRUE;
	UINT uiFlags = Terminal->Attribs.IFlags;
	DWORD dwResult = 0;
	LONG lSize;
	UCHAR C;

	if (!TTYGetString(Task, Terminal, Buffer, Size, &lSize)){
		return(FALSE);
	}else while (lSize--){
		C = *Buffer;
		if (C == CC_CR){
			if (uiFlags & BSD_ICRNL){	/* ftp.exe */
				*Buffer = CC_NL;
			}
		}
		Buffer++;
		dwResult++;
	}
	*Result = dwResult;
	return(bResult);
}
BOOL 
tty_write(WIN_TTY *Terminal, LPCSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = TRUE;
	DWORD dwCount = 0;
	HANDLE hOutput = Terminal->Output;
	LONG lSize = Size;
	DWORD dwResult = 0;
	BSD_TERMIO *pwAttribs = &Terminal->Attribs;
	CHAR szBuffer[WIN_MAX_INPUT];
	UCHAR C;	/* 8-bit multibyte! */

	while (lSize > 0){
		C = Buffer[dwCount];
		if (C < 16){
			TTYPutString(Terminal, Buffer, dwCount);
			Buffer += dwCount;
			dwCount = 0;
			if (C == CC_NL){
				TTYLineFeed(Terminal, pwAttribs);
				Buffer++;
			}else if (C == CC_CR){
				TTYCarriageReturn(Terminal, pwAttribs);
				Buffer++;
			}else{
				dwCount++;
			}
		}else{
			dwCount++;
		}
		dwResult++;
		lSize--;
	}
	if (!TTYPutString(Terminal, Buffer, dwCount)){
		bResult = FALSE;
	}
	*Result = dwResult;
	return(bResult);
}
BOOL 
tty_revoke(WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	/* When shutting down, the halt program tries to revoke the 
	 * console. This puts init in panic mode, making getty try
	 * to reclaim it, leaving the two of them fighting over it.
	 * The console is owned by init. Basta.
	 */
	switch (Terminal->FSType){
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = pdo_revoke(DEVICE(Terminal->DeviceId), Terminal);
			break;
		default:
			SetLastError(ERROR_BAD_DEVICE);
	}
	return(bResult);
}

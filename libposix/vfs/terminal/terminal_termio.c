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
tty_TIOCGWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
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
tty_TIOCSWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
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
tty_TIOCSETA(WIN_TTY *Terminal, BSD_TERMIO *Attribs)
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
	return(bResult);
}
BOOL 
tty_TIOCFLUSH(WIN_TTY *Terminal)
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
tty_TIOCDRAIN(WIN_TTY *Terminal)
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
tty_TIOCSCTTY(WIN_TTY *Terminal, WIN_DEVICE *Device)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
//			bResult = con_TIOCSCTTY(Terminal, Device);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSCTTY(Terminal, Device);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}

/****************************************************/

BOOL 
tty_TIOCGPGRP(WIN_TTY *Terminal, UINT *Result)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_PDO:
			*Result = Terminal->GroupId;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSPGRP(WIN_TTY *Terminal, UINT GroupId)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_PDO:
			Terminal->GroupId = GroupId;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCGFLAGS(WIN_TTY *Terminal, UINT *Result)
{
	BOOL bResult = FALSE;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_PDO:
			*Result = Terminal->Flags & 0xFFFF;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSFLAGS(WIN_TTY *Terminal, UINT Flags)
{
	BOOL bResult = FALSE;
	DWORD dwFlags = Terminal->Flags & 0xFFFF0000;

	switch (Terminal->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_PDO:
			Terminal->Flags = dwFlags | Flags;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}

/*
 * Copyright (c) 2016 Daniel Boland <dboland@xs4all.nl>.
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

#define BSD_TTYDEFCHARS	BSD_CEOF, BSD_CEOL, BSD_CEOL, BSD_CERASE, BSD_CWERASE, BSD_CKILL, \
	BSD_CREPRINT, BSD_POSIX_VDISABLE, BSD_CINTR, BSD_CQUIT,  BSD_CSUSP,  BSD_CDSUSP, \
	BSD_CSTART, BSD_CSTOP,  BSD_CLNEXT, BSD_CDISCARD, BSD_CMIN, BSD_CTIME, \
	BSD_CSTATUS, BSD_POSIX_VDISABLE

BSD_TERMIO __TTYDefaults = {BSD_TTYDEF_IFLAG, BSD_TTYDEF_OFLAG, BSD_TTYDEF_CFLAG, 
	BSD_TTYDEF_LFLAG, {BSD_TTYDEFCHARS}, BSD_TTYDEF_SPEED, BSD_TTYDEF_SPEED
};

/****************************************************/

BOOL 
tty_TIOCGWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCGWINSZ(Terminal, WinSize);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCGWINSZ(Terminal, WinSize);
			break;
		case DEV_TYPE_PCCOM:
			*WinSize = Terminal->WinSize;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSWINSZ(WIN_TTY *Terminal, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCSWINSZ(Terminal, WinSize);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSWINSZ(Terminal, WinSize);
			break;
		case DEV_TYPE_PCCOM:
			Terminal->WinSize = *WinSize;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
tty_TIOCDRAIN(WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCDRAIN(Terminal);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCDRAIN(Terminal);
			break;
		case DEV_TYPE_PCCOM:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
tty_TIOCFLUSH(WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCFLUSH(Terminal);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCFLUSH(Terminal);
			break;
		case DEV_TYPE_PCCOM:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSETA(WIN_TTY *Terminal, BSD_TERMIO *Attribs)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCSETA(Terminal, Attribs);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSETA(Terminal, Attribs);
			break;
		case DEV_TYPE_PCCOM:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
tty_TIOCGPGRP(WIN_TTY *Terminal, UINT *Result)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
		case DEV_TYPE_PTY:
		case DEV_TYPE_PCCOM:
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

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
		case DEV_TYPE_PTY:
		case DEV_TYPE_PCCOM:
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

	switch (Terminal->DeviceType){
		case DEV_TYPE_PCCOM:
			*Result = Terminal->Attribs.CFlags;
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
	UINT uiFlags = Terminal->Attribs.CFlags & 0xFFFF;

	switch (Terminal->DeviceType){
		case DEV_TYPE_PCCOM:
			Terminal->Attribs.CFlags = uiFlags | Flags;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}

/****************************************************/

BOOL 
tty_open(WIN_TTY *Terminal, WIN_FLAGS *Flags, WIN_VNODE *Result)
{
	Result->DeviceType = Terminal->DeviceType;
	Result->DeviceId = Terminal->DeviceId;
	Result->Index = Terminal->Index;
	Result->Event = Terminal->Event;
	Result->FSType = FS_TYPE_TERMINAL;
	return(TRUE);
}
WIN_TTY *
tty_attach(WIN_VNODE *Node)
{
	DWORD dwIndex = 0;
	WIN_TTY *pwTerminal = __Terminals;

	while (dwIndex < WIN_TTY_MAX){
		if (!pwTerminal->Flags){
			pwTerminal->Flags = TIOCFLAG_ACTIVE;
			pwTerminal->Index = dwIndex;
			pwTerminal->FSType = Node->FSType;
			pwTerminal->DeviceType = Node->DeviceType;
			pwTerminal->DeviceId = Node->DeviceId;
			pwTerminal->Attribs = __TTYDefaults;
			pwTerminal->Window = GetActiveWindow();
			_itoa(dwIndex, win_stpcpy(pwTerminal->Name, "tty"), 10);
			Node->FSType = FS_TYPE_TERMINAL;
			Node->Index = dwIndex;
			return(pwTerminal);
		}
		dwIndex++;
		pwTerminal++;
	}
	SetLastError(ERROR_NOT_ENOUGH_MEMORY);
	return(NULL);
}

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

/****************************************************/

BOOL 
tty_TIOCGWINSZ(WIN_VNODE *Node, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCGWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCGWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		case DEV_TYPE_SCREEN:
			bResult = screen_TIOCGWINSZ(Node->Handle, WinSize);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSWINSZ(WIN_VNODE *Node, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCSWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		case DEV_TYPE_SCREEN:
			bResult = screen_TIOCSWINSZ(Node->Handle, WinSize);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCDRAIN(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCDRAIN(TERMINAL(Node->Index));
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCDRAIN(TERMINAL(Node->Index));
			break;
		case DEV_TYPE_SCREEN:
			bResult = TRUE;		/* CONOUT$ not buffered */
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCFLUSH(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCFLUSH(TERMINAL(Node->Index));
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCFLUSH(TERMINAL(Node->Index));
			break;
		case DEV_TYPE_INPUT:
			bResult = input_TIOCFLUSH(Node->Handle);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSETA(WIN_VNODE *Node, BSD_TERMIO *Attribs, BOOL Flush, BOOL Drain)
{
	BOOL bResult = FALSE;

	if (Drain){
		tty_TIOCDRAIN(Node);
	}
	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCSETA(TERMINAL(Node->Index), Attribs);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSETA(TERMINAL(Node->Index), Attribs);
			break;
		case DEV_TYPE_INPUT:
			bResult = input_TIOCSETA(Node->Handle, Attribs);
			break;
		case DEV_TYPE_SCREEN:
			bResult = screen_TIOCSETA(Node->Handle, Attribs);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	if (Flush){
		tty_TIOCFLUSH(Node);
	}
	return(TRUE);
}
BOOL 
tty_TIOCGETA(WIN_VNODE *Node, BSD_TERMIO *Attribs)
{
	BOOL bResult = FALSE;

	switch (Node->DeviceType){
		case DEV_TYPE_CONSOLE:
		case DEV_TYPE_PTY:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSCTTY(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	/* The Windows Console is considered to be a pseudo terminal,
	 * unless a custom terminal emulator like MinTTY requests one
	 * via the PTMGET mechanism.
	 */
	switch (Node->FSType){
		case FS_TYPE_PDO:
			bResult = pdo_TIOCSCTTY(DEVICE(Node->DeviceId), tty_attach(Node));
			break;
		case FS_TYPE_TERMINAL:
			bResult = pty_TIOCSCTTY(TERMINAL(Node->Index), DEVICE(Node->DeviceId));
			break;
		default:
			SetLastError(ERROR_BAD_DEVICE);
	}
	return(bResult);
}
BOOL 
tty_PTMGET(WIN_VNODE *Node, BSD_PTMGET *Result)
{
	BOOL bResult = FALSE;

	/* Attach the line discipline on the fly, saving us hundreds of
	 * lines of unreadable code.
	 */
	switch (Node->FSType){
		case FS_TYPE_PDO:
			bResult = pty_PTMGET(tty_attach(Node), DEVICE(Node->DeviceId), Result);
			break;
		default:
			SetLastError(ERROR_BAD_DEVICE);
	}
	return(bResult);
}
BOOL 
tty_TIOCGPGRP(WIN_VNODE *Node, UINT *Result)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_TERMINAL:
			*Result = __Terminals[Node->Index].GroupId;
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
tty_TIOCSPGRP(WIN_VNODE *Node, UINT GroupId)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:
		case FS_TYPE_TERMINAL:
			__Terminals[Node->Index].GroupId = GroupId;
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

	if (!Terminal->Flags){
		SetLastError(ERROR_CTX_NOT_CONSOLE);
	}else{
		*Result = Terminal->Flags & 0xFFFF;
		bResult = TRUE;
	}
	return(bResult);
}
BOOL 
tty_TIOCSFLAGS(WIN_TTY *Terminal, UINT Flags)
{
	BOOL bResult = FALSE;
	DWORD dwFlags = Terminal->Flags & 0xFFFF0000;

	if (!Terminal->Flags){
		SetLastError(ERROR_CTX_NOT_CONSOLE);
	}else{
		Terminal->Flags = dwFlags | Flags;
		bResult = TRUE;
	}
	return(bResult);
}

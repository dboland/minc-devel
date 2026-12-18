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
vfs_TIOCGWINSZ(WIN_VNODE *Node, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:			/* stty.exe */
			bResult = char_TIOCGWINSZ(Node, WinSize);
			break;
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCGWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCSWINSZ(WIN_VNODE *Node, BSD_WINSIZE *WinSize)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:
			bResult = char_TIOCSWINSZ(Node, WinSize);
			break;
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCSWINSZ(TERMINAL(Node->Index), WinSize);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCGETA(WIN_VNODE *Node, BSD_TERMIO *Attribs)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_PDO:
		case FS_TYPE_CHAR:
		case FS_TYPE_TERMINAL:
			bResult = TRUE;
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCFLUSH(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:
			bResult = char_TIOCFLUSH(Node);
			break;
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCFLUSH(TERMINAL(Node->Index));
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCDRAIN(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	switch (Node->FSType){
		case FS_TYPE_CHAR:
			bResult = char_TIOCDRAIN(Node);
			break;
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCDRAIN(TERMINAL(Node->Index));
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCSETA(WIN_VNODE *Node, BSD_TERMIO *Attribs, BOOL Flush, BOOL Drain)
{
	BOOL bResult = FALSE;

	if (Drain){
		vfs_TIOCDRAIN(Node);
	}
	switch (Node->FSType){
		case FS_TYPE_CHAR:			/* nano.exe */
			bResult = char_TIOCSETA(Node, Attribs);
			break;
		case FS_TYPE_PDO:
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCSETA(TERMINAL(Node->Index), Attribs);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	if (Flush){
		vfs_TIOCFLUSH(Node);
	}
	return(bResult);
}
BOOL 
vfs_TIOCSCTTY(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	/* The Windows Console is considered to be a pseudo terminal,
	 * unless a custom terminal emulator like MinTTY requests one
	 * via the PTMGET mechanism.
	 */
//vfs_ktrace(L"vfs_TIOCSCTTY", STRUCT_VNODE, Node);
	switch (Node->FSType){
		case FS_TYPE_PDO:
			bResult = con_TIOCSCTTY(tty_attach(Node), DEVICE(Node->DeviceId));
			break;
		case FS_TYPE_TERMINAL:
			bResult = tty_TIOCSCTTY(TERMINAL(Node->Index), DEVICE(Node->DeviceId));
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_PTMGET(WIN_VNODE *Node, BSD_PTMGET *Result)
{
	BOOL bResult = FALSE;

	/* Attach the line discipline on the fly, saving us hundreds of
	 * lines of unreadable code.
	 */
//vfs_ktrace(L"vfs_PTMGET", STRUCT_VNODE, Node);
	switch (Node->FSType){
		case FS_TYPE_PDO:
			bResult = pty_PTMGET(tty_attach(Node), DEVICE(Node->DeviceId), Result);
			break;
		default:
			SetLastError(ERROR_CTX_NOT_CONSOLE);
	}
	return(bResult);
}
BOOL 
vfs_TIOCGPGRP(WIN_VNODE *Node, UINT *Result)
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
vfs_TIOCSPGRP(WIN_VNODE *Node, UINT GroupId)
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
vfs_TIOCGFLAGS(WIN_TTY *Terminal, UINT *Result)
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
vfs_TIOCSFLAGS(WIN_TTY *Terminal, UINT Flags)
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

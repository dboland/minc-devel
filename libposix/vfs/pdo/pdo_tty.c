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

#define WIN_TTYDEFCHARS	WIN_CEOF, WIN_CEOL, WIN_CEOL, WIN_CERASE, WIN_CWERASE, WIN_CKILL, \
	WIN_CREPRINT, WIN_POSIX_VDISABLE, WIN_CINTR, WIN_CQUIT,  WIN_CSUSP,  WIN_CDSUSP, \
	WIN_CSTART, WIN_CSTOP,  WIN_CLNEXT, WIN_CDISCARD, WIN_CMIN, WIN_CTIME, \
	WIN_CSTATUS, WIN_POSIX_VDISABLE

WIN_TERMIO __TTYDefaults = {WIN_TTYDEF_IFLAG, WIN_TTYDEF_OFLAG, WIN_TTYDEF_CFLAG, 
	WIN_TTYDEF_LFLAG, {WIN_TTYDEFCHARS}, WIN_TTYDEF_SPEED, WIN_TTYDEF_SPEED
};

/****************************************************/

BOOL 
tty_open(WIN_TTY *Terminal, WIN_FLAGS *Flags, WIN_VNODE *Result)
{
	Result->DeviceType = Terminal->DeviceType;
	Result->DeviceId = Terminal->DeviceId;
	Result->Index = Terminal->Index;
	Result->Event = Terminal->Event;
	Result->FSType = Terminal->FSType;
//vfs_ktrace(L"tty_open", STRUCT_VNODE, Result);
	return(TRUE);
}
WIN_TTY * 
tty_attach(WIN_DEVICE *Device)
{
	DWORD dwIndex = 0;
	WIN_TTY *pwTerminal = __Terminals;

	while (dwIndex < WIN_TTY_MAX){
		if (!pwTerminal->Flags){
			pwTerminal->Flags = TIOCFLAG_ACTIVE;
			pwTerminal->Index = dwIndex;
			pwTerminal->DeviceType = Device->DeviceType;
			pwTerminal->DeviceId = Device->DeviceId;
			pwTerminal->Attribs = __TTYDefaults;
			pwTerminal->Window = GetActiveWindow();
			_itoa(dwIndex, win_stpcpy(pwTerminal->Name, "tty"), 10);
			Device->Index = dwIndex;
			return(pwTerminal);
		}
		dwIndex++;
		pwTerminal++;
	}
	SetLastError(ERROR_NOT_ENOUGH_MEMORY);
	return(NULL);
}

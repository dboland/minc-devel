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
pdo_TIOCSCTTY(WIN_DEVICE *Device, WIN_TTY *Terminal)
{
	BOOL bResult = FALSE;

	switch (Terminal->DeviceType){
		case DEV_TYPE_CONSOLE:
			bResult = con_TIOCSCTTY(Terminal, Device);
			break;
		case DEV_TYPE_PTY:
			bResult = pty_TIOCSCTTY(Terminal, Device);
			break;
		case DEV_TYPE_PCCOM:
			bResult = pccom_TIOCSCTTY(Terminal, Device);
			break;
		default:
			SetLastError(ERROR_BAD_DEVICE);
	}
	return(bResult);
}
BOOL 
pdo_PTMGET(WIN_DEVICE *Device, WIN_TTY *Terminal, BSD_PTMGET *Result)
{
	BOOL bResult = FALSE;
	SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, TRUE};

	if (!Terminal){
		return(FALSE);
	}else if (CreatePipe(&Device->Input, &Device->Output, &sa, WIN_MAX_INPUT)){
		Device->Event = CreateEvent(&sa, FALSE, FALSE, NULL);
		Device->Index = Terminal->Index;
		Terminal->FSType = FS_TYPE_TERMINAL;	/* ioctl(TIOCSCTTY) */
		win_strlcpy(Result->MName, Device->Name, 16);
		win_strlcpy(Result->SName, Terminal->Name, 16);
		bResult = TRUE;
	}else{
		WIN_ERR("CreatePipe(): %s\n", win_strerror(GetLastError()));
	}
	return(bResult);
}
BOOL 
pdo_TIOCGFLAGS(WIN_DEVICE *Device, UINT *Result)
{
	BOOL bResult = FALSE;

	switch (Device->DeviceType){
		case DEV_TYPE_CONSOLE:
		case DEV_TYPE_PTY:
		case DEV_TYPE_PCCOM:
			*Result = Device->Flags;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
pdo_TIOCSFLAGS(WIN_DEVICE *Device, UINT Flags)
{
	BOOL bResult = FALSE;

	switch (Device->DeviceType){
		case DEV_TYPE_CONSOLE:
		case DEV_TYPE_PTY:
		case DEV_TYPE_PCCOM:
			Device->Flags = Flags;
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
//vfs_ktrace(L"pdo_TIOCSFLAGS", STRUCT_DEVICE, Device);
	return(bResult);
}

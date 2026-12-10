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
pccom_TIOCSCTTY(WIN_TTY *Terminal, WIN_DEVICE *Device, WIN_TASK *Task)
{
	BOOL bResult = FALSE;
	HANDLE hResult;
	SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, FALSE};
	WCHAR szPath[MAX_PATH] = L"\\\\.\\";
	ACCESS_MASK amAccess = GENERIC_READ | GENERIC_WRITE;

	/* Opening COM ports with attributes, other than zero,
	 * yields ERROR_ACCESS_DENIED.
	 */
	hResult = CreateFileW(win_wcscat(szPath, Device->DosPath), amAccess, 0, 
		&sa, OPEN_EXISTING, 0, NULL);
	if (hResult != INVALID_HANDLE_VALUE){
		Terminal->Input = hResult;
		Terminal->Output = hResult;
		Terminal->Event = CreateEvent(&sa, FALSE, FALSE, NULL);
		Terminal->FSType = FS_TYPE_CHAR;
//		Device->FSType = FS_TYPE_CHAR;
		Task->Flags |= WIN_PS_CONTROLT;
		Task->TerminalId = Terminal->Index;
		bResult = TRUE;
	}else{
		WIN_ERR("pccom_TIOCSCTTY(%ls): %s\n", szPath, win_strerror(GetLastError()));
	}
	return(bResult);
}
BOOL 
pccom_read(WIN_TTY *Terminal, LPSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};

	if (ReadFile(Terminal->Input, Buffer, Size, Result, &ovl)){
		bResult = TRUE;
	}
	return(bResult);
}
BOOL 
pccom_write(WIN_TTY *Terminal, LPCSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = TRUE;
	OVERLAPPED ovl = {0, 0, 0, 0, Terminal->Event};

	if (WriteFile(Terminal->Output, Buffer, Size, Result, &ovl)){
		bResult = TRUE;
	}
	return(bResult);
}

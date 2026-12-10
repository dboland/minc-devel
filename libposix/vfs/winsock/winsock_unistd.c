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

#include <mswsock.h>

/****************************************************/

BOOL 
ws2_close(WIN_VNODE *Node)
{
	BOOL bResult = FALSE;

	/* closesocket() hangs on duplicates (login.exe). This occurs
	 * when other threads are doing ReadFile().
	 */
	if (!WSASetEvent(Node->Event)){
		WIN_ERR("WSASetEvent(%d): %s\n", Node->Event, win_strerror(WSAGetLastError()));
	}else if (!WSACloseEvent(Node->Event)){
		WIN_ERR("WSACloseEvent(%d): %s\n", Node->Event, win_strerror(WSAGetLastError()));
	}else if (SOCKET_ERROR != closesocket(Node->Socket)){
		ZeroMemory(Node, sizeof(WIN_VNODE));
		bResult = TRUE;
	}
	return(bResult);
}
BOOL 
ws2_read(WIN_TASK *Task, WIN_VNODE *Node, LPSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Node->Event};

	/* Below fallback shouldn't be necessary. The whole point
	 * of leaving a socket blocked is to be able to simply read()
	 * and write() on it.
	 */
	if (ReadFile(Node->Handle, Buffer, Size, Result, &ovl)){
		bResult = TRUE;
	}else if (ERROR_IO_PENDING == GetLastError()){		/* ReactOS */
		bResult = GetOverlappedResult(Node->Handle, &ovl, Result, TRUE);
	}
	return(bResult);
}
BOOL 
ws2_write(WIN_VNODE *Node, LPCSTR Buffer, DWORD Size, DWORD *Result)
{
	BOOL bResult = FALSE;
	OVERLAPPED ovl = {0, 0, 0, 0, Node->Event};

	if (WriteFile(Node->Handle, Buffer, Size, Result, &ovl)){
		bResult = TRUE;
	}else if (ERROR_IO_PENDING == GetLastError()){		/* ReactOS */
		bResult = GetOverlappedResult(Node->Handle, &ovl, Result, TRUE);
	}
	return(bResult);
}

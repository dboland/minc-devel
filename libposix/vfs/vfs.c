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

/* exclude msvcrt.dll/ws2_32.dll headers */
#define WIN32_LEAN_AND_MEAN

/* iphlpapi.h */
#define _WIN32_WINNT	_WIN32_WINNT_WINXP

/* ddk/winddk.h: prevent __declspec(dllimport) decoration */
#define NTOSAPI		

#include <winsock2.h>
#include <iphlpapi.h>	/* Win32 network api */
#include <accctrl.h>	/* SE_OBJECT_TYPE */
#include <winerror.h>

#include <ddk/ntapi.h>

#include "win/ntdll.h"
#include "win_posix.h"
#include "msvc_posix.h"
#include "vfs_types.h"
#include "ws2_types.h"
#include "char_types.h"
#include "shell_types.h"
#include "arch_types.h"

#define WIN_ERR			msvc_printf
#define OBJECT_NAME(name)	"Local\\MinC_" VERSION "_" name

extern WIN_GLOBALS 	*__Globals;
extern SID8 		*__SidMachine;
extern LARGE_INTEGER	*__Frequency;

extern SID8 SidSystem;
extern SID8 SidAdmins;
extern SID8 SidEveryone;
extern SID8 SidAuthenticated;
extern SID8 SidUsers;
extern SID8 SidGuests;
extern SID8 SidBuiltin;
extern SID8 SidNull;

HANDLE 		__Shared;
WIN_SIGPROC	__SignalProc;
HANDLE		__Interrupt;
HANDLE		__PipeEvent;
SEQUENCE 	__ANSI_BUF;
CHAR		__INPUT_BUF[WIN_MAX_INPUT + 2];
UCHAR 		__Char;
HGLOBAL		__Lock;			/* Clipboard lock */
DWORD		__ThreadCount;
DWORD 		__TlsIndex;
DWORD		__Index;		/* index into input buffer */
SID8 		__UserSid;		/* initial user id */
SID8 		__GroupSid;		/* initial group id */

WIN_SESSION	*__Session;
WIN_TASK	*__Tasks;
WIN_DEV_CLASS	*__Devices;
WIN_TTY		*__Terminals;
WIN_MOUNT	*__Mounts;
WIN_PSTRING	*__Strings;
WIN_TTY 	*__CTTY;
CHAR 		*__Escape;
CHAR		*__Input = __INPUT_BUF;
CONST WCHAR	*__Clipboard;		/* Clipboard buffer */
WIN_VNODE_LIST	*__Nodes;
WIN_TASK	*__Process;

BOOL proc_poll(WIN_TASK *Task);
BOOL pdo_fstat(WIN_VNODE *Node, WIN_VATTR *Result);
BOOL pdo_F_DUPFD(WIN_VNODE *Node, HANDLE Process, DWORD Options, WIN_VNODE *Result);
BOOL pdo_close(WIN_VNODE *Node);

#include "vfs_signal.c"
#include "vfs_libgen.c"
#include "vfs_device.c"
#include "vfs_ktrace.c"
#include "vfs_acl.c"
#include "vfs_syscall.c"
#include "vfs_conf.c"
#include "disk/disk.c"
#include "registry/registry.c"
#include "drive/drive.c"
#include "volume/volume.c"
#include "pipe/pipe.c"
#include "char/char.c"
#include "mailslot/mailslot.c"
#include "terminal/terminal.c"
#include "pdo/pdo.c"
#include "winsock/winsock.c"
#include "shell/shell.c"
#include "vfs_fcntl.c"
#include "vfs_namei.c"
#include "vfs_unistd.c"
#include "vfs_time.c"
#include "process/process.c"
#include "vfs_uio.c"
#include "vfs_filio.c"
#include "vfs_statvfs.c"
#include "vfs_mount.c"
#include "vfs_stat.c"
#include "vfs_dirent.c"
#include "vfs_poll.c"
#include "vfs_termio.c"
#include "vfs_socket.c"
#include "vfs_shm.c"
#include "vfs_resource.c"
#include "vfs_wait.c"
#include "vfs_event.c"
#include "vfs_reboot.c"

/****************************************************/

BOOL 
vfs_PROCESS_ATTACH(HINSTANCE Instance, LPVOID Reserved)
{
	__TlsIndex = TlsAlloc();
	__Session = vfs_shminit(OBJECT_NAME("Session"), Instance);
	__Tasks = __Session->Tasks;
	__Devices = __Session->Devices;
	__Terminals = __Session->Terminals;
	__Mounts = __Session->Mounts;
	__Strings = __Session->Strings;
	__Nodes = __Session->Nodes;
	__Globals = __Session->Globals;
	__SidMachine = &__Globals->SidMachine;
	__Frequency = &__Globals->Frequency;
	__PipeEvent = event_attach(OBJECT_NAME("PipeEvent"));
	__Interrupt = event_attach(OBJECT_NAME("Interrupt"));
	return(TRUE);
}
BOOL 
vfs_PROCESS_DETACH(WIN_TASK *Task)
{
	vfs_shmexit(__Session);
	TlsFree(__TlsIndex);
	return(TRUE);
}

/****************************************************/

BOOL 
vfs_start(WIN_FS_TYPE FileSystem)
{
	BOOL bResult = FALSE;

	switch (FileSystem){
		case FS_TYPE_UNKNOWN:
			bResult = TRUE;
			break;
		case FS_TYPE_WINSOCK:
			bResult = ws2_start();
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}
BOOL 
vfs_finish(WIN_FS_TYPE FileSystem)
{
	BOOL bResult = FALSE;

	switch (FileSystem){
		case FS_TYPE_UNKNOWN:
			bResult = TRUE;
			break;
		case FS_TYPE_WINSOCK:
			bResult = ws2_finish();
			break;
		default:
			SetLastError(ERROR_BAD_FILE_TYPE);
	}
	return(bResult);
}

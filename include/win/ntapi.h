/**
 * @file ntapi.h
 * Copyright 2012, 2013 MinGW.org project
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice (including the next
 * paragraph) shall be included in all copies or substantial portions of the
 * Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */
/* Created by Casper S. Hornstrup <chorns@users.sourceforge.net> */
#ifndef __NTAPI_H
#define __NTAPI_H

typedef enum tagTOKEN_TYPE {
        TokenPrimary = 1,
        TokenImpersonation
} TOKEN_TYPE,*PTOKEN_TYPE;
typedef struct _LUID {
	DWORD LowPart;
	LONG HighPart;
} LUID, *PLUID;
typedef struct _SID_AND_ATTRIBUTES {
    PSID  Sid; 
    DWORD Attributes; 
} SID_AND_ATTRIBUTES; 
typedef struct _TOKEN_GROUPS {
	DWORD GroupCount; 
	SID_AND_ATTRIBUTES Groups[ANYSIZE_ARRAY]; 
} TOKEN_GROUPS,*PTOKEN_GROUPS;
typedef struct _LUID_AND_ATTRIBUTES {
    LUID  Luid; 
    DWORD Attributes; 
} LUID_AND_ATTRIBUTES; 
typedef struct _TOKEN_PRIVILEGES {
    DWORD PrivilegeCount; 
    LUID_AND_ATTRIBUTES Privileges[ANYSIZE_ARRAY]; 
} TOKEN_PRIVILEGES,*PTOKEN_PRIVILEGES; 
typedef struct _TOKEN_DEFAULT_DACL {
    PACL DefaultDacl; 
} TOKEN_DEFAULT_DACL,*PTOKEN_DEFAULT_DACL;

#endif /* __NTAPI_H */

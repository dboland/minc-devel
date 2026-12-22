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

/* wincon.h */

#define KeyEvent			Event.KeyEvent
#define MouseEvent			Event.MouseEvent
#define WindowBufferSizeEvent		Event.WindowBufferSizeEvent
#define MenuEvent			Event.MenuEvent
#define FocusEvent			Event.FocusEvent

#define ENABLE_VIRTUAL_TERMINAL_INPUT		0x0200

#define ENABLE_VIRTUAL_TERMINAL_PROCESSING	0x0004
#define DISABLE_NEWLINE_AUTO_RETURN		0x0008
#define ENABLE_LVB_GRID_WORLDWIDE		0x0010

#define COMMON_LVB_LEADING_BYTE		0x0100
#define COMMON_LVB_TRAILING_BYTE	0x0200
#define COMMON_LVB_GRID_HORIZONTAL	0x0400
#define COMMON_LVB_GRID_LVERTICAL	0x0800
#define COMMON_LVB_GRID_RVERTICAL	0x1000
#define COMMON_LVB_AUTOWRAP		0x2000
#define COMMON_LVB_REVERSE_VIDEO	0x4000
#define COMMON_LVB_UNDERSCORE		0x8000

/* sys/termios.h */

#define BSD_ECHO	0x00000008
#define BSD_ISIG	0x00000080
#define BSD_ICANON	0x00000100

/* line In */

#define BSD_IGNBRK	0x00000001      /* ignore BREAK condition */
#define BSD_BRKINT	0x00000002      /* map BREAK to SIGINT */
#define BSD_IXON	0x00000200	/* enable output flow control */
#define BSD_IXOFF	0x00000400	/* enable input flow control */
#define BSD_INLCR	0x00000040	/* Ye Olde TTY had separate key for CR */
#define BSD_ICRNL	0x00000100	/* map CR to NL (ala CRMOD) */
#define BSD_IEXTEN	0x00000400      /* enable DISCARD and LNEXT */

/* line Out */

#define BSD_OPOST	0x00000001	/* enable following output processing */
#define BSD_ONLCR	0x00000002	/* map NL to CR-NL (ala CRMOD) */
#define BSD_OXTABS	0x00000004	/* expand tabs to spaces */
#define BSD_OCRNL	0x00000010	/* map CR to NL */

/* Control */

#define BSD_CS8		0x00000300      /* 8 bits */
#define BSD_CREAD	0x00000800      /* enable receiver */
#define BSD_HUPCL	0x00004000      /* hang up on last close */

#define BSD_POSIX_VDISABLE	(0377)

/* standard speeds */

#define BSD_B9600	9600

/* sys/ttydefaults.h (stty.exe -a) */

#define BSD_TTYDEF_IFLAG	(BSD_BRKINT | BSD_ICRNL)
#define BSD_TTYDEF_OFLAG	(BSD_OPOST | BSD_ONLCR | BSD_OXTABS)
#define BSD_TTYDEF_LFLAG	(BSD_ECHO | BSD_ICANON | BSD_ISIG | BSD_IEXTEN)
#define BSD_TTYDEF_CFLAG	(BSD_CREAD | BSD_CS8 | BSD_HUPCL)
#define BSD_TTYDEF_SPEED	(BSD_B9600)

#define CTRL(x) (x&037)
#define BSD_CEOF            CTRL('d')
#define BSD_CEOL            ((unsigned char)'\377') /* XXX avoid _POSIX_VDISABLE */
#define BSD_CERASE          010
#define BSD_CINTR           CTRL('c')
#define BSD_CSTATUS         ((unsigned char)'\377') /* XXX avoid _POSIX_VDISABLE */
#define BSD_CKILL           CTRL('u')
#define BSD_CMIN            1
#define BSD_CQUIT           034             /* FS, ^\ */
#define BSD_CSUSP           CTRL('z')
#define BSD_CTIME           0
#define BSD_CDSUSP          CTRL('y')
#define BSD_CSTART          CTRL('q')
#define BSD_CSTOP           CTRL('s')
#define BSD_CLNEXT          CTRL('v')
#define BSD_CDISCARD        CTRL('o')
#define BSD_CWERASE         CTRL('w')
#define BSD_CREPRINT        CTRL('r')
#define BSD_CEOT            CEOF

/* sys/ttycom.h */

#define TIOCFLAG_ACTIVE		0x00010000

/* console.c */

#define CC_NUL	0x00	/* Padding (Ignore) */
#define CC_SOH	0x01	/* Ctrl+A (Start of Header) */
#define CC_ETX	0x03	/* Ctrl+C (End of Text) */
#define CC_EOT	0x04	/* Ctrl+D (End of Transmission) */
#define CC_BS	0x08	/* Ctrl+H (Back Space) */
#define CC_NL	0x0A	/* Ctrl+J (Line Feed) */
#define CC_CR	0x0D	/* Ctrl+M (Carriage Return) */
#define CC_SO	0x0E	/* Ctrl+N (Shift In) */
#define CC_SI	0x0F	/* Ctrl+O (Shift Out) */
#define CC_DC1	0x11	/* Ctrl+Q (Device Control 1: XON) */
#define CC_DC3	0x13	/* Ctrl+S (Device Control 3: XOFF) */
#define CC_DC4	0x14	/* Ctrl+T (Device Control 4: Deactivate paper tape reader) */
#define CC_ESC	0x1B	/* Escape */
#define CC_FS	0x1C	/* Ctrl+\ */
#define CC_DEL	0x7F	/* Delete */

typedef struct _SEQUENCE {
	CHAR *Args;
	LONG Arg1;
	CHAR Char1;
	CHAR CSI;
	CHAR Buf[128];
} SEQUENCE;



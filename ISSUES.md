# Known Issues

At the time of writing one important feature is not yet implemented 
in the kernel emulation. During fork, the global variable space of 
a program needs to be copied to a separate memory location. Because 
most daemons use this feature, it means that these will not work 
yet. All normal programs in the distribution work fine. They do 
not use this feature.

## Korn Shell

On the other hand, the Korn shell (ksh) does a lot of forking and 
depends heavily on the above mentioned feature. Luckily, I have a 
working *__emutls_get_address()* function in *libgcc.a* to support 
Thread Local Storage (TLS) where needed. This does not solve all 
issues, but it is already enough for normal sh usage. The remaining 
issues with ksh are:

* large 'configure' scripts (GNU autotools) will not run;
* Command Substitution works up to 64 times, then you get: */bin/ksh: 
too many files open in shell*

## Windows Console

Some of the Korn Shell features are dependent on the type of 
terminal used. MinC uses the Windows Console by default. Its 
*ncurses* name in the environment is *interix*. This makes MinC 
compatible as a terminal with *VS Code*, *Windows Terminal* and 
remote Linux distributions. But it also means that **suspend**
(Ctrl+Z) does not work, but Ctrl+S (XOFF) does. Use this instead 
to suspend the current task. Or just use the *Pause* key.

This also means that **paste** (Ctrl+V) does not work. Use the 
Shift+Insert key combination instead to paste text from the Windows 
Clipboard in any editing program.

Another thing is that one can't **interrupt** (Ctrl+C) certain running 
scripts. For example, the following line will run forever and 
cannot be interrupted:

	while :; do echo [H]; done

I tested this on Debain Linux and my OpenBSD server. To my surprise 
they both have the same issue when using the Windows Console. With PuTTY 
Ctrl+C works fine.

I finally figured out why this is. The Windows Console sucks at 
XON/XOFF flow control, meaning that it does not do any. If you have 
large output from the other side, like a **ls -l** in a huge direcory, 
the modern hyper-optimized Internet network stream sends you the 
entire list in one go, unless your local terminal program requests 
flow control (by sending the XON/XOFF bytes). This will have the 
effect of slowing down the network traffic to the speed the terminal 
can handle, which is traditionally 9600 baud. Modern terminal programs, 
like PuTTY have it fully implemented.

Finally, **scrolling** in the Windows Console has two modes, due to 
its scrollback buffer feature. The first mode is scrolling the entire 
scrollback buffer. This is the default behaviour. If you want scrolling 
enabled in viewing and editing programs, like less or nano, you have to 
disable *QuickEdit* mode. This is done by right-clicking the title bar, 
choosing *Properties* and clicking the *Options* tab.

## Pseudo TTY

The openpty() API is fully functional, but I implemented pseudo 
terminals in the wrong file system (MAILSLOT). Mailslots are ideal 
to implement virtual file systems in Windows because they support 
hierarchical file names and unlimited buffering, but for PTY's it 
is too sluggish.

I am planning to re-implement pseudo terminals as sockets (named 
pipes) in the PIPE file system with limited buffering, which speeds 
up a Pseudo TTY.

Anyway, if you like to try out the *xterm* feature of the Windows 
Console (Vista and onwards) I implemented to test the openpty() API, 
you can create a Shortcut to the *minc.exe* executable by right-clicking 
it and choosing **Create Shortcut**. Rename the Shortcut to 'XTerm' 
and move it to your Desktop.

Now, right-click the *XTerm* Shortcut and choose **Properties**. You 
will see a textbox containing the command to start MinC. Add the 
parameters to start as an X Terminal, like so:

	C:\MinC\minc.exe xterm -h

The *-h* flag is for starting in your *home* directory. Note that 
pasting text into the X Terminal can only be done by copying some 
text and right-clicking the mouse. There is a facility for pasting 
text using the keyboard (Shift+Insert), but I did not implement it 
yet. Create an issue if you want it working.

## Mounting

Mounting is properly implemented, but if you frequently plug and 
unplug USB storage devices, the mount table (/etc/fstab) will need 
to be updated by hand to show the right device assignments. This 
is quite normal for Unix, but they didn't have hot-pluggable devices 
in their days. I am working on a solution which will maintain the 
mount table in semi real-time, like I have done with the /etc/passwd 
and /etc/group tables.

I tried the real-time solution, but that turned out to make the mounting 
process overly complex. We need mounting to be rock-solid. Installing 
MinC is done by the administrator, which hides the network shares on 
Vista (and onwards) distros. So if you want to access all mounted 
drives, use the **mkent** program to generate the file system table 
(/etc/fstab) for you.

## Hard Links

Windows NT Hardlinks are POSIX compatible. However, if you use 
programs like the Windows Explorer, when it encounters NT's hardlinks, 
it just doubles the space on disk and could thereby deprive you of knowing 
how much disk space is actually free. OpenBSD itself uses them sparsely, 
but programs like Git use them a lot.

In the end it does not matter, because the Windows API itself properly 
reports the disk space, occupied by Hardlinks (zero). Since MinC is using 
this API, you can use it to show the real numbers with the **df** 
(disk free) command:

	df -h

The *-h* flag is for getting 'human readable' output.

## Networking

Only the "read" part of networking has been implemented, so you 
can run **ifconfig** to show your network configuration, but you 
can't configure the network with it. Likewise, you can run 
**route show** to show your routing table, but adding or deleting 
network routes does not work.

I intend to implement the missing parts but these have a low 
priority at the moment. Create an issue if you need to have one 
of them implemented.


November 2026,
Daniel Boland

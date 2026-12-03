ROOTDIR= ../..

include ${ROOTDIR}/Makefile.inc

SOURCES= man.conf motd gettytab login.conf sysctl.conf ftpchroot ftpusers \
	syslog.conf
ETCSRC= ${SRCDIR}/etc
ETCDEST= ${DESTDIR}/etc
DISTRIB= ${ETCDEST}/profile.dist ${ETCDEST}/ttys.dist ${ETCDEST}/mailcap.dist \
	${ETCDEST}/fstab.dist

all: ${ETCSRC} ${SOURCES}

${ETCSRC}:
	@echo " ---------------------------------------------------"
	@echo "| OpenBSD config directory ($@) not found. Make sure"
	@echo "| you extracted this directory from the source archive."
	@echo " ---------------------------------------------------"
	@exit 1

%: ${ETCSRC}/%
	@/bin/cp -uv $< $@

login.conf:
	@/bin/cp -uv ${ETCSRC}/etc.${ARCH}/login.conf $@

${ETCDEST}: ${SOURCES} MAKEDEV
	@${MKDIR} -p ${ETCDEST}
	${INSTALL} $^ ${ETCDEST}/

# install one-time only

${ETCDEST}/%.dist: %.dist
	@/bin/cp -uv $< $@

install: ${ETCDEST} ${DISTRIB}

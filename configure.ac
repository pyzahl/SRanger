dnl Process this file with autoconf to produce a configure script.
dnl ... or just run sth. like "./autogen.sh --prefix=/usrlocal/stow/sranger"
dnl ----------------------------------------------------
dnl http://www.dis.com/gnu/autoconf/autoconf_1.html

AC_INIT([sranger],[0.0.0],[http://sranger.sf.net])

AC_PREREQ([2.69])

AC_SUBST(SRANGER_CORE_CFLAGS)
AC_SUBST(SRANGER_CORE_LIBS)

# Checks for programs.
AC_PROG_CXX
AC_PROG_AWK
AC_PROG_YACC
AC_PROG_CC
AC_PROG_CPP
AC_PROG_INSTALL
AC_PROG_LN_S
AC_PROG_MAKE_SET
LT_INIT
AC_SUBST([LIBTOOL_DEPS])

dnl init automake
AM_INIT_AUTOMAKE

dnl init automatic config.h header file generation
AC_CONFIG_HEADERS(config.h)

AC_CONFIG_MACRO_DIRS([m4])

dnl Check if WORDS are big endian (as Motorola, Sparc -- not Intel)
AC_C_BIGENDIAN

dnl output stuff now
AC_CONFIG_FILES([
                 Makefile
		 SR_STD_SP2/Makefile
		 SR_STD_SP2/loadusb/Makefile
		 SR_STD_SP2/apps/Makefile
		 SR_MK2_MK3Pro/Makefile
		 SR_MK2_MK3Pro/loadusb/Makefile
		 SR_MK2_MK3Pro/apps/Makefile
		 ])
AC_OUTPUT

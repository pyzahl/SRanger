# This is the Makefile.am for gnome-standalone.
# Edit this file to make changes to the Makefile for gnome-standalone.
#
# BTW, this file was blantly copyied from gmenu in the gnome-core package.

DEFS = @DEFS@ -Wall

AM_CPPFLAGS = `pkg-config --cflags glib-2.0`

bin_PROGRAMS = loadusb

loadusb_SOURCES =	\
loadusb.c \
watch_sym.c watch_sym.h \
bcemu.h \
sranger_talk.c \
cload.c \
cload.h \
coff.h \
params.h \
version.h

loadusb_LDFLAGS = `pkg-config --libs glib-2.0`

loadusb_LDADD = -lncurses


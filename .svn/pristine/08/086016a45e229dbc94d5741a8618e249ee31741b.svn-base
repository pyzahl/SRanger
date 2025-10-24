Audiodir = $(datadir)/gnome/apps/Multimedia

pixmapdir = $(datadir)/pixmaps

INCLUDES = `pkg-config --cflags libgnomeui-2.0`

bin_PROGRAMS = thxvumeter

thxvumeter_SOURCES = \
	gtkled.c	\
	gtkled.h	\
	gtkledbar.c	\
	gtkledbar.h	\
	main.c

thxvumeter_LDFLAGS = `pkg-config --libs libgnomeui-2.0`

BITMAPS = gnome-thxvumeter.png

pixmap_DATA = $(BITMAPS)

EXTRA_DIST = $(BITMAPS) thxvumeter.desktop.in README TODO

Audio_in_files = thxvumeter.desktop.in
Audio_DATA = $(Audio_in_files:.desktop.in=.desktop)

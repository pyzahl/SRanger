bin_PROGRAMS = PACscope

PACscope_SOURCES = \
	PACscope.cc

PACscope_CXXFLAGS = @PACKAGE_CFLAGS@ -I$(top_srcdir)

PACscope_LDADD = $(top_srcdir)/plotmm/libplotmm.la -lfftw3 -lm @PACKAGE_LIBS@

CLEANFILES = *~

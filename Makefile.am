##
## Process this file with automake to produce Makefile.in
##

bin_PROGRAMS = recmpeg

recmpeg_SOURCES = recmpeg.c

man_MANS = recmpeg.1

EXTRA_DIST =		   \
	CHANGES		   \
	COPYING		   \
	README	 	   \
	INSTALL            \
	autogen.sh         \
	recmpeg.spec.in    \
	recmpeg.spec       \
	recmpeg.1          

# Rule to build tar-gzipped distribution package
$(PACKAGE)-$(VERSION).tar.gz: dist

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

# Rule to build RPM distribution package
rpm: $(PACKAGE)-$(VERSION).tar.gz
	cp $(PACKAGE)-$(VERSION).tar.gz /usr/src/redhat/SOURCES
	rpm -ba recmpeg.spec

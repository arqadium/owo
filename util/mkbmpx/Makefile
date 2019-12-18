##############################################################################
##                             Θώθ Game Engine®                             ##
##                                                                          ##
##                      Copyright © 2019 ARQADIUM, LLC                      ##
##                           All rights reserved.                           ##
##############################################################################

include ../../base.mk

PROJDIR := ../..
PROJECT := mkbmpx
EXEFILE := 1
SOFILE  :=
AFILE   :=

# <system> includes
INCLUDES :=
# "local" includes
INCLUDEL :=

# libraries
LIBS    :=
LIBDIRS :=

# ‘3P’ are in-tree dependencies
# 3PLIBDIR is the base directory
# 3PLIBS is the folder names in the base directory for each library
3PLIBDIR := ../../3rdparty
3PLIBS   := lodepng
INCLUDES += $(3PLIBDIR)

# frameworks (macOS only)
FWORKS :=

ifeq ($(UNAME),Windows)
	LIBS     += mingw32
	LIBDIRS  += $(USERPROFILE)/sysroot/lib
	INCLUDES += $(USERPROFILE)/sysroot/include
endif

CFILES    := \
	src/futils.c \
	src/main.c \
	src/readpng.c \
	src/serialise.c
HFILES    := \
	src/fformat.h \
	src/futils.h \
	src/readpng.h \
	src/serialise.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

default: debug

# our 3rd-party dependencies
../../liblodepng_dbg.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng debug
../../liblodepng_rel.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng release
../../liblodepng_chk.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng check
../../liblodepng_cov.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng cov
../../liblodepng_asan.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng asan

# this defines all our usual targets
include ../../targets.mk

clean:
	$(RM) $(TARGETS_DBG)
	$(RM) $(TARGETS_REL)
	$(RM) $(TARGETS_CHK)
	$(RM) $(TARGETS_COV)
	$(RM) $(TARGETS_ASAN)
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

format:
	for _file in $(CFILES) $(HFILES) $(CPPFILES) $(HPPFILES); do \
		$(FMT) -i -style=file $$_file ; \
	done

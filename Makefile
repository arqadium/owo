##############################################################################
##                              BLAST TRIGGER™                              ##
##                                 A 2D RPG                                 ##
##                                                                          ##
##             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             ##
##############################################################################

include base.mk

# name of project. used in output binary naming
PROJECT := trig

# put a ‘1’ for the desired target types to compile
EXEFILE := 1
SOFILE  :=
AFILE   :=

# space-separated path list for #includes
# <system> includes
INCLUDES := src
# "local" includes
INCLUDEL :=

# space-separated library name list for linking
# libraries
LIBS      := SDL2 SDL2_ttf
LIBDIRS   :=

# ‘3P’ are in-tree dependencies
# 3PLIBDIR is the base directory
# 3PLIBS is the folder names in the base directory for each library
3PLIBDIR := 3rdparty
3PLIBS   := lodepng mt19937
INCLUDES += $(3PLIBDIR)

# frameworks (macOS only)
FWORKS := OpenGL OpenAL Cocoa

ifeq ($(UNAME),Windows)
	LIBS     += mingw32 SDL2main opengl32 gdi32 winmm
	LIBDIRS  += $(USERPROFILE)/sysroot/lib
	INCLUDES += $(USERPROFILE)/sysroot/include
endif
ifeq ($(UNAME),Linux)
	LIBS     += m X11
endif
ifeq ($(UNAME),Darwin)
	INCLUDES += /Library/Frameworks/SDL2.framework/Headers
	INCLUDES += /Library/Frameworks/SDL2_ttf.framework/Headers
	INCLUDES += /usr/local/include/SDL2/src
endif

CFILES    := \
	src/trig/err.c \
	src/trig/log.c \
	src/trig/main.c \
	src/trig/mainloop.c \
	src/trig/media.c \
	src/trig/options.c \
	src/trig/tables.c \
	src/trig/scenes/intro.c \
	src/trig/scenes/title.c
HFILES    := \
	src/trig/err.h \
	src/trig/events.h \
	src/trig/geometry.h \
	src/trig/helpers.h \
	src/trig/log.h \
	src/trig/mainloop.h \
	src/trig/media.h \
	src/trig/options.h \
	src/trig/tables.h \
	src/trig/scenes/intro.h \
	src/trig/scenes/title.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

.PHONY: default clean distclean format

default: debug

# our 3rd-party dependencies
liblodepng_dbg.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng debug
liblodepng_rel.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng release
liblodepng_chk.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng check
liblodepng_cov.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng cov
liblodepng_asan.$(A):
	$(MAKE) -C $(3PLIBDIR)/lodepng asan

libmt19937_dbg.$(A):
	$(MAKE) -C $(3PLIBDIR)/mt19937 debug
libmt19937_rel.$(A):
	$(MAKE) -C $(3PLIBDIR)/mt19937 release
libmt19937_chk.$(A):
	$(MAKE) -C $(3PLIBDIR)/mt19937 check
libmt19937_cov.$(A):
	$(MAKE) -C $(3PLIBDIR)/mt19937 cov
libmt19937_asan.$(A):
	$(MAKE) -C $(3PLIBDIR)/mt19937 asan

# force C++ linker because of mt19937
LD := $(CXX)

# this defines all our usual targets
include targets.mk

clean:
	$(RM) $(TARGETS_DBG)
	$(RM) $(TARGETS_REL)
	$(RM) $(TARGETS_CHK)
	$(RM) $(TARGETS_COV)
	$(RM) $(TARGETS_ASAN)
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

distclean: clean
	$(MAKE) -C $(3PLIBDIR)/lodepng clean
	$(MAKE) -C $(3PLIBDIR)/mt19937 clean

format:
	for _file in $(CFILES) $(HFILES) $(CPPFILES) $(HPPFILES); do \
		$(FMT) -i -style=file $$_file ; \
	done
	$(MAKE) -C $(3PLIBDIR)/lodepng format
	$(MAKE) -C $(3PLIBDIR)/mt19937 format

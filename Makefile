##############################################################################
##                             Θώθ Game Engine®                             ##
##                                                                          ##
##                      Copyright © 2019 ARQADIUM, LLC                      ##
##                           All rights reserved.                           ##
##############################################################################

include base.mk

# name of project. used in output binary naming
PROJECT := owo

# put a ‘1’ for the desired target types to compile
EXEFILE :=
SOFILE  :=
AFILE   := 1

# space-separated path list for #includes
# <system> includes
INCLUDES := include
# "local" includes
INCLUDEL := src

# space-separated library name list for linking
# libraries
LIBS      := SDL2 SDL2_ttf
LIBDIRS   :=

# ‘3P’ are 3rd-party dependencies
# 3PLIBDIR is the base directory
# 3PLIBS is the folder names in the base directory for each library
3PLIBDIR := 3rdparty
3PLIBS   := lodepng mt19937 uni

# frameworks (macOS only)
FWORKS := OpenGL OpenAL Cocoa

ifeq ($(UNAME),Windows)
	LIBS     += mingw32 SDL2main opengl32 gdi32 winmm
	LIBDIRS  += $(USERPROFILE)/sysroot/lib
	INCLUDES += $(USERPROFILE)/sysroot/include
endif
ifeq ($(UNAME),Linux)
	#LIBS     += m X11
endif
ifeq ($(UNAME),Darwin)
	INCLUDES += /Library/Frameworks/SDL2.framework/Headers
	INCLUDES += /Library/Frameworks/SDL2_ttf.framework/Headers
	INCLUDES += /usr/local/include/SDL2/src
endif

CFILES    := \
	src/events.c \
	src/init.c \
	src/mainloop.c \
	src/media.c \
	src/options.c \
	src/tables.c
HFILES    := \
	include/owo/events.h \
	include/owo/init.h \
	include/owo/mainloop.h \
	include/owo/media.h \
	include/owo/options.h \
	include/owo/tables.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

TES_CFILES    := \
	test/src/tes.c
TES_HFILES    :=
TES_CPPFILES  :=
TES_HPPFILES  :=
TES_OFILES    := $(TES_CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
TES_GCNOFILES := $(TES_CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
TES_GCDAFILES := $(TES_CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

.PHONY: default

default: debug

# force C++ linker because of mt19937
CCLD := $(CXX)

# this defines all our usual targets
include targets.mk

.PHONY: m-redeps-asan m-redeps

m-redeps:
	$(patsubst %,$(MAKE) -C $(3PLIBDIR)/%lib clean;,$(3PLIBS))
	$(patsubst %,$(MAKE) -C $(3PLIBDIR)/%lib -j`nproc`;,$(3PLIBS))

m-redeps-asan:
	$(patsubst %,$(MAKE) -C $(3PLIBDIR)/%lib clean;,$(3PLIBS))
	$(patsubst %,NO_TES=1 $(MAKE) -C $(3PLIBDIR)/%lib -j`nproc` asan;,$(3PLIBS))

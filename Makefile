##############################################################################
##                             Θώθ Game Engine®                             ##
##                                                                          ##
##                    Copyright © 2019-2020 ARQADIUM LLC                    ##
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
3PLIBS   := lodepng mt19937 uni qlibc

# frameworks (macOS only)
FWORKS := OpenGL OpenAL Cocoa

CFILES    := \
	src/events.c \
	src/init.c \
	src/mainloop.c \
	src/media.c \
	src/options.c \
	src/tables.c \
	src/utility.c
HFILES    := \
	include/owo/events.h \
	include/owo/init.h \
	include/owo/mainloop.h \
	include/owo/media.h \
	include/owo/options.h \
	include/owo/tables.h \
	include/owo/utility.h \
	src/mainloop.h \
	src/media.h \
	src/utility.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

TES_CFILES    := \
	src/events.tes.c \
	src/mainloop.tes.c \
	src/tables.tes.c \
	src/utility.tes.c
TES_HFILES    :=
TES_CPPFILES  :=
TES_HPPFILES  :=
TES_OFILES    := $(TES_CFILES:.tes.c=.c.tes.o) $(CPPFILES:.tes.cpp=.cpp.tes.o)
TES_GCNOFILES := $(TES_CFILES:.tes.c=.tes.c.gcno) \
	$(CPPFILES:.tes.cpp=.tes.cpp.gcno)
TES_GCDAFILES := $(TES_CFILES:.tes.c=.tes.c.gcda) \
	$(CPPFILES:.tes.cpp=.tes.cpp.gcda)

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

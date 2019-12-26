##############################################################################
##                             Θώθ Game Engine®                             ##
##                                                                          ##
##                      Copyright © 2019 ARQADIUM, LLC                      ##
##                           All rights reserved.                           ##
##############################################################################

include base.mk

# name of project. used in output binary naming
PROJECT := btrigger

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
	src/owo/main.c \
	src/owo/mainloop.c \
	src/owo/media.c \
	src/owo/options.c \
	src/owo/tables.c \
	src/owo/scenes/intro.c \
	src/owo/scenes/title.c
HFILES    := \
	src/owo/events.h \
	src/owo/mainloop.h \
	src/owo/media.h \
	src/owo/options.h \
	src/owo/tables.h \
	src/owo/scenes/intro.h \
	src/owo/scenes/title.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

.PHONY: default clean distclean format

default: debug

# force C++ linker because of mt19937
CCLD := $(CXX)

# this defines all our usual targets
include targets.mk

clean:
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

distclean: clean
	$(RM) $(TARGETS_DBG)
	$(RM) $(TARGETS_REL)
	$(RM) $(TARGETS_CHK)
	$(RM) $(TARGETS_COV)
	$(RM) $(TARGETS_ASAN)

format:
	for _file in $(CFILES) $(HFILES) $(CPPFILES) $(HPPFILES); do \
		$(FMT) -i -style=file $$_file ; \
	done

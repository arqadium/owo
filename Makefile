##############################################################################
##                              BLAST TRIGGER™                              ##
##                                 A 2D RPG                                 ##
##                                                                          ##
##             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             ##
##############################################################################

include base.mk

PROJECT := trig
EXEFILE := $(PROJECT)$(EXE)
SOFILE  :=
AFILE   :=

# <system> includes
INCLUDES := src 3rdparty
# "local" includes
INCLUDEL :=

# libraries
LIBS      := SDL2 SDL2_ttf
LIBDIRS   :=

# ‘3P’ are in-tree dependencies
LODEPNG := 3rdparty/lodepng/liblodepng.$(A)
NANOSVG := 3rdparty/nanosvg/libnanosvg.$(A)
3PLIBS  := $(LODEPNG) $(NANOSVG)

# frameworks (macOS only)
FWORKS  := OpenGL OpenAL Cocoa

ifeq ($(UNAME),Windows)
	LIBS     += mingw32 SDL2main opengl32 gdi32 winmm
	LIBDIRS  += $(USERPROFILE)/sysroot/lib
	INCLUDES += $(USERPROFILE)/sysroot/include
endif
ifeq ($(UNAME),Linux)
	LIBS     += GL m pthread dl rt X11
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
	src/trig/scenes/intro.c \
	src/trig/scenes/title.c
HFILES    := \
	src/trig/err.h \
	src/trig/events.h \
	src/trig/log.h \
	src/trig/mainloop.h \
	src/trig/media.h \
	src/trig/options.h \
	src/trig/scenes/intro.h \
	src/trig/scenes/title.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

# this defines all our usual targets
include targets.mk

# in-tree 3rd party library targets
$(LODEPNG):
	$(MAKE) -C 3rdparty/lodepng

$(NANOSVG):
	$(MAKE) -C 3rdparty/nanosvg

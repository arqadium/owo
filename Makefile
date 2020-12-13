##############################################################################
##                             Θώθ Game Engine®                             ##
##                                                                          ##
##                    Copyright © 2019-2020 ARQADIUM LLC                    ##
##                           All rights reserved.                           ##
##############################################################################

include $(AQ)/lib/slick/base.mk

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
LIBS    := SDL2 SDL2_ttf uni_log uni_err uni_himem sodium
LIBDIRS :=

# ‘3P’ are 3rd-party dependencies
# 3PLIBDIR is the base directory
# 3PLIBS is the folder names in the base directory for each library
3PLIBDIR := 3rdparty
3PLIBS   := lodepng qlibc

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
CPPFILES  :=
PUBHFILES := \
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
PRVHFILES :=

TES_CFILES    := \
	src/events.tes.c \
	src/mainloop.tes.c \
	src/tables.tes.c \
	src/utility.tes.c
TES_CPPFILES  :=
TES_PUBHFILES :=
TES_PRVHFILES :=

# this defines all our usual targets
include $(AQ)/lib/slick/targets.mk

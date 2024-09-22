#######################################################################
##                         Thoth Game Engine                         ##
##                                                                   ##
##               Copyright (C) 2019-2024 ARQADIUM LLC.               ##
##                        All rights reserved                        ##
#######################################################################

include etc/prologue.mk

# name of project. used in output binary naming
PROJECT := owo

# put a ‘1’ for the desired target types to compile
EXEFILE := 1
SOFILE  :=
AFILE   :=

# space-separated path list for #includes
# <system> includes
INCLUDES := include
# "local" includes
INCLUDEL := src

# space-separated library name list for linking
# libraries
LIBS    := gl glut
LIBDIRS :=

# frameworks (macOS only)
FWORKS := OpenGL OpenAL Cocoa

CFILES    := \
	src/main.c
PUBHFILES := \
	include/hn/types/base.h \
	include/hn/types/char.h \
	include/hn/types/float.h \
	include/hn/types/floatvec.h \
	include/hn/types/int.h \
	include/hn/types/intvec.h \
	include/hn/types/mem.h \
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

# this defines all our usual targets
include etc/epilogue.mk

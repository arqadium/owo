include ../../base.mk

PROJECT := lodepng
EXEFILE :=
SOFILE  := lib$(PROJECT).$(SO)
AFILE   := lib$(PROJECT).$(A)

# <system> includes
INCLUDES :=
# "local" includes
INCLUDEL :=

ifeq ($(UNAME),Windows)
	LIBS := mingw32
else
	LIBS :=
endif

CFILES := lodepng.c
HFILES := lodepng.h
OFILES := $(CFILES:.c=.c.o)
GCNOFILES := $(CFILES:.c=.c.gcno)
GCDAFILES := $(CFILES:.c=.c.gcna)

LIBDIRS :=
FWORKS :=

# ANSI C adherence
CFLAGS := -std=c89

## Mostly no need to edit past this point

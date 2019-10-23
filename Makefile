##############################################################################
##                                                                          ##
##                               BLAST TRIGGER                              ##
##                                  A 2D RPG                                ##
##                                                                          ##
##                    Copyright © Arqadium LLC (@arqadium).                 ##
##                                                                          ##
##############################################################################

.PHONY: all clean lint

PROJECT := trig

ifeq ($(OS),Windows_NT)
	CC := gcc
	## Path to SDL libs
	SDL2_PATH := $(USERPROFILE)/Documents/programs
	LIBS := mingw32 SDL2main
else
	LIBS :=
endif

SRC := src/trig
CFILES := $(SRC)/main.c $(SRC)/media.c $(SRC)/options.c $(SRC)/scenes/intro.c \
	$(SRC)/scenes/title.c
HFILES := $(SRC)/main.h $(SRC)/media.h $(SRC)/options.h $(SRC)/err.h \
	$(SRC)/scenes/intro.h $(SRC)/scenes/title.h $(SRC)/events.h
OFILES := $(CFILES:.c=.o)

LD := $(CC)
STRIP := strip
LIBS +=  SDL2 SDL2_image SDL2_ttf SDL2_mixer
LIBDIRS :=
INCLUDES := src
FWORKS :=

ifeq ($(CC),tcc)
CFLAGS := -std=c89 -DSDL_MAIN_HANDLED
else
CFLAGS := -ansi
endif

ifeq ($(OS),Windows_NT)
	## Windows specific libraries and flags
	CFLAGS += -DOS_WIN32
	LIBS += opengl32 gdi32 winmm
	LIBDIRS += $(SDL2_PATH)/lib
	INCLUDES += $(SDL2_PATH)/include
	ifeq ($(PROCESSOR_ARCHITEW6432),AMD64)
		CFLAGS += -DARCH_AMD64
	else
		ifeq ($(PROCESSOR_ARCHITECTURE),AMD64)
			CFLAGS += -DARCH_AMD64
		else
			CFLAGS += -DARCH_IA32
		endif
	endif
else
	UNAME_S := $(shell uname -s)
	ifeq ($(UNAME_S),Linux)
		## Linux specific libraries and flags
		CFLAGS += -DOS_LINUX
		LIBS += GL m pthread dl rt X11
		INCLUDES += /usr/include/SDL2
		UNAME_M := $(shell uname -m)
		ifeq ($(UNAME_M),x86_64)
			CFLAGS += -DARCH_AMD64 -m64 -mcpu=nocona
		endif
		ifneq ($(filter %86,$(UNAME_M)),)
			CFLAGS += -DARCH_IA32 -m32 -mcpu=pentiumpro
		endif
		ifneq ($(filter arm%,$(UNAME_M)),)
			CFLAGS += -DARCH_ARM
		endif
	endif
	ifeq ($(UNAME_S),Darwin)
		## macOS specific libraries and flags
		CFLAGS += -DOS_MACOS -DARCH_AMD64 -m64 -mcpu=core2
		INCLUDES += /Library/Frameworks/SDL2.framework/Headers
		INCLUDES += /Library/Frameworks/SDL2_image.framework/Headers
		INCLUDES += /Library/Frameworks/SDL2_ttf.framework/Headers
		INCLUDES += /Library/Frameworks/SDL2_mixer.framework/Headers
		INCLUDES += /usr/local/include/SDL2/src
		FWORKS += OpenGL OpenAL Cocoa
	endif
endif

## Mostly no need to edit past this point

LIB := $(patsubst %,-l%,$(LIBS)) $(patsubst %,-L%,$(LIBDIRS))
INCLUDE := $(patsubst %,-I%,$(INCLUDES))
FRAMEWORKS := $(patsubst %,-framework %,$(FWORKS))

ifeq ($(NDEBUG),1)
	CFLAGS += -DNDEBUG=1 -O2 -Wall
else
	CFLAGS += -O0 -g -w
endif

%.o: %.c
	$(CC) -c -o $@ $(CFLAGS) $(INCLUDE) $<

$(PROJECT): $(OFILES)
	$(LD) $(LDFLAGS) -o $@ $^ $(LIB)
ifeq ($(NDEBUG),1)
	$(STRIP) -s $@
endif

clean:
	rm -f $(OFILES)
	rm -f $(PROJECT)

lint:
	for _file in $(CFILES) $(HFILES); do \
		clang-format -i -style=file $$_file ; \
	done

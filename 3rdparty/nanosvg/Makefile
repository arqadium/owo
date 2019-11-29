##############################################################################
##                              BLAST TRIGGER™                              ##
##                                 A 2D RPG                                 ##
##                                                                          ##
##             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             ##
##############################################################################

include base.mk

PROJECT := trig

# <system> includes
INCLUDES := src 3rdparty
# "local" includes
INCLUDEL :=

ifeq ($(OS),Windows_NT)
	## Path to SDL libs
	SDL2_PATH := $(USERPROFILE)/Documents/programs
	LIBS := mingw32 SDL2main
else
	LIBS :=
endif

SRC := src/trig
CFILES := $(SRC)/main.c $(SRC)/media.c $(SRC)/options.c $(SRC)/scenes/intro.c \
	$(SRC)/scenes/title.c $(SRC)/log.c $(SRC)/err.c
HFILES := $(SRC)/media.h $(SRC)/options.h $(SRC)/err.h $(SRC)/scenes/intro.h \
	$(SRC)/scenes/title.h $(SRC)/events.h $(SRC)/log.h
OFILES := $(CFILES:.c=.c.o)
GCNOFILES := $(CFILES:.c=.c.gcno)
GCDAFILES := $(CFILES:.c=.c.gcna)

LIBS += SDL2 SDL2_ttf lodepng nanosvg
LIBDIRS :=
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
	ifeq ($(UNAME),Linux)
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
	ifeq ($(UNAME),Darwin)
		## macOS specific libraries and flags
		CFLAGS += -DOS_MACOS -DARCH_AMD64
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
INCLUDE := $(patsubst %,-isystem %,$(INCLUDES)) \
	$(patsubst %,-iquote %,$(INCLUDEL))
FRAMEWORKS := $(patsubst %,-framework %,$(FWORKS))
LD := $(CC)
LDFLAGS :=

.PHONY: debug release check test-cov test-asan test-asand clean format strip

ifeq ($(NDEBUG),1)
	CFLAGS += -DNDEBUG=1 -O2 -Wall
else
	CFLAGS += -O0 -g -w
endif

debug: CFLAGS += -O0 -g3 -UNDEBUG
debug: $(PROJECT)

release: CFLAGS += -O2 -DNDEBUG=1
release: strip
release: $(PROJECT)

check: CFLAGS += -Wextra -Werror -Os -DNDEBUG=1
check: $(PROJECT)

cov: CFLAGS += -O0 -g3 -UNDEBUG -fprofile-arcs -ftest-coverage
cov: LDFLAGS += -fprofile-arcs
cov: lib$(PROJECT).a
	$(MAKE) -C test cov

# address sanitised build for valgrind
ifeq ($(CC),clang)
asan: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O3 \
	-fno-common -fno-optimize-sibling-calls -fsanitize=undefined \
	-fno-sanitize-recover=all
else
asan: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O3 \
	-fno-common -fno-optimize-sibling-calls
endif
asan: LDFLAGS += -fsanitize=address
asan: $(PROJECT)

# -O1 flag for basic optimisations, but no inlining
ifeq ($(CC),clang)
asand: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O1 -g3 \
	-fno-common -fno-optimize-sibling-calls -fsanitize=undefined \
	-fno-sanitize-recover=all
else
asand: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O1 -g3 \
	-fno-common -fno-optimize-sibling-calls
endif
asand: LDFLAGS += -fsanitize=address
asand: $(PROJECT)

%.c.o: %.c
	$(CC) -c -o $@ $(CFLAGS) $(INCLUDE) $<

$(PROJECT): $(OFILES) $(NANOSVG) $(LODEPNG)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(OFILES)

$(NANOSVG):
	$(MAKE) -C 3rdparty/nanosvg

$(LODEPNG):
	$(MAKE) -C 3rdparty/lodepng

clean:
	$(RM) $(PROJECT)
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

format:
	for _file in $(CFILES) $(HFILES); do \
		clang-format -i -style=file $$_file ; \
	done

strip: $(PROJECT)

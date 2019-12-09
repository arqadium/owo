##############################################################################
##                              BLAST TRIGGER™                              ##
##                                 A 2D RPG                                 ##
##                                                                          ##
##             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             ##
##############################################################################

include ../../base.mk

PROJDIR := ../..
PROJECT := lodepng
EXEFILE :=
SOFILE  :=
AFILE   := 1

# <system> includes
INCLUDES :=
# "local" includes
INCLUDEL :=

# libraries
LIBS      :=
LIBDIRS   :=

# frameworks (macOS only)
FWORKS :=

ifeq ($(UNAME),Windows)
	LIBS     += mingw32
	LIBDIRS  += $(USERPROFILE)/sysroot/lib
	INCLUDES += $(USERPROFILE)/sysroot/include
endif
ifeq ($(UNAME),Linux)
	LIBS     += m pthread
endif

CFILES    := lodepng.c
HFILES    := lodepng.h
CPPFILES  :=
HPPFILES  :=
OFILES    := $(CFILES:.c=.c.o) $(CPPFILES:.cpp=.cpp.o)
# address-sanitisation metadata
GCNOFILES := $(CFILES:.c=.c.gcno) $(CPPFILES:.cpp=.cpp.gcno)
GCDAFILES := $(CFILES:.c=.c.gcda) $(CPPFILES:.cpp=.cpp.gcda)

CFLAGS += -DLODEPNG_NO_COMPILE_ENCODER=1
CXXFLAGS += -DLODEPNG_NO_COMPILE_ENCODER=1

# this defines all our usual targets
include ../../targets.mk

clean:
	$(RM) $(TARGETS_DBG)
	$(RM) $(TARGETS_REL)
	$(RM) $(TARGETS_CHK)
	$(RM) $(TARGETS_COV)
	$(RM) $(TARGETS_ASAN)
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

format:
	for _file in $(CFILES) $(HFILES) $(CPPFILES) $(HPPFILES); do \
		$(FMT) -i -style=file $$_file ; \
	done

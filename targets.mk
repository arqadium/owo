# this file expects the following variables to be defined:
# CFILES, CPPFILES, HFILES, HPPFILES, GCNOFILES, GCDAFILES, CFLAGS, CXXFLAGS,
# LDFLAGS, CC, CXX, AR, FMT, INCLUDES, INCLUDEL, LIBDIRS, LIBS, FWORKS,
# OFILES, PROJECT, EXEFILE, AFILE, SOFILE, 3PLIBS

LIB := $(patsubst %,-l%,$(LIBS)) $(patsubst %,-L%,$(LIBDIRS))
INCLUDE := $(patsubst %,-isystem %,$(INCLUDES)) \
	$(patsubst %,-iquote %,$(INCLUDEL))
FWORK := $(patsubst %,-framework %,$(FWORKS))

BUILD :=

ifneq ($(strip $(AFILE)),)
BUILD += $(AFILE)
endif
ifneq ($(strip $(SOFILE)),)
BUILD += $(SOFILE)
endif
ifneq ($(strip $(EXEFILE)),)
BUILD += $(EXEFILE)
endif

ifeq ($(strip $(CPPFILES)),)
	LD := $(CC)
else
	LD := $(CXX)
endif

.PHONY: debug release check cov asan asand clean format strip

ifeq ($(NDEBUG),1)
	CFLAGS += -DNDEBUG=1 -O2 -Wall
else
	CFLAGS += -O0 -g -w
endif

debug: CFLAGS += -O0 -g3 -UNDEBUG
debug: $(BUILD)

release: CFLAGS += -O2 -DNDEBUG=1
release: $(BUILD)

check: CFLAGS += -Wextra -Werror -Os -DNDEBUG=1
check: $(BUILD)

cov: CFLAGS += -O0 -g3 -UNDEBUG -fprofile-arcs -ftest-coverage
cov: LDFLAGS += -fprofile-arcs
cov: $(BUILD)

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
asan: $(BUILD)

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
asand: $(BUILD)

%.cpp.o: %.cpp
	$(CXX) -c -o $@ $(CXXFLAGS) $(INCLUDE) $<

%.c.o: %.c
	$(CC) -c -o $@ $(CFLAGS) $(INCLUDE) $<

$(BUILD): $(OFILES) $(3PLIBS)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)

clean:
	$(RM) $(PROJECT)
	$(RM) $(OFILES)
	$(RM) $(GCNOFILES)
	$(RM) $(GCDAFILES)

format:
	for _file in $(CFILES) $(HFILES); do \
		$(FMT) -i -style=file $$_file ; \
	done

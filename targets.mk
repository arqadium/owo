# this file expects the following variables to be defined:
# CFILES, CPPFILES, HFILES, HPPFILES, GCNOFILES, GCDAFILES, CFLAGS, CXXFLAGS,
# LDFLAGS, CC, CXX, AR, FMT, INCLUDES, INCLUDEL, LIBDIRS, LIBS, FWORKS,
# OFILES, PROJECT, EXEFILE, AFILE, SOFILE, 3PLIBS, 3PLIBDIR

LIB := $(patsubst %,-l%,$(LIBS)) $(patsubst %,-L%,$(LIBDIRS))
INCLUDE := $(patsubst %,-isystem %,$(INCLUDES)) \
	$(patsubst %,-iquote %,$(INCLUDEL))
FWORK := $(patsubst %,-framework %,$(FWORKS))

3PLIB_DBG  := $(patsubst %,$(3PLIBDIR)/%/lib%_dbg.$(A),$(3PLIBS))
3PLIB_REL  := $(patsubst %,$(3PLIBDIR)/%/lib%_rel.$(A),$(3PLIBS))
3PLIB_CHK  := $(patsubst %,$(3PLIBDIR)/%/lib%_chk.$(A),$(3PLIBS))
3PLIB_COV  := $(patsubst %,$(3PLIBDIR)/%/lib%_cov.$(A),$(3PLIBS))
3PLIB_ASAN := $(patsubst %,$(3PLIBDIR)/%/lib%_asan.$(A),$(3PLIBS))

TARGETS_DBG  :=
TARGETS_REL  :=
TARGETS_CHK  :=
TARGETS_COV  :=
TARGETS_ASAN :=

# specify all target filenames
EXEFILE_DBG  := $(PROJECT)_dbg$(EXE)
EXEFILE_REL  := $(PROJECT)_rel$(EXE)
EXEFILE_CHK  := $(PROJECT)_chk$(EXE)
EXEFILE_COV  := $(PROJECT)_cov$(EXE)
EXEFILE_ASAN := $(PROJECT)_asan$(EXE)
SOFILE_DBG   := $(PROJECT)_dbg.$(SO)
SOFILE_REL   := $(PROJECT)_rel.$(SO)
SOFILE_CHK   := $(PROJECT)_chk.$(SO)
SOFILE_COV   := $(PROJECT)_cov.$(SO)
SOFILE_ASAN  := $(PROJECT)_asan.$(SO)
AFILE_DBG    := $(PROJECT)_dbg.$(A)
AFILE_REL    := $(PROJECT)_rel.$(A)
AFILE_CHK    := $(PROJECT)_chk.$(A)
AFILE_COV    := $(PROJECT)_cov.$(A)
AFILE_ASAN   := $(PROJECT)_asan.$(A)

ifeq ($(strip $(EXEFILE)),1)
TARGETS_DBG  += $(EXEFILE_DBG)
TARGETS_REL  += $(EXEFILE_REL)
TARGETS_CHK  += $(EXEFILE_CHK)
TARGETS_COV  += $(EXEFILE_COV)
TARGETS_ASAN += $(EXEFILE_ASAN)
endif
ifeq ($(strip $(SOFILE)),1)
TARGETS_DBG  += $(SOFILE_DBG)
TARGETS_REL  += $(SOFILE_REL)
TARGETS_CHK  += $(SOFILE_CHK)
TARGETS_COV  += $(SOFILE_COV)
TARGETS_ASAN += $(SOFILE_ASAN)
endif
ifeq ($(strip $(AFILE)),1)
TARGETS_DBG  += $(AFILE_DBG)
TARGETS_REL  += $(AFILE_REL)
TARGETS_CHK  += $(AFILE_CHK)
TARGETS_COV  += $(AFILE_COV)
TARGETS_ASAN += $(AFILE_ASAN)
endif

ifeq ($(strip $(CPPFILES)),)
	LD := $(CC)
else
	LD := $(CXX)
endif

.PHONY: debug release check cov asan asan

ifeq ($(NDEBUG),1)
	CFLAGS += -DNDEBUG=1 -O2 -Wall
else
	CFLAGS += -O0 -g -w
endif

debug: CFLAGS += -O0 -g3 -UNDEBUG
debug: $(TARGETS_DBG)

release: CFLAGS += -O2 -DNDEBUG=1
release: $(TARGETS_REL)

check: CFLAGS += -Wextra -Werror -Os -DNDEBUG=1
check: $(TARGETS_CHK)

cov: CFLAGS += -O0 -g3 -UNDEBUG -fprofile-arcs -ftest-coverage
cov: LDFLAGS += -fprofile-arcs
cov: $(TARGETS_COV)

# address sanitised build for valgrind
ifeq ($(CC),clang)
asan: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O1 -g3 \
	-fno-common -fno-optimize-sibling-calls -fsanitize=undefined \
	-fno-sanitize-recover=all
else
asan: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -O1 -g \
	-fno-common -fno-optimize-sibling-calls
endif
asan: LDFLAGS += -fsanitize=address
asan: $(TARGETS_ASAN)

# Object file builds
%.cpp.o: %.cpp
	$(CXX) -c -o $@ $(CXXFLAGS) $(INCLUDE) $<

%.c.o: %.c
	$(CC) -c -o $@ $(CFLAGS) $(INCLUDE) $<

# Static library builds
$(AFILE_DBG): $(OFILES) $(3PLIB_DBG)
	$(AR) $(ARFLAGS) $@ $(OFILES)

$(AFILE_REL): $(OFILES)
	$(STRIP) -s $(OFILES) $(3PLIB_REL)
	$(AR) $(ARFLAGS) $@ $(OFILES)

$(AFILE_CHK): $(OFILES) $(3PLIB_CHK)
	$(AR) $(ARFLAGS) $@ $(OFILES)

$(AFILE_COV): $(OFILES) $(3PLIB_COV)
	$(AR) $(ARFLAGS) $@ $(OFILES)

$(AFILE_ASAN): $(OFILES) $(3PLIB_ASAN)
	$(AR) $(ARFLAGS) $@ $(OFILES)

# Shared library builds
$(SOFILE_DBG): $(OFILES) $(3PLIB_DBG)
	$(LD) $(LDFLAGS) -shared -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(SOFILE_REL): $(OFILES) $(3PLIB_REL)
	$(LD) $(LDFLAGS) -shared -o $@ $(LIB) $(3PLIBS) $(OFILES)
	$(STRIP) -s $(OFILES)

$(SOFILE_CHK): $(OFILES) $(3PLIB_CHK)
	$(LD) $(LDFLAGS) -shared -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(SOFILE_COV): $(OFILES) $(3PLIB_COV)
	$(LD) $(LDFLAGS) -shared -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(SOFILE_ASAN): $(OFILES) $(3PLIB_ASAN)
	$(LD) $(LDFLAGS) -shared -o $@ $(LIB) $(3PLIBS) $(OFILES)

# Executable builds
$(EXEFILE_DBG): $(OFILES) $(3PLIB_DBG)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(EXEFILE_REL): $(OFILES) $(3PLIB_REL)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)
	$(STRIP) -s $(OFILES)

$(EXEFILE_CHK): $(OFILES) $(3PLIB_CHK)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(EXEFILE_COV): $(OFILES) $(3PLIB_COV)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)

$(EXEFILE_ASAN): $(OFILES) $(3PLIB_ASAN)
	$(LD) $(LDFLAGS) -o $@ $(LIB) $(3PLIBS) $(OFILES)

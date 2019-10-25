# -*- coding: utf-8 -*-

ifneq ($(OS),Windows_NT)
UNAME := $(shell uname -s)
ifeq ($(strip $(UNAME)),Darwin)
# macOS
SO := dylib
ifeq "$(origin CC)" "default"
CC := $(shell whereis clang)
endif
ifeq "$(origin CXX)" "default"
CXX := $(shell whereis clang++)
endif
ifeq "$(origin CPP)" "default"
CPP := $(shell whereis clang) -E
endif
ifndef AR
AR := $(shell whereis ar)
endif
ifdef AR
ifeq "$(origin AR)" "default"
AR := $(shell whereis ar)
endif
endif
ifndef STRIP
# if GNU binutils is installed, $(which strip) returns GNU strip
# this will trash Mach-O binaries, so don’t use it
STRIP := $(shell whereis strip)
endif
ifdef STRIP
ifeq "$(origin STRIP)" "default"
STRIP := $(shell whereis strip)
endif
endif
else
# non-macOS *nix
SO := so
ifeq "$(origin CC)" "default"
CC := gcc
endif
ifeq "$(origin CXX)" "default"
CXX := g++
endif
ifeq "$(origin CPP)" "default"
CPP := gcc -E
endif
ifndef AR
AR := ar
endif
ifdef AR
ifeq "$(origin AR)" "default"
AR := ar
endif
endif
ifndef STRIP
STRIP := strip
endif
ifdef STRIP
ifeq "$(origin STRIP)" "default"
STRIP := strip
endif
endif
endif # uname -s

# Deterministic builds
SOURCE_DATE_EPOCH := 0
ZERO_AR_DATE := 1
CFLAGS := -ffile-prefix-map=OLD=NEW -frandom-seed

export UNAME
export SO
export CC
export CXX
export CPP
export AR
export STRIP
export CFLAGS
export ZERO_AR_DATE
export SOURCE_DATE_EPOCH

endif # not WinNT

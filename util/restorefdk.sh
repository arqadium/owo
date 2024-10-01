#!/bin/sh
#######################################################################
##                         Thoth Game Engine                         ##
##                                                                   ##
##               Copyright (C) 2019-2024 ARQADIUM LLC.               ##
##                        All rights reserved                        ##
#######################################################################

## This is a maintenance script to cope with the fact that clang-format
## is non-deterministic and will modify sufficiently complex code files
## on every single run even though they have not semantically changed.
## In this repository, the issue is limited to FDK AAC sources, though
## more locations can be added with additional git restore runs.

command -v git >/dev/null || {
	/bin/echo 'please install git before using this script.';
	/bin/echo 'exiting...';
	exit 1;
}

make=make;
# macOS needs brew's semi-casked GNU make
command -v gmake >/dev/null && make=gmake;

# figure out where we are and go one level up, saving cwd to return to
cwd="$(pwd)"
dir="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"

CDPATH= cd "${dir}/..";

# git restore will trip over build artefacts
# we tried *.h, it doesn't like it...
if test "$(find src/fdkaac -type f -name '*.o')" != ''; then
stdbuf -o0 /bin/echo -n \
	'Cleaning repository to prevent git from picking up ofiles... ';
$make clean >/dev/null;
stdbuf -o0 /bin/echo 'done.';
fi

stdbuf -o0 /bin/echo -n 'Restoring presumably unmodified sources... ';
git restore include/fdkaac/*;
git restore src/fdkaac/*;
stdbuf -o0 /bin/echo 'done.';

CDPATH= cd "${cwd}";
exit 0;

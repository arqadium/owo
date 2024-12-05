#!/bin/sh
#######################################################################
##                         Thoth Game Engine                         ##
##                                                                   ##
##               Copyright (C) 2019-2024 ARQADIUM LLC.               ##
##                        All rights reserved                        ##
#######################################################################

## This is a helper script to fetch headers and library stubs for
## cross-compiling to the various platforms Thoth runs on.

# Current SDL version: 3.1.6

# Current platforms supported:
# - winnt64
# - darwin
# - linux64

echo='stdbuf -o0 /bin/echo';
# try to get coreutils' echo if available
command -v gecho >/dev/null && echo='stdbuf -o0 gecho';
echop="${echo} -n";
echod="${echo} done.";
echof="${echo} hold it!";

command -v 7z >/dev/null || {
	${echo} 'Please install 7z before using this script.';
	${echo} 'Exiting...';
	exit 1;
};

command -v curl >/dev/null || {
	${echo} 'Please install curl before using this script.';
	${echo} 'Exiting...';
	exit 1;
};

command -v tar >/dev/null || {
	${echo} 'Please install tar before using this script.';
	${echo} 'Exiting...';
	exit 1;
};

command -v unzip >/dev/null || {
	${echo} 'Please install unzip before using this script.';
	${echo} 'Exiting...';
	exit 1;
};

sdlver='3.1.6';
arc_prefix='https://github.com/libsdl-org/SDL/releases/download/'\
"preview-${sdlver}";
winnt64_run="${arc_prefix}/SDL3-${sdlver}-win32-x64.zip";
darwin_run="${arc_prefix}/SDL3-${sdlver}.dmg";
winnt64_dev="${arc_prefix}/SDL3-devel-${sdlver}-mingw.tar.gz";

cat=cat;
# try to get coreutils' cat if available
command -v gcat >/dev/null && cat=gcat;

dirname=dirname;
# try to get coreutils' dirname if available
command -v gdirname >/dev/null && dirname=gdirname;

ls=ls;
# try to get coreutils' ls if available
command -v gls >/dev/null && ls=gls;

mkdir=mkdir;
# try to get coreutils' mkdir if available
command -v gmkdir >/dev/null && mkdir=gmkdir;

mv=mv;
# try to get coreutils' mv if available
command -v gmv >/dev/null && mv=gmv;

pwd=pwd;
# try to get coreutils' pwd if available
command -v gpwd >/dev/null && pwd=gpwd;

rm=rm;
# try to get coreutils' rm if available
command -v grm >/dev/null && rm=grm;

rmdir=rmdir;
# try to get coreutils' rmdir if available
command -v grmdir >/dev/null && rmdir=grmdir;

test=test;
# try to get coreutils' test if available
command -v gtest >/dev/null && test=gtest;

# figure out where we are and go one level up, saving cwd to return to
cwd="$(${pwd})";
dir="$(CDPATH= cd -- "$(${dirname} -- "$0")" && ${pwd})";

CDPATH= cd "${dir}/..";

${test} -d build || ${mkdir} build;

# this is the subdirectory we are authoring so we must ensure it is
# unmolested
${test} -d build/3rdparty && {
	${echop} 'Dirty 3rdparty directory found. Removing it... ';
	${rm} -rf build/3rdparty;
	${echod};
};
${mkdir} build/3rdparty;

# make sure the logs directory is available for us
# but don't disturb other logs if it already exists
${test} -d build/logs || ${mkdir} build/logs;
log=build/logs/getdeps.log;

#${echop} 'Downloading SDL3 MinGW headers... ';
#curl -fsSL -o build/3rdparty/sdl3-mingw.tar.gz 2>${log} \
#"${winnt64_dev}";
#r="$?";
#${test} "${r}" = '0' || {
#	${echof};
#	${echo} "curl download failed; exit code ${r}.";
#	# print stderr if there was anything
#	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
#	${echo} 'Aborting...';
#	exit 1;
#};
#${echod};

#${echop} 'Downloading SDL3 MinGW runtime DLL... ';
#curl -fsSL -o build/3rdparty/sdl3.zip 2>${log} "${winnt64_run}";
#r="$?";
#${test} "${r}" = '0' || {
#	${echof};
#	${echo} "curl download failed; exit code ${r}.";
#	# print stderr if there was anything
#	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
#	${echo} 'Aborting...';
#	exit 1;
#};
#${echod};

${echop} 'Downloading SDL3 macOS development disk image... ';
curl -fsSL -o build/3rdparty/sdl3.dmg 2>${log} "${darwin_run}";
r="$?";
${test} "${r}" = '0' || {
	${echof};
	${echo} "curl download failed; exit code ${r}.";
	# print stderr if there was anything
	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
	${echo} 'Aborting...';
	exit 1;
};
${echod};

#${echop} 'Untarballing SDL3 MinGW headers... ';
#${mkdir} build/3rdparty/extract;
#tar -xf build/3rdparty/sdl3-mingw.tar.gz -C build/3rdparty/extract \
#2>${log};
#r="$?";
#${test} "${r}" = '0' || {
#	${echof};
#	${echo} "tar extraction failed; exit code ${r}.";
#	# print stderr if there was anything
#	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
#	${echo} 'Aborting...';
#	exit 1;
#};
#tardir="build/3rdparty/extract/$(${ls} -1 build/3rdparty/extract)";
#${mv} "${tardir}" build/3rdparty/sdl3-mingw;
#${rmdir} build/3rdparty/extract;
#${echod};

#${echop} 'Unzipping SDL3 MinGW runtime DLL... ';
#unzip -p build/3rdparty/sdl3.zip SDL3.dll 2>${log} \
#> build/3rdparty/SDL3.dll;
#r="$?";
#${test} "${r}" = '0' || {
#	${echof};
#	${echo} "unzip failed; exit code ${r}.";
#	# print stderr if there was anything
#	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
#	${echo} 'Aborting...';
#	exit 1;
#};
#${echod};

${echop} 'Extracting macOS development disk image... ';
${mkdir} build/3rdparty/extract;
7z x build/3rdparty/sdl3.dmg -obuild/3rdparty/extract 1>/dev/null \
2>${log};
r="$?";
${test} "${r}" = '0' || {
	${echof};
	${echo} "7zip extraction failed; exit code ${r}.";
	# print stderr if there was anything
	${test} "$(${cat} "${log}")" != '' && ${cat} "${log}";
	${echo} 'Aborting...';
	exit 1;
};
dmgdir="build/3rdparty/extract/$(${ls} -1 build/3rdparty/extract)";
${mv} build/3rdparty/extract/SDL3/SDL3.xcframework/macos-arm64_x86_64\
/SDL3.framework build/3rdparty/SDL3.framework;
${rm} -rf build/3rdparty/extract;
${rm} build/3rdparty/sdl3.dmg;
${echod};

${echop} 'Fixing symlinks in extracted disk image... ';
CDPATH= cd build/3rdparty/SDL3.framework/Versions;
target="$(${cat} Current)";
${rm} Current;
ln -sf "${target}" Current;
CDPATH= cd ..;
target="$(${cat} Headers)";
${rm} Headers;
ln -sf "${target}" Headers;
target="$(${cat} Resources)";
${rm} Resources;
ln -sf "${target}" Resources;
target="$(${cat} SDL3)";
${rm} SDL3;
ln -sf "${target}" SDL3;
CDPATH= cd ../../..;
${echod};

CDPATH= cd "${cwd}";

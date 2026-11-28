# MAKEFILE of Koncentracja for MS-DOS/FreeDOS (use with Mathew Carr's DJGPP cross-compilation environment with Allegro 4.2.3-sb, for use on Windows (https://www.mrdictionary.net/allegro/); requires 'upx' to build)


export UPX_PATH := $(UPX_PATH)

CC = gcc

INC = -Iinclude
SRC = src/*.c
CFLAGS = -Wall -fexceptions
LIB = -lalleg
LDFLAGS = 

INC_DEBUG = $(INC)
SRC_DEBUG = $(SRC)
CFLAGS_DEBUG = $(CFLAGS) -g -O0 -Wextra
LIB_DEBUG = $(LIB)
LDFLAGS_DEBUG = $(LDFLAGS)
OUTDIR_DEBUG = bin/Debug
OUT_DEBUG = $(OUTDIR_DEBUG)/KONCENTR.EXE

INC_RELEASE = $(INC)
SRC_RELEASE = $(SRC)
CFLAGS_RELEASE = $(CFLAGS) -O3
LIB_RELEASE = $(LIB)
LDFLAGS_RELEASE = $(LDFLAGS) -s
OUTDIR_RELEASE = bin/Release
OUT_RELEASE = $(OUTDIR_RELEASE)/KONCENTR.EXE

all: debug release

before_debug:
	@echo -e "[BEGIN] Step: before_debug\n";
	rm -rf $(OUTDIR_DEBUG)
	mkdir -p $(OUTDIR_DEBUG)
	@echo -e "\n[END] Step: before_debug\n";

after_debug:
	@echo -e "[BEGIN] Step: after_debug\n";
	cp -r common/* $(OUTDIR_DEBUG)/
	@echo -e "\n[END] Step: after_debug\n";

debug: before_debug out_debug after_debug

out_debug:
	@echo -e "[BEGIN] Step: out_debug\n";
	$(CC) $(CFLAGS_DEBUG) $(INC_DEBUG) $(SRC_DEBUG) -o $(OUT_DEBUG) $(LDFLAGS_DEBUG) $(LIB_DEBUG)
	@echo -e "\n[END] Step: out_debug\n";

before_release:
	@echo -e "[BEGIN] Step: before_release\n";
	rm -rf $(OUTDIR_RELEASE)
	mkdir -p $(OUTDIR_RELEASE)
	@echo -e "\n[END] Step: before_release\n";

after_release:
	@echo -e "[BEGIN] Step: after_release\n";
	$(UPX_PATH)/upx $(OUT_RELEASE)
	cp -r common/* $(OUTDIR_RELEASE)/
	@echo -e "\n[END] Step: after_release\n";

release: before_release out_release after_release

out_release:
	@echo -e "[BEGIN] Step: out_release\n";
	$(CC) $(CFLAGS_RELEASE) $(INC_RELEASE) $(SRC_RELEASE) -o $(OUT_RELEASE) $(LDFLAGS_RELEASE) $(LIB_RELEASE)
	@echo -e "\n[END] Step: out_release\n";


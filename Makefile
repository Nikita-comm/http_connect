######################################################################
#-------------------- Пользовательские настроики --------------------#

# Используемый компилятор #
CC         = gcc
CC_OBJCOPY = objcopy
CC_OBJDUMP = objdump
CC_GDB     = gdb

# Подключаемые директории #
PATH_SRC    := source
PATH_INC    := include
PATH_LIB    := 
PATH_STATIC := 
PATH_LINK   := 

# Игнорируемые файлы #
IGNORE_FILES = 

# Директории объектных и исполняемых файлов #
PATH_BUILD = build
PATH_OUT   = output

# Наименование выходных файлов #
OUT_FILES = server

# Флаги компиляции #
CFLAGS_CROSS = 
CFLAGS_WARN  = -Wall -Wextra
CFLAGS_ERR   = -Werror=enum-conversion -Werror=return-type -Werror=float-equal -Werror=switch -Werror=implicit-fallthrough
CFLAGS_DEF   = 

CFLAGS = $(CFLAGS_DEF) $(CFLAGS_WARN) $(CFLAGS_ERR) \
         -std=c17 -g $(CFLAGS_CROSS)


MHD_PREFIX ?= $(HOME)/.local/opt/libmicrohttpd-http
PATH_INC := include $(MHD_PREFIX)/include

# Флаги линковки #
LDFLAGS = -static $(MHD_PREFIX)/lib/libmicrohttpd.a -pthread

#--------------------------------------------------------------------#
######################################################################



RM         := rm
MKDIR      := mkdir
TOUCH      := touch

.PHONY: all clean build
.IGNORE: clean
.SILENT:

all: clean build

clean:
	$(RM) -r $(PATH_BUILD)
	$(RM) -r $(PATH_OUT)

SRC    := $(foreach n_DIR,$(PATH_SRC),$(wildcard $(n_DIR)/*.*))
SRC    := $(filter-out $(IGNORE_FILES),$(SRC))
INC    := $(foreach n_DIR,$(PATH_INC),$(wildcard $(n_DIR)/*.*))
STATIC := $(if $(PATH_STATIC),\
             $(foreach n_DIR,$(PATH_STATIC),$(wildcard $(n_DIR)/*.a)),\
             $(wildcard *.a))
LINK   := $(if $(PATH_LINK),\
             $(foreach n_DIR,$(PATH_LINK),$(wildcard $(n_DIR)/*.ld)),\
             $(wildcard *.ld))
OBJ_C   := $(patsubst %.c,$(PATH_BUILD)/%.o,$(filter %.c,$(SRC)))
OBJ_S   := $(patsubst %.s,$(PATH_BUILD)/%.o,$(filter %.s,$(SRC)))
OBJ_ASM := $(patsubst %.asm,$(PATH_BUILD)/%.o,$(filter %.asm,$(SRC)))
OBJ      = $(OBJ_C) $(OBJ_S) $(OBJ_ASM)
OUT      = $(PATH_OUT)/$(OUT_FILES)

# Временная метка для обновления Makefile #
.makefile.stamp: Makefile
	$(MAKE) clean
	@ $(TOUCH) $@

build: .makefile.stamp $(OUT)

# Получение объектных файлов #
$(OBJ_C): $(PATH_BUILD)/%.o: %.c $(INC)
	@ $(MKDIR) -p $(@D)
	$(CC) -c -o $@ $< $(patsubst %,-I %,$(PATH_INC)) $(CFLAGS)

# Линковка, получение EXE-файла #
$(OUT): $(OBJ) $(LIB_OBJ) $(LINK) $(STATIC)
	@ $(MKDIR) -p $(@D)
	$(CC) $(filter %.o,$^) -o $@ $(patsubst %.ld,-T %.ld,$(LINK)) $(CFLAGS) $(LDFLAGS)

# Получение листинг-файла #
$(filter %_listing.txt,$(OUT)): $(filter %.elf,$(OUT))
	@ $(MKDIR) -p $(@D)
	$(CC_OBJDUMP) -S -d -F $^ > $@

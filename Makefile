######################################################################
#-------------------- Пользовательские настроики --------------------#

# Путь до инструментов #
TOOLS_PATH = $(CURDIR)/tools/win64-20.0/bin

# Используемый компилятор #
CC         = $(TOOLS_PATH)/gcc.exe
CC_OBJCOPY = $(TOOLS_PATH)/objcopy.exe
CC_OBJDUMP = $(TOOLS_PATH)/objdump.exe
CC_GDB     = $(TOOLS_PATH)/gdb.exe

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
OUT_FILES = output.exe

# Флаги компиляции #
CFLAGS_CROSS = 
CFLAGS_WARN  = -Wall -Wextra
CFLAGS_ERR   = -Werror=enum-conversion -Werror=return-type -Werror=float-equal -Werror=switch -Werror=implicit-fallthrough
CFLAGS_DEF   = 

CFLAGS = $(CFLAGS_DEF) $(CFLAGS_WARN) $(CFLAGS_ERR) \
         -std=c17 -g $(CFLAGS_CROSS)

#--------------------------------------------------------------------#
######################################################################



RM    = $(TOOLS_PATH)/rm.exe
MKDIR = $(TOOLS_PATH)/mkdir.exe
TOUCH = $(TOOLS_PATH)/touch.exe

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
OUT = $(PATH_OUT)/$(OUT_FILES)
#OUT      = $(PATH_OUT)/$(OUT_FILES).elf \
#           $(PATH_OUT)/$(OUT_FILES).bin \
#           $(PATH_OUT)/$(OUT_FILES).fsbl \
#           $(PATH_OUT)/$(OUT_FILES).fsbl.hex \
#           $(PATH_OUT)/$(OUT_FILES)_listing.txt

#--- Подключение библиотеки ---#
#include $(PATH_LIB)/Make_lib.mk
#PATH_INC += $(LIB_PATH_INC)
#INC      += $(LIB_INC)
#STATIC   += $(LIB_STATIC)
#LINK     += $(LIB_LINK)
################################

.makefile.stamp: Makefile
	$(MAKE) clean
	@ $(TOUCH) $@

build: .makefile.stamp $(OUT)

# Получение объектных файлов #
$(OBJ_C): $(PATH_BUILD)/%.o: %.c $(INC)
	@ $(MKDIR) -p $(@D)
	$(CC) -c -o $@ $< $(patsubst %,-I %,$(PATH_INC)) $(CFLAGS)
$(OBJ_S): $(PATH_BUILD)/%.o: %.s $(INC)
	@ $(MKDIR) -p $(@D)
	$(CC) -c -o $@ $< $(patsubst %,-I %,$(PATH_INC)) $(CFLAGS)
$(OBJ_ASM): $(PATH_BUILD)/%.o: %.asm $(INC)
	@ $(MKDIR) -p $(@D)
	$(CC) -c -o $@ $< $(patsubst %,-I %,$(PATH_INC)) $(CFLAGS)

# Линковка, получение ELF-файла #
$(filter %.elf,$(OUT)): $(OBJ) $(LIB_OBJ) $(LINK) $(STATIC)
	@ $(MKDIR) -p $(@D)
	$(CC) $(filter %.o,$^) -o $@ $(patsubst %.ld,-T %.ld,$(LINK)) $(CFLAGS)

# Линковка, получение EXE-файла #
$(filter %.exe,$(OUT)): $(OBJ) $(LIB_OBJ) $(LINK) $(STATIC)
	@ $(MKDIR) -p $(@D)
	$(CC) $(filter %.o,$^) -o $@ $(patsubst %.ld,-T %.ld,$(LINK)) $(CFLAGS)

# Получение листинг-файла #
$(filter %_listing.txt,$(OUT)): $(filter %.elf,$(OUT))
	@ $(MKDIR) -p $(@D)
	$(CC_OBJDUMP) -S -d -F $^ > $@

# Получение BIN-файла #
$(filter %.bin,$(OUT)): $(filter %.elf,$(OUT))
	@ $(MKDIR) -p $(@D)
	$(CC_OBJCOPY) -O binary $^ $@

# Получение FSBL-файла #
$(filter %.fsbl,$(OUT)): $(filter %.elf,$(OUT))
	@ $(MKDIR) -p $(@D)
	python $(PATH_LIB)/make_fsbl.py .

# Получение HEX-файла #
$(filter %.hex,$(OUT)): $(filter %.fsbl,$(OUT)) $(filter %.elf,$(OUT))
	@ $(MKDIR) -p $(@D)
	$(CC_OBJCOPY) --srec-forceS3 --srec-len=16 -I binary -O srec $< $@











################################################################################
# Продолжение после строки 132 за пределами кадра Make1.jpg.

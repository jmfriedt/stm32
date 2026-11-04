PATH:=/home/jmfriedt/qemu_stm32/arm-softmmu:$(PATH)
# PATH:=$(HOME)/qemu_stm32/arm-softmmu:$(PATH)
PROJ_NAME =test
SRCS=lorenz_fixed.o fixed.o
DIRECTORY=/home/jmfriedt/libopencm3

BOARD ?= stm32f103
ifneq ($(BOARD),pc)
CC = arm-none-eabi-gcc
CFLAGS = -Wall -Wextra -O2 -g -mthumb --static  -nostartfiles
LDFLAGS = -O2 -g -L$(DIRECTORY)/lib -T$(LINKER_SCRIPT) -lm 
else
CC = gcc
CFLAGS = -I../
endif

ifeq ($(BOARD),stm32f103)
    CFLAGS += -DSTM32F1
    MCU_FLAGS = -mcpu=cortex-m3
    LINKER_SCRIPT=../stm32f1.ld 
    SRCS += uart_f1.o
    LDFLAGS += -lopencm3_stm32f1 # -lc -lnosys
else ifeq ($(BOARD),stm32f100)
    CFLAGS += -DSTM32F1 -DSTM32F10X_LD_VL
    LINKER_SCRIPT=../stm32f1.ld 
    SRCS += uart_f1.o
    LDFLAGS += -Wl,--gc-sections -Wl,--static
    LDFLAGS += -lopencm3_stm32f1 -lc -lnosys # -nostartfiles
else ifeq ($(BOARD),stm32f4)
    CFLAGS += -DSTM32F4
    MCU_FLAGS = -mcpu=cortex-m4 -mfloat-abi=hard -mfpu=fpv4-sp-d16
    SRCS += uart_f4.o
    LINKER_SCRIPT=../stm32f4-discovery.ld 
    LDFLAGS += -lopencm3_stm32f4 # -lc -lnosys
else ifeq ($(BOARD),stellaris)
    CFLAGS += -mhard-float -mfloat-abi=hard
    MCU_FLAGS = -mfpu=fpv4-sp-d16 -mcpu=cortex-m4
    LINKER_SCRIPT=../stellaris.ld
    SRCS += uart_stellaris.o
    LDFLAGS += -mhard-float -mfloat-abi=hard -mfpu=fpv4-sp-d16
    LDFLAGS += -lopencm3_lm4f # -lc -lnosys
else ifeq ($(BOARD),pc)
    SRCS += uart_pc.o
else
    $(error Unsupported BOARD '$(BOARD)')
endif

CFLAGS += $(MCU_FLAGS)
CFLAGS += -I$(DIRECTORY)/include

all:$(PROJ_NAME).bin

$(PROJ_NAME).bin: $(PROJ_NAME).elf
ifneq ($(BOARD),pc)
	arm-none-eabi-objcopy -Obinary $(PROJ_NAME).elf $(PROJ_NAME).bin
else
	cp $(PROJ_NAME).elf $(PROJ_NAME).bin
endif

$(PROJ_NAME).elf: $(SRCS)
	$(CC) $(CFLAGS) -o $(PROJ_NAME).elf $(SRCS) $(LDFLAGS)

uart_f1.o: ../uart_f1.c
	$(CC) $(CFLAGS) -c ../uart_f1.c

uart_f4.o: ../uart_f4.c
	$(CC) $(CFLAGS) -c ../uart_f4.c

uart_pc.o: ../uart_pc.c
	$(CC) $(CFLAGS) -c ../uart_pc.c

lorenz_fixed.o: lorenz_fixed.c
	$(CC) $(CFLAGS) -c lorenz_fixed.c

lorenz_float.o: lorenz_float.c
	$(CC) $(CFLAGS) -c lorenz_float.c

main_uart.o: main_uart.c
	$(CC) $(CFLAGS) -c main_uart.c

fixed.o: fixed.c
	$(CC) $(CFLAGS) -c fixed.c

clean:
	rm *.o $(PROJ_NAME).elf $(PROJ_NAME).bin

flash: $(PROJ_NAME).bin
ifeq ($(BOARD),stm32f103)
	stm32flash.sh -w $(PROJ_NAME).bin /dev/ttyUSB0
else ifeq ($(BOARD),stm32f100)
	st-flash write $(PROJ_NAME).bin 0x8000000
endif
        
qemu: $(PROJ_NAME).bin
ifeq ($(BOARD),stm32f103)
	# qemu-system-arm -M stm32-p103 -serial stdio -serial stdio -serial stdio -kernel $(PROJ_NAME).bin
else ifeq ($(BOARD),stm32f100)
	qemu-system-arm -M stm32-vl-discovery -serial stdio -kernel $(PROJ_NAME).bin
else ifeq ($(BOARD),stellaris)
        qemu-system-arm -cpu cortex-m3 -machine lm3s6965evb -nographic -vga none -net none -serial mon:stdio -kernel $(PROJ_NAME).elf
endif

qemu-gdb: $(PROJ_NAME).bin
	qemu-system-arm -M stm32-vl-discovery -s -serial stdio -serial stdio -serial stdio -kernel $(PROJ_NAME).bin

CROSS  ?= arm-none-eabi-
HOSTCC ?= gcc
BUILD  := build

ARMFLAGS := -mcpu=arm7tdmi -marm -Os -g -std=c99 -Wall -Wextra -Werror \
            -ffreestanding -fdata-sections -ffunction-sections -Icommon
LDFLAGS  := -nostdlib -Wl,--gc-sections -T common/lpc2129.ld
HOSTFLAGS := -std=gnu99 -g -Wall -Wextra -Werror -DHOST_TEST -Icommon -Inode_a -Inode_b \
             -fsanitize=address,undefined -fno-sanitize-recover

COMMON := common/startup.S common/system.c common/timer.c common/can.c
NODE_A := $(COMMON) common/adc.c node_a/main.c node_a/node_a.c node_a/eint.c
NODE_B := $(COMMON) node_b/main.c node_b/cluster.c node_b/lcd.c
HEADERS := $(wildcard common/*.h node_a/*.h node_b/*.h) common/lpc2129.ld

.PHONY: all test clean
all: $(BUILD)/node_a.hex $(BUILD)/node_b.hex

$(BUILD)/node_a.elf: $(NODE_A) $(HEADERS) | $(BUILD)
	$(CROSS)gcc $(ARMFLAGS) $(LDFLAGS) $(NODE_A) -lgcc -o $@
	$(CROSS)size $@

$(BUILD)/node_b.elf: $(NODE_B) $(HEADERS) | $(BUILD)
	$(CROSS)gcc $(ARMFLAGS) $(LDFLAGS) $(NODE_B) -lgcc -o $@
	$(CROSS)size $@

%.hex: %.elf
	$(CROSS)objcopy -O ihex $< $@

test: | $(BUILD)
	$(HOSTCC) $(HOSTFLAGS) tests/test_node_a.c node_a/node_a.c node_a/eint.c -o $(BUILD)/test_node_a
	$(HOSTCC) $(HOSTFLAGS) tests/test_cluster.c node_b/cluster.c -o $(BUILD)/test_cluster
	$(HOSTCC) $(HOSTFLAGS) tests/test_can.c common/can.c common/adc.c -o $(BUILD)/test_can
	$(BUILD)/test_node_a
	$(BUILD)/test_cluster
	$(BUILD)/test_can

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)

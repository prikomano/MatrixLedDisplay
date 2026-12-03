
BOARD        := esp32:esp32:esp32c3:CDCOnBoot=cdc
PORT         := /dev/ttyACM0
BAUD         := 115200
PROJECT_NAME := $(notdir $(CURDIR))
BUILD_DIR    := $(HOME)/.cache/arduino-builds/$(PROJECT_NAME)

.PHONY: all build upload monitor cdb clean

all: build

build:
	mkdir -p $(BUILD_DIR)
	arduino-cli compile --fqbn $(BOARD) --build-path $(BUILD_DIR) .
	cp -f $(BUILD_DIR)/compile_commands.json compile_commands.json

cdb:
	mkdir -p $(BUILD_DIR)
	arduino-cli compile --fqbn $(BOARD) --only-compilation-database --build-path $(BUILD_DIR) .
	cp -f $(BUILD_DIR)/compile_commands.json compile_commands.json

upload: build
	arduino-cli upload -p $(PORT) --fqbn $(BOARD) --input-dir $(BUILD_DIR)

monitor:
	arduino-cli monitor -p $(PORT) -c baudrate=$(BAUD)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json


TARGET_NAME = GameBuddyClient
BUILD_DIR = build
TARGET = $(BUILD_DIR)/$(TARGET_NAME)

SRC_FILES = $(wildcard src/*.c)

INCLUDE_DIR = inc

all: $(TARGET)

$(TARGET): $(SRC_FILES)
	gcc -Wall -g -I $(INCLUDE_DIR) -o $(TARGET) $(SRC_FILES)
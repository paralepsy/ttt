CFLAGS := -std=c99 -Wall -Wextra -Wpedantic -DTTT_VERSION=\"1.0.0\"

SRC_DIR := src
BLD_DIR := build

TARGET := $(BLD_DIR)/ttt

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(BLD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS) | $(BLD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BLD_DIR)/%.o: $(SRC_DIR)/%.c | $(BLD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BLD_DIR):
	mkdir -p $(BLD_DIR)

clean:
	rm -rf $(BLD_DIR)

.PHONY: all clean

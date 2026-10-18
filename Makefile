CFLAGS := -std=c99 -Wall -Wextra -Wpedantic -D_GNU_SOURCE -DTTT_VERSION=\"1.0.0\"

SRC_DIR := src
BLD_DIR := build

TARGET := $(BLD_DIR)/ttt
PREFIX := /usr/local/bin

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(BLD_DIR)/%.o, $(SRCS))

FORMAT_FILES := $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/*.h)

all: $(TARGET)

$(TARGET): $(OBJS) | $(BLD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BLD_DIR)/%.o: $(SRC_DIR)/%.c | format
	$(CC) $(CFLAGS) -c $< -o $@

format: | $(BLD_DIR)
	clang-format -i $(FORMAT_FILES)

$(BLD_DIR):
	mkdir -p $(BLD_DIR)

clean:
	rm -rf $(BLD_DIR) compile_commands.json

install: $(TARGET)
	mkdir -p $(PREFIX)
	cp $(TARGET) $(PREFIX)/ttt
	chmod 755 $(PREFIX)/ttt

install_link: $(TARGET)
	mkdir -p $(PREFIX)
	ln -sf $(CURDIR)/$(TARGET) $(PREFIX)/ttt

uninstall:
	rm -f $(PREFIX)/ttt

.PHONY: all clean format install uninstall

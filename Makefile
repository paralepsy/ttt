CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -D_GNU_SOURCE -DTTT_VERSION=\"1.0.0\" -MMD -MP
PREFIX = /usr/local/bin
BINARY = ttt
TARGET = bld/$(BINARY)

SRCS = $(wildcard src/*.c)
HDRS = $(wildcard src/*.h)
OBJS = $(patsubst src/%.c, bld/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)

all: bld/.formatted $(TARGET)

bld/.formatted: $(SRCS) $(HDRS) | build_dir
	clang-format -i $(SRCS) $(HDRS)
	@touch $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

bld/%.o: src/%.c | build_dir
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)

format:
	clang-format -i $(SRCS) $(HDRS)

build_dir:
	mkdir -p bld

clean:
	rm -rf compile_commands.json bld

install: $(TARGET)
	mkdir -p $(PREFIX)
	cp $(TARGET) $(PREFIX)/$(BINARY)
	chmod 755 $(PREFIX)/$(BINARY)

install_link: $(TARGET)
	mkdir -p $(PREFIX)
	ln -sf $(abspath $(TARGET)) $(PREFIX)/$(BINARY)

uninstall:
	rm -f $(PREFIX)/$(BINARY)

.PHONY: all clean format install install_link uninstall build_dir

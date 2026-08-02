BUILD_DIR ?= ../gstreamer/build
PKG_CONFIG_PATH := $(BUILD_DIR)/meson-uninstalled:$(PKG_CONFIG_PATH)
export PKG_CONFIG_PATH

CC ?= cc
CFLAGS += -Wall -Wextra -O2 $(shell pkg-config --cflags gstreamer-1.0)
LDLIBS += $(shell pkg-config --libs gstreamer-1.0)

all: seek_play

seek_play: seek_play.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f seek_play

.PHONY: all clean

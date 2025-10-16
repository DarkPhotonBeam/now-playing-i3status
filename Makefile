# Makefile for my_logger

CC = gcc
CFLAGS = -Wall -Wextra -O2
INC = -I/usr/include/playerctl -I/usr/include/glib-2.0 -I/usr/lib/x86_64-linux-gnu/glib-2.0/include -I/usr/include/gio-unix-2.0 -I/usr/include/libmount -I/usr/include/blkid -pthread
LIBS = -lplayerctl -lgobject-2.0 -lglib-2.0

TARGET = now-playing-i3status
SRCS = src/main.c src/file_writer.c src/dbus_helper.c
OBJS = $(SRCS:.c=.o)

PREFIX = /usr/local
BINDIR = $(PREFIX)/bin
SYSTEMD_DIR = /etc/systemd/system
SERVICE = now-playing-i3status.service

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(INC) -o $@ $^ $(LIBS)

%.o: %.c %.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

install: $(TARGET) $(SERVICE)
	# Install binary
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

	# Install systemd service
	install -Dm644 $(SERVICE) $(DESTDIR)$(SYSTEMD_DIR)/$(SERVICE)

	# Reload and enable service (only if running as root and not using DESTDIR)
ifneq ($(DESTDIR),)
	@echo "Skipping systemctl actions because DESTDIR is set."
else
	systemctl daemon-reload
	systemctl enable --now $(SERVICE)
endif

uninstall:
	systemctl disable --now $(SERVICE) || true
	rm -f $(SYSTEMD_DIR)/$(SERVICE)
	rm -f $(BINDIR)/$(TARGET)
	systemctl daemon-reload || true

clean:
	rm -f $(OBJS) $(TARGET)
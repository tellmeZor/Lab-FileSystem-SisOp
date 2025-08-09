CC = gcc
CFLAGS := -ggdb3 -O2 -Wall -std=c11 -D_FILE_OFFSET_BITS=64
CFLAGS += -Wno-unused-function -Wvla

# Flags for FUSE
LDLIBS := $(shell pkg-config fuse --cflags --libs)

# Name for the filesystem!
FS_NAME := fisopfs


SRCS := fisopfs.c funciones.c
OBJS := $(SRCS:.c=.o)

all: build
	

build: $(FS_NAME)

$(FS_NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


format: .clang-files .clang-format
	xargs -r clang-format -i <$<

docker-build:
	./dock build

docker-run:
	./dock run

docker-exec:
	./dock exec

test:
	chmod +x tests.sh
	./test.sh

clean:
	rm -rf $(EXEC) .o core vgcore. $(FS_NAME)

.PHONY: all build clean format docker-build docker-run docker-exec
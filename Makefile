CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2
TARGET = lab_sim

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

asan: main.c
	$(CC) -Wall -Wextra -Werror -std=c11 -g -fsanitize=address,undefined main.c -o $(TARGET)_asan

clean:
	rm -f $(TARGET) $(TARGET)_asan

.PHONY: all asan clean

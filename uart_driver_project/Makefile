CC = gcc
CFLAGS = -Wall -Iinclude

SRC = src/main.c src/uart.c
OBJ = $(SRC:.c=.o)

uart.elf: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o uart.elf

clean:
	rm -f $(OBJ) uart.elf

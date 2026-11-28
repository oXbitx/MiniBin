NAME = minibin
CC = cc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude
LDLIBS = -lm

SRC = src/main.c \
      src/core/binary_reader.c \
      src/detection/detector.c \
      src/formats/elf/elf_parser.c \
      src/formats/pe/pe_parser.c \
      src/analysis/hex_viewer.c \
      src/analysis/strings.c \
      src/analysis/entropy.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDLIBS) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

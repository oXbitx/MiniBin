NAME = test

CC = cc
CFLAGS = -Wall -Werror -Wextra

INCLUDES = -I include

SRCS = src/binary_reader.c\
			 src/detector.c\
			 src/elf_parser.c\
			 tests/main.c

all: 
	@$(CC) $(CFLAGS) $(INCLUDES) $(SRCS) -o $(NAME)




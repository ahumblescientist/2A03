CFILES = main.cpp
HFILES = Makefile
FILES = $(CFILES) $(HFILES)
CC = gcc
OUT = bin/main
FLAGS = -ggdb3 -O0 -lm -o $(OUT)


main: $(FILES)
	$(CC) $(CFILES) $(FLAGS)

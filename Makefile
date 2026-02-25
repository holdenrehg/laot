.PHONY: all
build:
	clang -std=c99 -pedantic -O2 -Wall -Wextra -o program main.c
lint:
	clang-format -i main.c laot.h
run:build
	./program

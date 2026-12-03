CC = cc
CFLAGS = -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Wall -Wextra -pedantic
ev: main.c engine.c engine.h
	$(CC) $(CFLAGS) main.c engine.c -o ev
cli: ev
	./ev
gui: ev
	./ev gui
test: ev
	sh test.sh
.PHONY: cli gui test

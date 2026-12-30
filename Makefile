CC = gcc
LIBS = -lm -lncurses

exe: dynamicArrayLib.o main.o
	$(CC) main.o dynamicArrayLib.o -o exe $(LIBS)

main.o: main.c dynamicArrayLib.h
	$(CC) -c main.c -o main.o $(LIBS)

dynamicArrayLib.o: dynamicArrayLib.c dynamicArrayLib.h
	$(CC) -c dynamicArrayLib.c -o dynamicArrayLib.o $(LIBS)

clean:
	rm *.o exe dynamicArrayLib main

.PHONY: clean

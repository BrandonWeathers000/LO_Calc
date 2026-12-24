CC=gcc

exe: dynamicArrayLib.o main.o
	$(CC) main.o dynamicArrayLib.o -o exe -lm

main.o: main.c dynamicArrayLib.h
	$(CC) -c main.c -o main.o

dynamicArrayLib.o: dynamicArrayLib.c dynamicArrayLib.h
	$(CC) -c dynamicArrayLib.c -o dynamicArrayLib.o

clean:
	rm *.o exe dynamicArrayLib main

.PHONY: clean

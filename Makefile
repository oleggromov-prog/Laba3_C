.PHONY: all clean install uninstall

all: laba3

main.o: main.c
	gcc -c -o main.o main.c

stack.o: stack.c
	gcc -c -o stack.o stack.c

sorts.o: sorts.c
	gcc -c -o sorts.o sorts.c

file.o: file.c
	gcc -c -o file.o file.c

laba3: main.o stack.o sorts.o file.o
	gcc -o laba3.exe main.o stack.o sorts.o file.o

clean:
	rm -f laba3.exe *.o

install:
	install ./laba3.exe /usr/local/bin

uninstall:
	rm -f /usr/local/bin/laba3.exe
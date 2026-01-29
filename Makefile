all: ssi

ssi: ssi.c
	gcc ssi.c -Wall -Wextra -g -std=c99 -o ssi

clean:
	rm -f *.o
	rm -f ssi
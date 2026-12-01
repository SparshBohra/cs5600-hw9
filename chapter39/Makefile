CC = gcc
CFLAGS = -Wall

all: mystat myls mytail myfind

mystat: mystat.c
	$(CC) $(CFLAGS) -o mystat mystat.c

myls: myls.c
	$(CC) $(CFLAGS) -o myls myls.c

mytail: mytail.c
	$(CC) $(CFLAGS) -o mytail mytail.c

myfind: myfind.c
	$(CC) $(CFLAGS) -o myfind myfind.c

clean:
	rm -f mystat myls mytail myfind

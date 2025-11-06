CC=gcc
CFLAGS=-Wall -Wextra -O2 -fPIC
all: libdiary.so diary
libdiary.so: libdiary.c diary.h
	$(CC) $(CFLAGS) -shared -o libdiary.so libdiary.c
diary: diary.c diary.h libdiary.so
	$(CC) -Wall -Wextra -O2 -o diary diary.c -L. -ldiary -Wl,-rpath,'$$ORIGIN'
clean:
	rm -f libdiary.so diary

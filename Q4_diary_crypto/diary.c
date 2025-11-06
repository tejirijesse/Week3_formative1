#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "diary.h"

#define MAX_ENTRIES 128
#define MAX_LEN 1024
#define KEY 4

typedef struct {
    size_t len;
    char data[MAX_LEN];
} EncryptedEntry;

static EncryptedEntry store[MAX_ENTRIES];
static int count = 0;

static int verify_pin(void) {
    char pin[32];
    printf("PIN: ");
    if (!fgets(pin, sizeof(pin), stdin)) return 0;
    return strcmp(pin, "1234\n") == 0;
}

static void add_entry(void) {
    if (count >= MAX_ENTRIES) { puts("full"); return; }
    puts("Write entry then blank line");
    char buf[MAX_LEN] = {0};
    size_t pos = 0;
    while (pos < MAX_LEN-1) {
        char line[256];
        if (!fgets(line, sizeof(line), stdin)) break;
        if (strcmp(line, "\n") == 0) break;
        size_t l = strlen(line);
        if (pos + l >= MAX_LEN) l = MAX_LEN - 1 - pos;
        memcpy(buf+pos, line, l);
        pos += l;
    }
    store[count].len = pos;
    encrypt_entry(buf, store[count].data, pos, KEY);
    puts("stored");
    count++;
}

static void view_entries(void) {
    if (!verify_pin()) { puts("bad pin"); return; }
    if (count == 0) { puts("(none)"); return; }
    for (int i=0;i<count;i++) {
        char plain[MAX_LEN]; memset(plain,0,sizeof(plain));
        decrypt_entry(store[i].data, plain, store[i].len, KEY);
        printf("\nentry %d\n%.*s\n", i+1, (int)store[i].len, plain);
    }
}

int main(void) {
    for (;;) {
        puts("\nDiary");
        puts("1) Add");
        puts("2) View");
        puts("3) Exit");
        printf("Choice: ");
        char line[32];
        if (!fgets(line, sizeof(line), stdin)) break;
        int c = atoi(line);
        if (c==1) add_entry();
        else if (c==2) view_entries();
        else if (c==3) break;
        else puts("bad");
    }
    return 0;
}

#include "diary.h"

static void xork(const char *in, char *out, size_t n, unsigned char key) {
    for (size_t i=0;i<n;i++) out[i] = (char)(((unsigned char)in[i]) ^ key);
}

void encrypt_entry(const char *in, char *out, size_t n, unsigned char key) { xork(in,out,n,key); }
void decrypt_entry(const char *in, char *out, size_t n, unsigned char key) { xork(in,out,n,key); }

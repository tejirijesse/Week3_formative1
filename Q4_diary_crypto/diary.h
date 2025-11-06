#ifndef DIARY_H
#define DIARY_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void encrypt_entry(const char *in, char *out, size_t n, unsigned char key);
void decrypt_entry(const char *in, char *out, size_t n, unsigned char key);
#ifdef __cplusplus
}
#endif
#endif

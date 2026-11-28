/* String utility functions for kernel use */

#include <stdint.h>
#include <stddef.h>

/* strlen - Return length of string */
size_t strlen(const char *str)
{
    size_t len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

/* strcpy - Copy string from src to dest */
char *strcpy(char *dest, const char *src)
{
    size_t i = 0;
    while ((dest[i] = src[i]) != '\0') {
        i++;
    }
    return dest;
}

/* strcmp - Compare two strings (return <0 if s1<s2, 0 if equal, >0 if s1>s2) */
int strcmp(const char *s1, const char *s2)
{
    size_t i = 0;
    while (s1[i] && s2[i]) {
        if (s1[i] != s2[i]) {
            return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
        }
        i++;
    }
    return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
}

/* strncmp - Compare up to n characters */
int strncmp(const char *s1, const char *s2, size_t n)
{
    size_t i = 0;
    while (i < n && (s1[i] || s2[i])) {
        if (s1[i] != s2[i]) {
            return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
        }
        i++;
    }
    return 0;
}

/* memset - Set byte c at first n bytes of dest */
void *memset(void *dest, int c, size_t n)
{
    uint8_t *dst = (uint8_t *)dest;
    for (size_t i = 0; i < n; i++) {
        dst[i] = (uint8_t)c;
    }
    return dest;
}

/* memcpy - Copy n bytes from src to dest */
void *memcpy(void *dest, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dest;
}

/* int2hex - Convert integer to hexadecimal string (internal) */
static char *int2hex(char *buf, uint64_t val, uint8_t len)
{
    static const char hex_chars[] = "0123456789abcdef";
    buf += len;
    *buf = '\0';

    for (; len > 0; len--) {
        *--buf = hex_chars[val & 0xF];
        val >>= 4;
    }
    return buf;
}

/* uint64_to_hex - Convert uint64_t to hex string */
char *uint64_to_hex(uint64_t val, char *buf)
{
    return int2hex(buf, val, 16);
}

/* uint32_to_hex - Convert uint32_t to hex string */
char *uint32_to_hex(uint32_t val, char *buf)
{
    return int2hex(buf, (uint64_t)val, 8);
}
// MSL C's wide-character memory functions (D/P MSL_Common_wmem): wmemcpy copies n wide characters with memcpy,
// wmemchr finds the first wide character c in the n at s (NULL when there is none).
#include <stddef.h>
#include <string.h>

wchar_t *wmemcpy(wchar_t *dst, const wchar_t *src, size_t n) {
    return memcpy(dst, src, n * sizeof(wchar_t));
}

wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n) {
    while (n != 0) {
        if (*s == c) {
            return (wchar_t *)s;
        }
        s++;
        n--;
    }
    return NULL;
}

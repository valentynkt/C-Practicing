#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    size_t length;
    char buffer[64];
} TextBuffer;

void concat_strings(char *str1, const char *str2)
{
    while (*str1 != '\0') {
        str1++;
    }
    while (*str2 != '\0') {
        *str1 = *str2;
        str1++;
        str2++;
    }
    *str1 = '\0';
}

int smart_append(TextBuffer *dest, const char *src)
{
    if (!dest || !src) {
        return 1;
    }
    const int max_buffer = 64;
    size_t src_len = strlen(src);
    size_t remaining_len = max_buffer - (dest->length) - 1;
    if (src_len <= remaining_len) {
        strcat(dest->buffer, src);
        dest->length += src_len;
        return 0;
    } else {
        strncat(dest->buffer, src, remaining_len);
        dest->length = max_buffer - 1;
        return 1;
    }
}

int main(void)
{

    return 0;
}

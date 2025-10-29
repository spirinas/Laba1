#define _CRT_SECURE_NO_WARNINGS
#include "method_array.h"

void process_string(char str[]) {
    int i = 0;
    int len = (int)strlen(str);

    int add_count = 0;
    for (i = 0; i < len; i++) {
        if (str[i] == '!' && i + 1 < len && isalpha((unsigned char)str[i + 1])) {
            add_count += 2;
        }
    }

    int new_len = len + add_count;
    int write_pos = new_len;
    str[write_pos] = '\0';
    write_pos--;

    for (i = len - 1; i >= 0; i--) {
        if (str[i] == '!' && i + 1 < len && isalpha((unsigned char)str[i + 1])) {
            str[write_pos--] = '?';
            str[write_pos--] = '?';
            str[write_pos--] = '!';
        }
        else if (str[i] == '!') {
            str[write_pos--] = ' ';
        }
        else {
            str[write_pos--] = str[i];
        }
    }
}
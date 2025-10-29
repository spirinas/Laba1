#define _CRT_SECURE_NO_WARNINGS
#include "method_file.h"
#include <direct.h>

void process_file_string() {
    _mkdir("Laba1");

    FILE* in = fopen("Laba1/input.txt", "r");
    if (!in) return;

    FILE* out = fopen("Laba1/output.txt", "w");
    if (!out) {
        fclose(in);
        return;
    }

    char buffer[1000] = "";
    if (fgets(buffer, sizeof(buffer), in)) {
        process_string(buffer);
        fputs(buffer, out);
    }

    fclose(in);
    fclose(out);
}
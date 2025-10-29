#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void process_string(char str[]) {
    int i = 0;
    int len = (int)strlen(str);

    while (i < len) {
        if (str[i] == '!') {
            if (i + 1 < len && isalpha(str[i + 1])) {
                for (int j = len; j > i; j--) {
                    str[j + 2] = str[j];
                }
                str[i + 1] = '?';
                str[i + 2] = '?';
                len += 2;
                i += 3;
            }
            else {
                str[i] = ' ';
                i++;
            }
        }
        else {
            i++;
        }
    }
}

void process_cstring(char str[]) {
    char* p = str;
    int len = (int)strlen(str);

    while (*p != '\0') {
        if (*p == '!') {
            if (*(p + 1) != '\0' && isalpha(*(p + 1))) {
                char* end = str + len;
                while (end >= p) {
                    *(end + 2) = *end;
                    end--;
                }
                *(p + 1) = '?';
                *(p + 2) = '?';
                len += 2;
                p += 3;
            }
            else {
                *p = ' ';
                p++;
            }
        }
        else {
            p++;
        }
    }
}

void process_file_string() {
    FILE* in = fopen("Laba1/input.txt", "r");
    FILE* out = fopen("Laba1/output.txt", "w");
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    char buffer[1000] = "";
    fgets(buffer, sizeof(buffer), in);
    process_string(buffer);

    fputs(buffer, out);

    fclose(in);
    fclose(out);
}

int main() {
    int choice;
    char str[1000];

    printf("=== ЛАБОРАТОРНАЯ РАБОТА №1 ===\n");
    printf("Выберите метод обработки:\n");
    printf("1 - Обработка как массива символов\n");
    printf("2 - Обработка как C-строки\n");
    printf("3 - Файловая обработка\n");
    printf("Ваш выбор: ");

    scanf("%d", &choice);
    getchar();

    switch (choice) {
    case 1: {
        printf("\n--- Метод 1: Массив символов ---\n");
        printf("Введите строку: ");
        fgets(str, sizeof(str), stdin);
        str[strcspn(str, "\n")] = 0;

        printf("До обработки: \"%s\"\n", str);
        process_string(str);
        printf("После обработки: \"%s\"\n", str);
        break;
    }
    case 2: {
        printf("\n--- Метод 2: C-строка ---\n");
        printf("Введите строку: ");
        fgets(str, sizeof(str), stdin);
        str[strcspn(str, "\n")] = 0;

        printf("До обработки: \"%s\"\n", str);
        process_cstring(str);
        printf("После обработки: \"%s\"\n", str);
        break;
    }
    case 3: {
        printf("\n--- Метод 3: Файловая обработка ---\n");
        printf("Введите строку для файла: ");
        fgets(str, sizeof(str), stdin);
        str[strcspn(str, "\n")] = 0;

        FILE* file = fopen("Laba1/input.txt", "w");
        if (file) {
            fputs(str, file);
            fclose(file);
            printf("Записано в input.txt: \"%s\"\n", str);
        }
        else {
            printf("Ошибка записи в файл!\n");
            break;
        }

        process_file_string();

        file = fopen("Laba1/output.txt", "r");
        if (file) {
            char result[1000];
            fgets(result, sizeof(result), file);
            printf("Результат из output.txt: \"%s\"\n", result);
            fclose(file);
        }
        else {
            printf("Ошибка чтения файла!\n");
        }
        break;
    }
    default:
        printf("Неверный выбор!\n");
    }

    printf("\nНажмите Enter для выхода...");
    getchar();
    return 0;
}
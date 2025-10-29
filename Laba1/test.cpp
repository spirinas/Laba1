#define CATCH_CONFIG_MAIN
#define _CRT_SECURE_NO_WARNINGS

#include "catch.hpp"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#include "method_array.h"
#include "method_c.h"
#include "method_file.h"

using namespace std;

string read_file() {
    char res[256] = "";
    FILE* in = fopen("Laba1/output.txt", "r");
    if (in && fgets(res, 256, in) != NULL) {
        fclose(in);
    }
    return string(res);
}

void write_file(const char str[]) {
    _mkdir("Laba1");
    FILE* out = fopen("Laba1/input.txt", "w");
    if (!out) return;
    fputs(str, out);
    fclose(out);
}

// “≈—“€ ‰Îˇ method_array
TEST_CASE("Array: Empty string", "[array_string]") {
    char str[256] = "";
    process_string(str);
    REQUIRE(strcmp(str, "") == 0);
}

TEST_CASE("Array: No exclamation marks", "[array_string]") {
    char str[256] = "Hello world";
    process_string(str);
    REQUIRE(strcmp(str, "Hello world") == 0);
}

TEST_CASE("Array: Exclamation before letter", "[array_string]") {
    char str[256] = "Hello!World";
    process_string(str);
    REQUIRE(strcmp(str, "Hello!??World") == 0);
}

TEST_CASE("Array: Exclamation before digit", "[array_string]") {
    char str[256] = "Hello!123";
    process_string(str);
    REQUIRE(strcmp(str, "Hello 123") == 0);
}

TEST_CASE("Array: Exclamation at end", "[array_string]") {
    char str[256] = "Hello!";
    process_string(str);
    REQUIRE(strcmp(str, "Hello ") == 0);
}

TEST_CASE("Array: Multiple exclamations", "[array_string]") {
    char str[256] = "Hi!Hello!Test";
    process_string(str);
    REQUIRE(strcmp(str, "Hi!??Hello!??Test") == 0);
}

TEST_CASE("Array: Simple mixed exclamations", "[array_string]") {
    char str[256] = "A!BC!1D";
    process_string(str);
    REQUIRE(strcmp(str, "A!??BC 1D") == 0);
}

// “≈—“€ ‰Îˇ method_c
TEST_CASE("C String: Empty string", "[c_string]") {
    char str[256] = "";
    process_cstring(str);
    REQUIRE(strcmp(str, "") == 0);
}

TEST_CASE("C String: No exclamation marks", "[c_string]") {
    char str[256] = "Hello world";
    process_cstring(str);
    REQUIRE(strcmp(str, "Hello world") == 0);
}

TEST_CASE("C String: Exclamation before letter", "[c_string]") {
    char str[256] = "Hello!World";
    process_cstring(str);
    REQUIRE(strcmp(str, "Hello!??World") == 0);
}

TEST_CASE("C String: Exclamation before digit", "[c_string]") {
    char str[256] = "Hello!123";
    process_cstring(str);
    REQUIRE(strcmp(str, "Hello 123") == 0);
}

TEST_CASE("C String: Multiple exclamations", "[c_string]") {
    char str[256] = "Hi!Hello!Test";
    process_cstring(str);
    REQUIRE(strcmp(str, "Hi!??Hello!??Test") == 0);
}

// “≈—“€ ‰Îˇ method_file
TEST_CASE("File: Empty file", "[file_string]") {
    write_file("");
    process_file_string();
    string result = read_file();
    REQUIRE(result == "");
}

TEST_CASE("File: No exclamation marks", "[file_string]") {
    write_file("Hello world");
    process_file_string();
    string result = read_file();
    REQUIRE(result == "Hello world");
}

TEST_CASE("File: Exclamation before letter", "[file_string]") {
    write_file("Hello!World");
    process_file_string();
    string result = read_file();
    REQUIRE(result == "Hello!??World");
}

TEST_CASE("File: Exclamation before digit", "[file_string]") {
    write_file("Hello!123");
    process_file_string();
    string result = read_file();
    REQUIRE(result == "Hello 123");
}
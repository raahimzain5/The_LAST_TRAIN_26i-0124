#include "util.h"
#include <iostream>
#include <cstring>
using namespace std;

int clampInt(int value, int min, int max) {
    if (value > max) return max;
    else if (value < min) return min;
    return value;
}

void trimWhitespace(char* str) {
        if (str == nullptr) return;
        int len = strlen(str);
        int start = 0;
        int end = len - 1;
        int index = 0;
        while (start < len && (str[start] == ' '||str[start] == '\n'||str[start] == '\t'||str[start] == '\r')) {
            start++;
        }
        while (end >= start && (str[start] == ' '||str[start] == '\n'||str[start] == '\t'||str[start] == '\r')) {
            end--;
        }
        for (int i = start; i <= end; i++) {
            str[index] = str[i];
            index++;
        }
        str[index] = '\0';
}

bool stringEquals(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) return false;
    if (strcmp(a, b) == 0) 
        return true;
    else return false;
}

void printHeader(const char* title) {
    cout << title << endl;
}

void clearScreen() {
    cout << "-----------------------------------------------" << endl;
}
// Primitive helper utilities, clamping, and screen control

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct {
    int h;
    int m;
    int node;
    int files;
    int errors;
} Event;



int main(void) {
    setlocale(LC_CTYPE, "RUS");
    return 0;
}
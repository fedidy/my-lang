#include <stdio.h>

#include "parser.h"

int main(/*int argc, const char *argv[]*/) {
    int res = GetG("4+5+3*(12+9*(12+3))$");
    printf("%d\n", res);
    return 0;
}

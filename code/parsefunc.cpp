#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "parser.h"


unsigned p = 0;


int GetG(const char *str) {
    p = 0;
    int val = GetE(str);
    if (str[p] != '$') {abort();} //replace
    p++;
    return val;
}


int GetE(const char *s) {
    int val = GetT(s);
    while(s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        int val2 = GetT(s);
        if (op == '+') {
            val += val2;
        } else {
            val -= val2;
        }
    }
    return val;
}


int GetT(const char *s) {
    int val = GetP(s);
    while(s[p] == '*' || s[p] == '/') {
        int op = s[p];
        p++;
        int val2 = GetP(s);
        if (op == '*') {
            val *= val2;
        } else {
            val /= val2;
        }
    }
    return val;
}


int GetP(const char *s) {
    if (s[p] == '(') {
        p++;
        int val = GetE(s);
        assert(s[p] == ')'); //replace
        p++;
        return val;
    } else {
        return GetN(s);
    }
}


int GetN(const char *s) {
    int val = 0;
    while ('0' <= s[p] &&
                  s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }
    return val;
}

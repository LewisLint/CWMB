#include <stdio.h>

typedef struct {
    unsigned int offset;
} Log;

int parse(FILE *f, Log *head, int max){
    char line[256];
    int n=0;
    while (n<max&&fgets(line, sizeof(line), f)){
        if (sscanf(line, "!%u!", &head[n].offset) == 1) n++;
    }
    return n;
}

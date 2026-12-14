#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>


bool checkdata(FILE *fp) {
    if (!fp) {
        return false;
    }
    long cur = ftell(fp);
    if (cur == -1L) {
        return false;
    }
    if (fseek(fp, 0L, SEEK_END)!=0){
        return false;
    }
    long end = ftell(fp);
    fseek(fp, cur, SEEK_SET);
    return end > 0L;
}


void logg(FILE *fp, bool t, const char *fmt, ...) {
    if (!t||!fp) {
        return;
    }

    va_list args;
    va_start(args,  fmt);
    vfprintf(fp, fmt, args);
    va_end(args);
    fprintf(fp, "\n");
    fflush(fp);
}

#include <stdio.h>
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


void logg(const char *msg, FILE *fp, bool t) {
    if (!t) {
        return;
    }


    fprintf(fp, "%s\n", msg);
    fflush(fp);
    
}

#include <stdio.h>
#include <stdlib.h> // for free()
#include <unistd.h>
#include "fcheck.c" // because tcc is a retard and `-run` wont work if i dont do this
#include <stdbool.h>
#include <errno.h>  // im fucking stupid, 
                    // i forgot to import
                    // this for `errno`


int fcheck(char *argv);
    // calling function from fcheck.c

int main() {
    char *path = NULL;
    printf("What path is your .wmb located? ");

    scanf("%ms", &path); 
    printf("[i] `path` = %s\n", path);
        // dont forget free(path);
        // im gonna prolly forget anyways

     if (access(path, F_OK) == -1){
        // access() sets a variable named 'errno' for some reason
        // cool

        if (errno == ENOENT) {
            printf("File %s does not exist\n", path);
        }
        else {
            perror("Error opening file (but file exists)\n");
        }
        return 1;   // idk what the usual "no such file" error code is
                    // so it can just be a minor error.
    }
   

    FILE *file = fopen(path, "rb");
    if (file == NULL){
        printf("Failed to open file\n");    // dunno why the  fuck i made 3 different 
                                            // errors for it, but who gives a shit
        free(path);
        return 1;   // same exit code 
                    // as the other file exit codes
    }

    if (fcheck(path) ==1) {
        printf("The file provided was not a (valid) .wmb\nContinue? [y/N]");
        char ch;

        if (scanf(" %c", &ch)!=1 || (ch != 'y' && ch != 'Y')) {
                // now, this is probably 100%, but on the off
                // chance that just the magic number is fucked
                // up, you can still continue (or get your 
                // lazy ass up and fix it)

            printf("Exiting...\n");
            fclose(file);   // every branch must
                            // free file and path
            free(path);
            return 1;
        }
    }


    char rbuf[1024];    // prolly overkill, but idgaf
                        // if it breaks that sounds 
                        // like an issue, not an issme

    fread(rbuf, 1, sizeof(rbuf), file);
    
    printf("\n");
//    printf("%02x (%c)\n", rbuf[38], rbuf[38]);


        // printing some bullshit for
        // debugging purposes
        // idk wtf im  doing lol



//    uint32_t shit[24];
//    size_t n = fread(shit, sizeof(uint32_t), 24, file);
//            // why the fuck are we doing the
//            // size of uint32, what the hell is
//            // that, a 32 bit integer?
//            // why do we need 2^32-1 bytes?
//                // oh nvm we're grabbing '24,' from the 
//                // third argument
//                // fucking dumbasss
//
//    for (size_t     // nice lil trick i learned with declaring `i` in loops
//            i = 0; i < n; i++) {
//        printf("0x%02zx: 0x%08x (%u)\n", i*4, shit[i], shit[i]);
//    }



    uint32_t date;

    fseek(file, 4, SEEK_SET);

    fread(&date, 1, 4, file);

    printf("Build Date: ");
    printf("%02x \n", date);

    fclose(file);
    free(path);
}

#include <stdio.h>
#include <stdlib.h> // for free()
#include <unistd.h>
#include "fcheck.c" // because tcc is a retard and `-run` wont work if i dont do this
#include <stdbool.h>
#include <errno.h>  // im fucking stupid, 
                    // i forgot to import
                    // this for `errno`
#include <stdint.h>     // i guess for different data types
#include <strings.h> // strings n shit

    // i added  this comment 
    // to make this
    // section look
    // a little more
    // bloated as
    // f
    // u
    // c
    // k
int fcheck(char *argv);
    // calling function from fcheck.c

void readb(FILE *fp, int a, int b, char *out) {
    fseek(fp, a, SEEK_SET);
    out[fread(out, 1, b-a, fp)]='\0';
    
        // usage:
        //   ```
        //   char buf[256]; // or any integer
        //   readb(file, 4, 16, out);
        //   printf("Data: %s", out);
        //   ```
        // 
        // this will read bytes 4-16 and put them in buf
        // of course whatever retard uses 256 here will
        // hopefully get a stack overflow, but idk
        // be safe
}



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



//    uint32_t date;
//
//    fseek(file, 4, SEEK_SET);
//
//    fread(&date, 1, 4, file);
//
//    printf("Build Date: ");
//    printf("%02x \n", date);
//
//    fclose(file);
//    free(path);
        // replaced with `readb`



    char out[256];

    readb(file, 4, 8, out);

    printf("Date built: ");
    for (int i; i<4;i++){
        printf("%02x", out[i]);
        out[i]='\0';
    }

    readb(file, 12, 16, out);
    printf("\nFlags n shit: ");
    for (int i=0;i<4;i++){
        printf("%02x", (unsigned char)out[i]);
    }
    printf("\n");

    printf("\nBox:");
    float bbox[24]={0};

    readb(file, 16, 40, out);
#include <string.h> // i was too lazy to click `gg`

    memcpy(bbox, out, sizeof(bbox));    // put the bullshit 
                                        // into bbox
                                        // because C(unt)

    for (int j=0;j<2;j++){
        if (j%2!=0){
            printf("\n\tMax: ");
        } else {
            printf("\n\tMin: ");
        }
        int s = j*3;
        
        for (int i=s;i<s+3;i++){
            printf("%.3f", bbox[i]);
            if (i<s+2){
                printf(", ");
            }
        }
    }

        //... damn i coulda just manually did it
        // why the fuck did i make a loop?
        // this will serve as a memior of my stuborness

    printf("\n");

                    // this next section will have bones and shit
    uint32_t bo=0;
    uint32_t bc=0;
        // we need to use uint32 because
        // google ai said this is a uint32
        // byte
        // (i dont vibe code, i just didnt know how a wmb is structured)


    readb(file, 40, 44, out);
    memcpy(&bo, out, sizeof(bo));
    readb(file, 40, 48, out);
    memcpy(&bc, out, sizeof(bc));   // c is weird and 
                                    // randomly decides
                                    // that you need
                                    // an `&` for variables
                                    //
                                    // i just straight up fucking guess
                                    // lmfao
    
    printf("Bone offset: %u (0x%x)\nBone count: %u\n", bo,bo,bc);

    uint32_t bi1 = 0;
    uint32_t bi2 = 0;


    fclose(file);
    free(path);
}

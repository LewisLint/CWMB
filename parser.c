#include <stdio.h>
#include <stdlib.h> // for free()
#include <unistd.h>
#include "fcheck.c" // because tcc is a retard and `-run` wont work if i dont do this
#include <stdbool.h>
#include <string.h> // i was too lazy to click `gg`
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

void groups(FILE *fp, int a, int b, char *buf, uint32_t *out1, uint32_t *out2){
    *out1 = 0;
    *out2 = 0;
    int c = (b - a) / 2;

    readb(fp, a, b-c, buf);
    memcpy(out1, buf, sizeof(*out1));
    readb(fp, a+c, b, buf);
    memcpy(out2, buf, sizeof(*out2));
    
}


int main(int argc, char **argv) {
    if (argc < 2){
        printf("Not enough args to call cwmb\n");
        return 1;
    }
    
    char *path = argv[1];
//    printf("What path is your .wmb located? ");
    // artifact from before using args


//    scanf("%ms", &path); 
        // dont forget ;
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




    char out[256];


    readb(file, 12, 16, out);
    printf("\nFlags: ");
    for (int i=0;i<4;i++){
        printf("%02x", (unsigned char)out[i]);
    }
    printf("\n");

    printf("\nBox:");
    float bbox[24]={0};

    readb(file, 16, 40, out);

    memcpy(bbox, out, sizeof(bbox));    // put the bullshit 
                                        // into bbox
                                        // because C(unt)

    for (int j=0;j<2;j++){
        if (j%2!=0){
            printf("\n   Max: ");
        } else {
            printf("\n   Min: ");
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

    printf("\n\n");

                    // this next section will have bones and shit
    printf("Bones:\n");
    uint32_t bo=0;
    uint32_t bc=0;
        // we need to use uint32 because
        // google ai said this is a uint32
        // byte
        // (i dont vibe code, i just didnt know how a wmb is structured)


    readb(file, 40, 44, out);
    memcpy(&bo, out, sizeof(bo));
    readb(file, 44, 48, out);
    memcpy(&bc, out, sizeof(bc));   // c is weird and 
                                    // randomly decides
                                    // that you need
                                    // an `&` for variables
                                    //
                                    // i just straight up fucking guess
                                    // lmfao
    
    printf("   Bone offset:\t\t%u (0x%x)\n"
           "   Bone count:\t\t%u\n", bo,bo,bc);

    uint32_t bi1 = 0;
    uint32_t bi2 = 0;
        // bone index translate
        // ill figure out what the hell this means sometime
        
    // ... okay so bi1 is `bone translate offset,`  
    // all it does is tell the .wmb how far to jump
    // ahead to reach the bone translation data
    //
    // bi2 is `bone translate size,` and all it does
    // is tell the parser how many bytes the translation
    // date is in bytes, or the amount of entries -- cant confirm yet
    // it basically just prevents the parser from bleeding into the next
    // section

    readb(file, 48, 52, out);
    memcpy(&bi1, out, sizeof(bi1));
    readb(file, 52, 56, out);
    memcpy(&bi2, out, sizeof(bi2));
    printf("   Bone translate off:\t%u\n", bi1);
    printf("   Bone translate size:\t%u\n", bi2);

    // im begginning to figure out that half of  
    // this bullshit is just "4 bytes tell you the offset, the other 4 tells you the size"
    printf("\nVertex groups:\n");
    uint32_t off = 0;   // im standardizing 'offset' and 'size' due to reasons defined above
    uint32_t size= 0;
    
    readb(file, 56, 60, out);
    memcpy(&off, out, sizeof(off));
    readb(file, 60, 64, out);
    memcpy(&size, out, sizeof(off));
    printf("   Vertex group offset:\t%u\n", off);
    printf("   Vertex group count:\t%u\n", size);
    
    printf("Batches:\n");
    // deadass might just make a function for this

    readb(file, 64, 68, out);
    memcpy(&off, out, sizeof(off));
    readb(file, 68, 72, out);
    memcpy(&size, out, sizeof(size));

    printf("   Batches offset:\t%u\n"
           "   Batches count:\t%u \n", off, size);
    
        // ... fuck it
        // im making a function


    groups(file, 72, 80, out, &off, &size);
    printf("LODs:\n");
    printf("   LODs offset:\t%u\n"
           "   LODs count:\t%u\n",
           off, size);
    
    printf("Mesh Materials:\n");
    groups(file, 80, 88, out, &off, &size);
    printf("   Mesh material off:\t%u\n", off);
        // where the  mesh data starts
    printf("   Mesh material count:\t%u\n", size);

    fclose(file);
}

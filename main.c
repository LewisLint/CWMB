#define _POSIX_C_SOURCE 200809L // for fstat/fileno
#include <stdio.h>
//#include "parser.c"
#include <stdlib.h>     // for free()
#include <unistd.h>
#include "fcheck.c"     // because tcc is a retard and `-run` wont work if i dont do this
#include "logger.c"     // Y'all can suck a dick,  i dont care  if including a `.c` file is unstandard
                        // arrest my ass i dare you
#include <stdbool.h>
#include <string.h> 
#include <errno.h>      // im fucking stupid, 
                        // i forgot to import
                        // this for `errno`
#include <stdint.h>     // i guess for different data types
#include <strings.h>    // strings n shit.
#include <sys/stat.h>
#include "parser.c"


int fcheck(char *argv);
void logg(FILE *fp, bool t, const char *fmt, ...);
bool checkdata(FILE *fp);

    // calling functions from external C files


int parse(FILE *f, Log *head, int max);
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
    char tmp[] = "/tmp/CWMB-XXXXXX";
    char *dir = mkdtemp(tmp);
    if (!dir) {
        return 1;
    }
    char ppath[256];
    snprintf(ppath, sizeof(ppath), "%s/log", dir);
    FILE *log = fopen(ppath, "w+");
    bool deb = true;
    if (argc < 2){
        printf("Not enough args to call cwmb\n");
        return 1;
    }
    if (argc > 3) {
        for (int i=0;i<argc;i++){
            if (strcmp(argv[i], "-l")==0){
                if (i+1>=argc){
                    printf("Not enough arguments to call `-l`\nYou must specify a log filepath\n");
                    return 1;
                }
                log = fopen(argv[i+1], "r+");
                if (log == NULL) {
                    if (errno == ENOENT) {
                        log = fopen(argv[i+1], "w+");
                        if (log == NULL) {
                            perror("fopen");
                            return 1;
                        }
                        deb = true;
                    } else {
                        perror("fopen");
                        return 1;
                    }
                } else {
                    // File exists and was opened successfully.
                    struct stat st;
                    fstat(fileno(log), &st);

                    fstat(fileno(log), &st);
                    printf("File `%s` already exists\nOverwrite %lld bytes from `%s?` [y/n] ", argv[i+1], (long long)st.st_size, argv[i+1]);  
                            // aparently st.st_size is very long lol

                    char chk;
                    if (scanf(" %c", &chk)!=1 || (chk != 'y' && chk != 'Y')) {
                        printf("Exiting...\n");
                        return 1;
                    } else {
                        printf("Type `%s` to delete file (safety precaution): ", argv[i+1]);
                        char *something;
                        scanf("%ms", &something);
                        if (strcmp(something, argv[i+1])!=0){
                            printf("Filename doesn't match.\nExiting...");
                            return 1;
                        }
                        free(something);
                    }
                    deb = true;
                    snprintf(ppath, sizeof(ppath), argv[i+1]);
                    log = fopen(argv[i+1], "w");
                }
            }
        }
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



    uint32_t off = 0;   // im standardizing 'offset' and 'size' due to reasons defined above
    uint32_t size= 0;
    uint32_t filler=0;  // variable  for shit we're just
                        // going to throw the fuck away

    char out[256];

    groups(file, 4, 12, out, &off, &filler);
    // i got lazy,  deal with the  shitty code  you slut
    printf("Build Date: ");
    printf("%x \n", off);
    logg(log, deb, "builddate: %x | %u", off, off);


    // bytes 8-12 are unknown
    // fuck them



    readb(file, 12, 16, out);
    printf("\nFlags: ");
    for (int i=0;i<4;i++){
        printf("%02x", (unsigned char)out[i]);
    }
    logg(log, deb, "flags: %x | %u", out, out);
    printf("\n");

    printf("\nBox:");
    float bbox[6]={0};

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
    logg(log, deb, "boxmin: %x|%u,%x|%u,%x|%u", bbox[0],bbox[0],bbox[1],bbox[1],bbox[2],bbox[2]);
    logg(log, deb, "boxmax: %x|%u,%x|%u,%x|%u", bbox[3],bbox[3],bbox[4],bbox[4],bbox[5],bbox[5]);

        //... damn i coulda just manually did it
        // why the fuck did i make a loop?
        // this will serve as a memior of my stuborness

    printf("\n\n");

                    // this next section will have bones and shit
    printf("Bones:\n");
        // we need to use uint32 because
        // google ai said this is a uint32
        // byte
        // (i dont vibe code, i just didnt know how a wmb is structured)


//    readb(file, 40, 44, out);
//    memcpy(&bo, out, sizeof(bo));
//    readb(file, 44, 48, out);
//    memcpy(&bc, out, sizeof(bc));   // c is weird and 
                                    // randomly decides
                                    // that you need
                                    // an `&` for variables
                                    //
                                    // i just straight up fucking guess
                                    // lmfao
    

    // alright, this fucking slut
    // i found a reputable source (thanks to WoefulWolf's repository, NieR2Blender_2_8/wmb.py file on github!!!)

    groups(file, 40, 48, out, &off, &size);
    printf("   Bone offset:\t\t%u (0x%x)\n"
           "   Bone count:\t\t%u\n", off, off, size);
    logg(log, deb, "!%u!boneoffset:%x|%u",off,off, off);
    logg(log, deb, "bonecount:%x|%u", size, size);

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

    groups(file, 48, 56, out, &off, &size);
    printf("   Bone translate off:\t%u (0x%x)\n", off, off);
    printf("   Bone translate size:\t%u\n", size);
    logg(log, deb, "!%u!bonetransoffset:%x|%u\nbonetranssize: %x|%u", off, off, off, size, size);

    // im begginning to figure out that half of  
    // this bullshit is just "4 bytes tell you the offset, the other 4 tells you the size"
    // deadass might just make a function for this
    printf("\nVertex groups:\n");
    
    groups(file, 56, 64, out, &off, &size);
    printf("   Vertex group offset:\t%u (0x%x)\n", off, off);
    printf("   Vertex group count:\t%u\n", size);
    logg(log, deb, "!%u!vertexgroupoffset:%x|%u\nverextgroupcount: %x|%u", off, off, off, size);
    
//    printf("Batches:\n");
    printf("Mesh array:\n");


    // AHA! THIS IS MESH ARAY, NOT BATCHES!
    groups(file, 64, 72, out, &off, &size);
    printf("   Mesh array offset:\t%u (0x%x)\n"
           "   Mesh array count:\t%u\n", off, off, size);
    logg(log, deb, "!%u!mesharrayoffset:%x|%u\nmesharraycount: %x|%u", off, off, off, size, size);
    
        // ... fuck it
        // im making a function


    groups(file, 72, 80, out, &off, &size);
    printf("LODs:\n");
    printf("   LODs offset:\t%u (0x%x)\n"
           "   LODs count:\t%u\n",
           off, off, size);
    logg(log, deb, "!%u!lodsoffset:%x|%u\nlodscount: %x|%u", off, off, off, size, size);
    

    printf("Colision tree nodes:\n");
    groups(file, 80, 88, out, &off, &size);
    printf("    Col tree node offset:\t%u (0x%x)\n", off, off);
        // where the  mesh data starts
    printf("    Col tree node count:\t%u\n", size);
    logg(log, deb, "!%u!coltreenodeoffset:%x|%u\ncoltreenodecount: %x|%u", off, off, off, size, size);

    printf("Bone map:\n");
    groups(file, 88, 96, out, &off, &size);
    printf("    Bone map offset:\t%u (0x%x)\n", off, off); 
    printf("    Bone map count:\t%u\n", size);
    logg(log, deb, "!%u!bonemapoffset:%x|%u\nbonemapcount: %x|%u", off, off, off, size, size);

    printf("Bone sets:\n");
    groups(file, 96, 104, out, &off, &size);
                    // why the FUCK is there random whitespace?
                    // there's just four wasted bytes!
                    // oh shit nvm i grabbed the wrong bytes
                    // what a fucking dumbass lol
    printf("    Bone set offset:\t%u (0x%x)\n"
           "    Bone set count:\t%u\n", off, off, size);
    logg(log, deb, "!%u!bonesetoffset:%x|%u\nbonesetcount: %x|%u", off, off, off, size, size);
    printf("Material info:\n");
    groups(file, 104, 112, out, &off, &size);
    printf("    Material array off:\t%u (0x%x)\n", off, off);
    printf("    Material count\t%u\n", size);
    logg(log, deb, "!%u!materialarrayoffset:%x|%u\nmaterialcount: %x|%u",off, off, off, size, size);

    printf("Mesh group info:\n");
    groups(file, 112, 120, out, &off, &size);
    printf("    Mesh group array off:\t%u (0x%x)\n", off, off);
    printf("    Mesh group count:\t%u\n", size);
    logg(log, deb, "!%u!meshgrouparrayoffset:%x|%u\nmeshgroupcount: %x|%u", off, off, off, size, size);

    printf("Mesh material info:\n");
    groups(file, 120, 128, out, &off, &size);
    printf("    Mesh materials offset:\t%u (0x%x)\n", off, off);
    printf("    Mesh materials count:\t%u\n", size);
    logg(log, deb, "!%u!meshmmaterialsoffset:%x|%u\nmeshmaterialscount: %x|%u", off, off, off, size, size);
    
    printf("World data array (unknown):\n");
    groups(file, 128, 136, out, &off, &size);
    printf("    (U) World data array off\t%u (0x%x)\n", off, off);
    printf("    (U) World data array count\t%u\n", size);
    logg(log, deb, "!%u!unknowworlddataarrayoffset:%x|%u\nunknownworlddataarraycount: %x|%u", off, off, off, size, size);

    printf("[i] Bytes 136-144 are unknown\n");
        // shit i just realized im going to have  to save all this to a file
        // i am NOT putting the data analysis in the same file as the header parser



//    VertexHeader(file);
        

        // we need to parse some stuff
        // use rewind to go to the start of the file

    fflush(log);
    rewind(log);
    Log offsets[100];
    int parsed = parse(log, offsets, 100);
    printf("[i] Debug info (`parse()`):\n\n");
    for (int i= 0;i<parsed;i++) {
        printf("%u\n", offsets[i].offset);
    }
    fclose(file);


}

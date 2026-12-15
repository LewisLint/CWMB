#include <stdio.h>
#include <stdint.h> // for integer types
                    // like uint32_t
#include <stdlib.h>
#include <string.h>
#include <unistd.h>



    // oh god what have i gotten into
    // this is getting out of hand yo


void readd(FILE *fp, int a, int b, char *buf, uint32_t *out){
    fseek(fp, a, SEEK_SET);
    size_t n = fread(buf, 1, b-a, fp);
//    memcpy(out, buf, n);
    // this motherfuckingfucking hoe ass bitchy fucking slutty cumguzzling cunt should burn in fucking hell
    // peice of shit
    // it wasted me THIRTY DAMN MINUTES

    *out =  (uint32_t)(unsigned char)buf[0]
        |   (uint32_t)(unsigned char)buf[1]<<8
        |   (uint32_t)(unsigned char)buf[2]<<16
        |   (uint32_t)(unsigned char)buf[3]<<24;
    // motherfucker
    // watch it break again
    // fuck i was right
    // my pc was ALREADY little endian
    // well at least if in some alternate
    // timeline, you can run this on whatever
    // pc some drug addict made big endian

}
struct vertext_header{
    // you have no fucking 
    // idea how long it 
    // took me to figure
    // out to use `uint32_t`
    // from that damn python 
    // script
    // Python can burn in hell

    uint32_t vertexArrayOffset;
    uint32_t vertexExDataArrayOff;  // wth is this?
    uint32_t unknown08;
    uint32_t unknown0C;
    uint32_t vertexStride;          // what the hell is this
    uint32_t vertexExDataStride;    // time for google

    uint32_t unknown18, unknown1C;  // apparently there's a lotta
                                    // stuff we dont know
    uint32_t vertexCount;
    uint32_t vertexFlags;
    uint32_t faceArrayOffset;
    uint32_t faceCount;
};


void VertexHeader(FILE *file){
    char b[5];
    uint32_t o;
    printf("\n\n-- Vertext Header --\n");
    printf("Vertex array info:\n");

    readd(file, 144, 148, b, &o);
    printf("    Vertex array offset:\t\t%u (0x%x)\n",o, o);

    readd(file, 148, 152, b, &o);
    printf("    Vertex ex(tra?) data array offset:\t%u (0x%x)\n",o,o);

    readd(file, 160, 164, b, &o);
    printf("    Vertex stride:\t\t\t%u (0x%x)\n", o, o);

    readd(file, 164, 168, b, &o);
    printf("    Vertex ex(tra?) data stride:\t%u (0x%x)\n", o, o);

    // wasted 8 bytes ?
    // why junk bytes?
    // what a waste!
    readd(file, 176, 180, b, &o);
    printf("    Vertex Count:\t\t\t%u\n", o);

    //// VERTEXT FLAGS
    ///WHY IS MY DUMBASS STILL GETTIG SO DAMN CONFUSED????????
    ///

    // the cunt should be on fucking ONE EIGHTY FOUR, NOT 176
    readd(file, 180, 184, b, &o);
    // BUT WHERE THE HELL ARE THE OTHER BYTES?????????
    printf("    Vertex flags:\t\t\t%u\n",o);

    printf("Face info:\n");

    readd(file, 184, 188, b, &o);
    printf("    Face array offse:\t\t\t%u (0x%x)\n", o, o);

    readd(file, 188, 192, b, &o);
    printf("    Face count:\t\t\t\t%u\n",o);
    // woeful wolf, suck my fucking dick
    // im sick of this bullshit, why couldn't they use a good language?
    // python just has step, it doesnt let you expicitly say where somhting is!
    // im trying to understand it, and i just have to keep guessing what the fuck it meaens!
    // i hate python!

    // thanks -- hopefully -- to this random slut on the internet,  RandomTBush, for making RTB-3DS-Max-Scripts
    // at least it defines a fucking offset, unlike n2b.
}

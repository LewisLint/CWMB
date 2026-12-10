#include <stdio.h>
#include <stdint.h> // damn c  is so fucking needy
                    // greedy bitch

int fcheck(char *argv) {   // my fuckass thought i only needed one asterisk
                                      // how foolish of me smh


    FILE *file = fopen(argv, "rb");
    
    uint8_t buf[4];    // ive learned that _t is prolly 'type'
    
    fread(buf, 1, sizeof(buf), file);

    for (int i = 0; i<4;i++){
        printf("%02x", buf[i]);
    }
    printf(" (");

    char bbuf[5];    // leave space for '\0' (null byte)
    char string[5] = {'W', 'M', 'B', '3'};
    for (int i=0;i<4;i++){
        bbuf[i] = buf[i];
    }
    printf(")");
    printf("\n");
    printf("[i] M# check:\n");
    for (int i = 0; i < 4; i++){
        if (bbuf[i] != string[i]){
            printf("\x1b[31m\u2717\x1b[0m ");
            return 1;
        }
        printf("\x1b[32m\u2713\x1b[0m ");
    }
    printf("\n");
    
    for (int i=0;i<4;i++){
        printf("%c ", bbuf[i]);
    }
    printf("\n");
    return 0;
    
}

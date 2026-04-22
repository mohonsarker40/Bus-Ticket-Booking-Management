#include <ctype.h>
#include <string.h>
#include "helper.h"

// lowercase +  spaces
void normalize(char *src, char *dest){
    int j = 0;

    for(int i = 0; src[i]; i++){
        if(src[i] != ' '){
            dest[j++] = tolower((unsigned char)src[i]);
        }
    }

    dest[j] = '\0';
}

int formatString(char *a, char *b){

    char na[100], nb[100];

    normalize(a, na);
    normalize(b, nb);

    return strcmp(na, nb) == 0;
}
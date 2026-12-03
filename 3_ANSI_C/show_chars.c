#include <stdio.h>
#include <string.h>
#include <stdint.h>

void print_msg(char *c);

int main(){
    char msg[12];
    strcpy(msg, "Moises Meza");
    //unsigned int i;
    uint8_t i;

    printf("Metodo 1 con indices\n");

    for(i=0; i<strlen(msg); i++){
        printf("\t%c\n", msg[i]);
    }
    printf("Metodo 2 con punteros\n");

    print_msg(msg);
    return 0;
}

void print_msg(char *c){
    while(*c){
        printf("\t%c\n", *c++);
    }
}
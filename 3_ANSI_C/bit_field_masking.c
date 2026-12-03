
/*
Lectura y escritura de campos de bits (bit-field masking): 
Implementa las funciones uint8_t leer_campo(uint8_t reg, uint8_t pos, uint8_t ancho) y 
uint8_t escribir_campo(uint8_t reg, uint8_t pos, uint8_t ancho, uint8_t valor). 
Deben extraer o modificar únicamente ancho bits consecutivos a partir de la posición pos sin alterar 
el resto del registro (útil para configurar prescalers o extraer los 6 bits inferiores de un sensor externo).

*/

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

void print_bin8(uint8_t val) {
    printf("0b");
    for (int i = 7; i >= 0; i--) {
        printf("%u", (val >> i) & 1);
    }
}

int main(void) {
    uint8_t reg=0b00101010, reg_aux;
    uint8_t ancho=0, pos=0, ancho_aux;

    printf("Ingrese un numero: ");
    scanf("%hhu", &reg);
    print_bin8(reg);
    printf("\n");

    printf("Ingrese la posicion inicial: ");
    scanf("%hhu", &pos);

    printf("Ingrese el ancho de lectura: ");
    scanf("%hhu", &ancho);

    char msg[50];
    // Leer campo de bits    
    //ancho=4;
    //pos = 3;
    ancho_aux = pow(2, ancho) - 1;
    
    reg_aux = reg & (ancho_aux<<pos) ;
    reg = reg_aux>>pos; 

    sprintf(msg, "Reg obtenido: %d", reg);
    printf("%s\n", msg);
    print_bin8(reg);
    printf("\n");
    return 0;
}
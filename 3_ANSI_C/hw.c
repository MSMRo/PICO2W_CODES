#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

float weight, height, imc;

float IMC(float weight, float height);

int main(void) {
    /* ANSI C only allows block comments, not // */
    printf("Ingresa tu peso (kg): ");
    scanf("%f", &weight);

    printf("Ingresa tu altura (m): ");
    scanf("%f", &height);

    imc = IMC(weight, height);
    printf("Tu IMC es: %.2f\n", imc);

    return 0;
}

float IMC(float weight, float height){
    float imc;

    imc = weight/(float)pow(height,2);

    return imc;
}
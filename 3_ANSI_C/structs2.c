#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

struct Person{
    char initial;
    float weight;
    float height;
};

typedef struct{
    char name[20];
    uint8_t age;

} Person2;

typedef struct {
    float weight;
    float height;
    float imc;
} Person3;

void calculate_imc(Person3 *p);

int main(){
    struct Person moises;

    moises.initial = 'M';
    moises.weight = 110.2;
    moises.height = 1.71;

    printf("Initial: %c\n", moises.initial);
    printf("Weight: %.2f\n", moises.weight);
    printf("Height: %.2f\n", moises.height);
    printf("Size of struct Person: %zu bytes\n", sizeof(struct Person));
    printf("IMC es: %.2f\n", moises.weight/pow(moises.height, 2));

    ///////////////////////

    Person2 Suly;
    strcpy(Suly.name, "Suly");
    Suly.age = 25;

    printf("Name: %s\n", Suly.name);
    printf("Age: %u\n", Suly.age);
    printf("Size of struct Person2: %zu bytes\n", sizeof(Person2));

    Person2 Stevend = {"Stevend", 30};
    printf("Name: %s\n", Stevend.name);
    printf("Age: %u\n", Stevend.age);
    printf("Size of struct Person2: %zu bytes\n", sizeof(Person2));

    /////////////////////////
    Person3 user = {70.0f, 1.75f, 0.0f};

    /* Pass the address of user */
    calculate_imc(&user);

    printf("IMC: %.2f\n", user.imc);

    return 0;
}

void calculate_imc(Person3 *p) {
    /* p->weight is shorthand for (*p).weight */
    p->imc = p->weight / (p->height * p->height);
}
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    uint8_t age;
    float weight;
    float height;
} Person;

typedef struct{
    uint8_t ismayor;
    float imc;

} Mayor;

Mayor check_mayor(Person *p) {
    Mayor m;
    m.ismayor = 1;
    m.imc = p->weight / (p->height * p->height);

    strcpy(p->name, "Moises");

    printf("is mayor: %u\n", m.ismayor);
    printf("imc: %.2f\n", m.imc);
    return m;
}

Mayor check_mayor2(Person p) {
    Mayor m;
    m.ismayor = 1;
    m.imc = p.weight / (p.height * p.height);

    strcpy(p.name, "Moises");

    printf("is mayor: %u\n", m.ismayor);
    printf("imc: %.2f\n", m.imc);
    return m;
}

int main(void) {
    
    Person p1 = {"Alice", 30, 70, 1.70};
    Mayor m1 = check_mayor(&p1);
    Mayor m2 = check_mayor2(p1);

    printf("name: %s, age: %u\n", p1.name, p1.age);
    printf("imc: %.2f\n", m1.imc);

    m2.imc =100;
    printf("imc: %.2f\n", m2.imc);

    return 0;
}
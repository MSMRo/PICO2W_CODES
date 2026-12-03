#include <stdio.h>
#include "senal.h"

typedef struct {
    float a;
    float b[2];
} coeff_filter;


int main(){
    coeff_filter filter={-0.905, {0.048, 0.048}};

    float x, y, x_prev = 0, y_prev = 0;
    
    int i=0;
    for(i=0; i<1000; i++){
        x = senal[i];
        y = filter.b[0]*x + filter.b[1]*x_prev - filter.a*y_prev;
        printf("%f\n", y);
        x_prev = x;
        y_prev = y;
    }

    return 0;
}
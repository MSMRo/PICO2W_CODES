#include <stdio.h>
#include "senal.h"

#define LEN 1000

typedef struct {
    float a;
    float b[2];
} coeff_filter;


int main(){
    coeff_filter filter={-0.905, {0.048, 0.048}};
    float data[LEN];

    float x, y, x_prev = 0, y_prev = 0;
    
    int i=0;
    for(i=0; i<LEN; i++){
        x = senal[i];
        y = filter.b[0]*x + filter.b[1]*x_prev - filter.a*y_prev;
        data[i] = y;
        //printf("%f\n", y);
        x_prev = x;
        y_prev = y;
    }

    FILE *fp;
    fp = fopen("array.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open array.txt for writing.\n");
        return 1;
    }
    fprintf(fp, "[");
    for (i = 0; i < LEN; i++) {
        if (i > 0) {
            fprintf(fp, ", ");
        }
        fprintf(fp, "%.4f", data[i]);
    }
    fprintf(fp, "]\n");

    fclose(fp);




    return 0;
}
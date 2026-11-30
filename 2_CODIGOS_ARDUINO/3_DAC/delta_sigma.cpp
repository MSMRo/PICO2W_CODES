#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned long max_val;     /* Techo del acumulador (2^N) */
    unsigned long target;      /* Valor objetivo (0 a max_val) */
    unsigned long accumulator; /* Acumulador de error (Sigma) */
} DeltaSigmaDAC;

/* Inicializa la estructura con la resolucion en bits (ej. 8, 10, 12, 16) */
void dac_init(DeltaSigmaDAC *dac, unsigned int resolution_bits) {
    dac->max_val = 1UL << resolution_bits;
    dac->target = 0UL;
    dac->accumulator = 0UL;
}

/* Fija el objetivo directamente como entero crudo */
void dac_set_raw(DeltaSigmaDAC *dac, unsigned long val) {
    if (val > dac->max_val) {
        val = dac->max_val;
    }
    dac->target = val;
}

/* Convierte un voltaje deseado (V) a entero objetivo */
unsigned long dac_set_voltage(DeltaSigmaDAC *dac, double desired_v, double vcc) {
    double scaled;

    if (desired_v < 0.0) {
        desired_v = 0.0;
    }
    if (desired_v > vcc) {
        desired_v = vcc;
    }

    scaled = (desired_v / vcc) * (double)dac->max_val;
    dac->target = (unsigned long)floor(scaled + 0.5);
    return dac->target;
}

/* Ejecuta 1 ciclo del modulador y retorna 1 (HIGH) o 0 (LOW) */
int dac_step(DeltaSigmaDAC *dac) {
    dac->accumulator += dac->target;
    if (dac->accumulator >= dac->max_val) {
        dac->accumulator -= dac->max_val;
        return 1;
    }
    return 0;
}

int main(void) {
    /* En ANSI C todas las variables van al inicio del bloque */
    const double VCC = 3.3;                /* Voltaje del pin (V) */
    const unsigned int BITS_RES = 12;      /* 8, 10, 12 o 16 bits */
    const double FREC_MUESTREO = 100000.0; /* 100 kHz (10 us por ciclo) */
    const int NUM_CICLOS = 5000;           /* 50 ms de senal */

    DeltaSigmaDAC dac;
    double voltaje_deseado = 0.0;
    unsigned long target_entero;
    double voltaje_cuantizado;
    double promedio_bits;
    FILE *archivo;
    int conteo_unos = 0;
    int i;
    int bit;

    dac_init(&dac, BITS_RES);

    printf("=== Generador de Tren de Pulsos DAC Delta-Sigma (ANSI C) ===\n");
    printf("Resolucion : %u bits (MAX_VAL = %lu)\n", BITS_RES, dac.max_val);
    printf("Escalon min: %.4f mV\n\n", (VCC / (double)dac.max_val) * 1000.0);

    printf("Ingresa el voltaje deseado (0.0 a %.2f V): ", VCC);
    if (scanf("%lf", &voltaje_deseado) != 1) {
        fprintf(stderr, "Entrada invalida.\n");
        return 1;
    }

    target_entero = dac_set_voltage(&dac, voltaje_deseado, VCC);
    voltaje_cuantizado = ((double)target_entero / (double)dac.max_val) * VCC;

    archivo = fopen("pulsos.txt", "w");
    if (archivo == NULL) {
        fprintf(stderr, "Error al crear pulsos.txt\n");
        return 1;
    }

    /* Metadatos para el script de Python */
    fprintf(archivo, "# VCC=%.6f\n", VCC);
    fprintf(archivo, "# FS=%.2f\n", FREC_MUESTREO);
    fprintf(archivo, "# TARGET_V=%.6f\n", voltaje_deseado);
    fprintf(archivo, "# MAX_VAL=%lu\n", dac.max_val);
    fprintf(archivo, "# TARGET_INT=%lu\n", target_entero);

    printf("\nPrimeros 32 bits generados: ");
    for (i = 0; i < NUM_CICLOS; ++i) {
        bit = dac_step(&dac);
        fprintf(archivo, "%d\n", bit);
        conteo_unos += bit;

        if (i < 32) {
            printf("%d", bit);
        }
    }
    fclose(archivo);

    promedio_bits = (double)conteo_unos / (double)NUM_CICLOS;
    printf("...\n\n");
    printf("Target entero asignado : %lu / %lu\n", target_entero, dac.max_val);
    printf("Voltaje cuantizado     : %.4f V\n", voltaje_cuantizado);
    printf("Promedio real de pulsos: %.4f V (%.2f%% unos)\n",
           promedio_bits * VCC, promedio_bits * 100.0);
    printf("Archivo 'pulsos.txt' generado con %d ciclos.\n", NUM_CICLOS);

    return 0;
}
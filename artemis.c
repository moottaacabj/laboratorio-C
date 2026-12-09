#include <math.h>
#include <stdio.h>
#include "simulador.h"

// Punto A: rapidez y altitud al desacople de los SRB
ResultadoFase1 calcularPuntoA(double a1, double t1) {
    ResultadoFase1 res;
    res.v1 = a1 * t1;
    res.y1 = 0.5 * a1 * t1 * t1;
    return res;
}

// Punto B: rapidez maxima al apagar los motores
double calcularPuntoB(double v1, double y1, double a2, double h) {
    double delta_y = h - y1;
    double v2 = sqrt(v1 * v1 + 2.0 * a2 * delta_y);
    return v2;
}

// Punto C: altitud maxima alcanzada
double calcularPuntoC(double v2, double h, double g) {
    double delta_h = (v2 * v2) / (2.0 * g);
    double h_max = h + delta_h;
    return h_max;
}

// Punto D: fuerza G aparente
double calcularPuntoD(double a1, double g) {
    double multiplo_g = (a1 + g) / g;
    return multiplo_g;
}

// Cargar los datos oficiales de la consigna
void inicializarDatosPorDefecto(DatosMisionSLS *mision) {
    *mision = (DatosMisionSLS){
        .a1 = 20.0,
        .t1 = 120.0,
        .a2 = 12.5,
        .hApagado = 160000.0,
        .g = 9.80
    };
}

// Mostrar los parametros actuales
void mostrarParametrosActuales(const DatosMisionSLS *mision) {
    printf("a1: %.2f m/s^2\n", mision->a1);
    printf("t1: %.2f s\n", mision->t1);
    printf("a2: %.2f m/s^2\n", mision->a2);
    printf("Altitud de apagado: %.2f m\n", mision->hApagado);
    printf("Gravedad: %.2f m/s^2\n", mision->g);
}
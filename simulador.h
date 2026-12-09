#ifndef SIMULADOR_H
#define SIMULADOR_H

typedef struct {
    double v1, y1;
} ResultadoFase1;

typedef struct {
    double a1, t1, a2, hApagado, v0, y0, g;
    double v1, y1, v2, hMax, multiploG;
} DatosMisionSLS;

ResultadoFase1 calcularPuntoA(double a1, double t1);
double calcularPuntoB(double v1, double y1, double a2, double h);
double calcularPuntoC(double v2, double h, double g);
double calcularPuntoD(double a1, double g);

void inicializarDatosPorDefecto(DatosMisionSLS *mision);
void mostrarParametrosActuales(const DatosMisionSLS *mision);

#endif
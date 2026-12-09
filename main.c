#include <stdio.h>
#include <stdlib.h>
#include "validaciones.h"
#include "simulador.h"

void mostrarMenuPrincipal(void);

int main(void) {
    DatosMisionSLS mision = {0};
    ResultadoFase1 fase1;
    int opcion = 0;
    int datosCargados = 0;

    printf("=================================================================\n");
    printf("   SIMULADOR MISION ARTEMIS - ESCENARIO 1: ASCENSO DEL SLS\n");
    printf("   UTN - Facultad Regional Resistencia | Algoritmos y Est. Datos\n");
    printf("=================================================================\n");

    do {
        mostrarMenuPrincipal();

        if (!leerEnteroRango("\nSeleccione una opcion (1-7): ", 1, 7, &opcion)) {
            printf("\n[AVISO] Fin de entrada detectado. Cerrando el simulador...\n");
            break;
        }

        switch (opcion) {
            case 1:
                inicializarDatosPorDefecto(&mision);
                datosCargados = 1;
                printf("\n[OK] Datos oficiales del escenario cargados correctamente.\n");
                mostrarParametrosActuales(&mision);
                break;

            case 2:
                printf("\n--- CONFIGURACION PERSONALIZADA DE LA MISION ---\n");

                if (!leerRealRango("Ingrese aceleracion Fase 1 a1 (m/s^2) [1.0 - 100.0]: ", 1.0, 100.0, &mision.a1) ||
                    !leerRealRango("Ingrese duracion Fase 1 t1 (segundos) [1.0 - 600.0]: ", 1.0, 600.0, &mision.t1) ||
                    !leerRealRango("Ingrese aceleracion Fase 2 a2 (m/s^2) [1.0 - 100.0]: ", 1.0, 100.0, &mision.a2) ||
                    !leerRealRango("Ingrese altitud de apagado h (metros) [1000.0 - 500000.0]: ", 1000.0, 500000.0, &mision.hApagado)) {

                    printf("\n[AVISO] Carga cancelada por fin de entrada (EOF).\n");
                    opcion = 7;

                } else {
                    mision.v0 = 0.0;
                    mision.y0 = 0.0;
                    mision.g = 9.80;

                    if (mision.hApagado <= 0.5 * mision.a1 * mision.t1 * mision.t1) {
                        datosCargados = 0;
                        printf("\n[ERROR] La altitud de apagado debe superar la altitud de la primera fase.\n");
                    } else {
                        datosCargados = 1;
                        printf("\n[OK] Parametros personalizados guardados.\n");
                    }
                }
                break;

            case 3:
                // Punto A
                if (!datosCargados) {
                    printf("\n[ERROR] Primero debe cargar los datos (Opcion 1 o 2).\n");
                } else {
                    fase1 = calcularPuntoA(mision.a1, mision.t1);
                    mision.v1 = fase1.v1;
                    mision.y1 = fase1.y1;

                    printf("\n--- RESULTADO PUNTO A (Desacople SRB) ---\n");
                    printf("Rapidez alcanzada (v1): %.2f m/s\n", mision.v1);
                    printf("Altitud alcanzada (y1): %.2f m\n", mision.y1);
                }
                break;

            case 4:
                // Punto B
                if (!datosCargados) {
                    printf("\n[ERROR] Primero debe cargar los datos (Opcion 1 o 2).\n");
                } else {
                    fase1 = calcularPuntoA(mision.a1, mision.t1);
                    mision.v1 = fase1.v1;
                    mision.y1 = fase1.y1;

                    mision.v2 = calcularPuntoB(mision.v1, mision.y1, mision.a2, mision.hApagado);

                    printf("\n--- RESULTADO PUNTO B (Apagado de motores) ---\n");
                    printf("Rapidez maxima alcanzada (v2): %.2f m/s\n", mision.v2);
                }
                break;

            case 5:
                // Punto C
                if (!datosCargados) {
                    printf("\n[ERROR] Primero debe cargar los datos (Opcion 1 o 2).\n");
                } else {
                    fase1 = calcularPuntoA(mision.a1, mision.t1);
                    mision.v1 = fase1.v1;
                    mision.y1 = fase1.y1;

                    mision.v2 = calcularPuntoB(mision.v1, mision.y1, mision.a2, mision.hApagado);
                    mision.hMax = calcularPuntoC(mision.v2, mision.hApagado, mision.g);

                    printf("\n--- RESULTADO PUNTO C (Falla de motores y caida libre) ---\n");
                    printf("Altitud maxima alcanzada (h_max): %.2f m\n", mision.hMax);
                }
                break;

            case 6:
                // Punto D
                if (!datosCargados) {
                    printf("\n[ERROR] Primero debe cargar los datos (Opcion 1 o 2).\n");
                } else {
                    mision.multiploG = calcularPuntoD(mision.a1, mision.g);

                    printf("\n--- RESULTADO PUNTO D (Fuerza G en Fase 1) ---\n");
                    printf("Aceleracion aparente experimentada: %.2f g\n", mision.multiploG);
                }
                break;

            case 7:
                printf("\nSaliendo del simulador Artemis. Hasta luego!\n");
                break;
        }

    } while (opcion != 7);

    return 0;
}

void mostrarMenuPrincipal(void) {
    printf("\n==================== MENU PRINCIPAL ====================\n");
    printf("1. Cargar datos oficiales del escenario SLS (por defecto)\n");
    printf("2. Ingresar parametros personalizados de vuelo\n");
    printf("3. Calcular Punto A: Rapidez y altitud al desacople SRB\n");
    printf("4. Calcular Punto B: Rapidez maxima al apagar motores\n");
    printf("5. Calcular Punto C: Altitud maxima ante falla de motores\n");
    printf("6. Calcular Punto D: Aceleracion Fase 1 en multiplos de g\n");
    printf("7. Salir del programa\n");
    printf("========================================================\n");
}
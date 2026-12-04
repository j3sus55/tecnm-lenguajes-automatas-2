#include "api_sesion03.h"
#include <limits.h>
#include <stdio.h>

int escribir_texto(const char *ruta, const char *texto)
{
    FILE *archivo;

    if (ruta == NULL || texto == NULL) {
        return -1;
    }

    archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return -1;
    }

    if (fputs(texto, archivo) == EOF) {
        fclose(archivo);
        return -1;
    }

    if (fclose(archivo) == EOF) {
        return -1;
    }

    return 0;
}

int contar_lineas(const char *ruta)
{
    if (ruta == NULL) return -1;
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) return -1;

    int lineas = 0;
    int inicio_de_linea = 1;
    int caracter;
    while ((caracter = fgetc(archivo)) != EOF) {
        if (inicio_de_linea) {
            if (lineas == INT_MAX) {
                fclose(archivo);
                return -1;
            }
            ++lineas;
        }
        inicio_de_linea = caracter == '\n';
    }

    int error = ferror(archivo);
    return fclose(archivo) == EOF || error ? -1 : lineas;
}

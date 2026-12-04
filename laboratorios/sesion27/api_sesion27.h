/* api_sesion27.h - contrato de la Sesion 27
 * Desplazamientos para arreglos 1D y 2D
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION27_H
#define API_SESION27_H

int emitir_acceso(char lineas[][64], int max, const char *base, const char *indice, int ancho, int *temporales);
int emitir_acceso_2d(char lineas[][64], int max, const char *base, const char *i, const char *j, int filas, int ancho, int *temporales);

#endif /* API_SESION27_H */

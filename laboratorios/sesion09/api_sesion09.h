/* api_sesion09.h - contrato de la Sesion 09
 * Diagnóstico con línea y columna
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION09_H
#define API_SESION09_H

void reportar(const char *archivo, int linea, int columna, const char *mensaje, char *salida, int cap);

#endif /* API_SESION09_H */

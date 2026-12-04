/* api_sesion25.h - contrato de la Sesion 25
 * Esqueleto TAC de while y for
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION25_H
#define API_SESION25_H

void emitir_while(char lineas[][64], int max, int *n, const char *cond, int *etiquetas);
void emitir_for(char lineas[][64], int max, int *n, const char *inicio, const char *cond, const char *post, int *etiquetas);

#endif /* API_SESION25_H */

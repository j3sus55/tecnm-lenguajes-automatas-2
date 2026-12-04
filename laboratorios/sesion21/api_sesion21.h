/* api_sesion21.h - contrato de la Sesion 21
 * Cuádruplos y temporales únicos
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION21_H
#define API_SESION21_H

void nuevo_temporal(char *dst, int cap, int *contador);
void emitir_cuadruplo(char *dst, int cap, const char *op, const char *a1, const char *a2, const char *res);

#endif /* API_SESION21_H */

/* api_sesion23.h - contrato de la Sesion 23
 * Etiquetas y saltos incondicionales
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION23_H
#define API_SESION23_H

void nueva_etiqueta(char *dst, int cap, int *contador);
void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto);

#endif /* API_SESION23_H */

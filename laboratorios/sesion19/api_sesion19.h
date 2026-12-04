/* api_sesion19.h - contrato de la Sesion 19
 * Offsets de miembros y tamaño de struct
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION19_H
#define API_SESION19_H

typedef struct Campo {
    const char *nombre;
    const char *tipo;
} Campo;

int offset_campo(const Campo *campos, int total, const char *nombre);
int tamano_struct(const Campo *campos, int total);

#endif /* API_SESION19_H */

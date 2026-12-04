/* api_sesion14.h - contrato de la Sesion 14
 * Declaración previa y redeclaración
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION14_H
#define API_SESION14_H

#define TABLA_MAX 16
typedef struct Tabla {
    const char *nombres[TABLA_MAX];
    int total;
} Tabla;

int declarar(Tabla *tabla, const char *nombre);
int usar(const Tabla *tabla, const char *nombre);

#endif /* API_SESION14_H */

/* api_sesion13.h - contrato de la Sesion 13
 * Pila de ámbitos y búsqueda jerárquica
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION13_H
#define API_SESION13_H

#define AMBITO_MAX 8
typedef struct Ambito {
    const char *nombre;
    const char *nombres[AMBITO_MAX];
    int total;
    struct Ambito *padre;
} Ambito;

int declarar(Ambito *ambito, const char *nombre);
const char *buscar(const Ambito *ambito, const char *nombre);

#endif /* API_SESION13_H */

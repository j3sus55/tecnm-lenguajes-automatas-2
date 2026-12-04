/* api_sesion12.h - contrato de la Sesion 12
 * Registro de símbolo y offsets alineados
 *
 * Esta cabecera es el contrato: el harness y tu implementacion
 * deben incluirla. Si cambias una firma, el harness dejara de compilar.
 */
#ifndef API_SESION12_H
#define API_SESION12_H

typedef struct Simbolo {
    const char *nombre;
    const char *tipo;
    int offset;
} Simbolo;

int ancho_de_tipo(const char *tipo);
int asignar_offset(Simbolo *simbolo, int cursor);

#endif /* API_SESION12_H */

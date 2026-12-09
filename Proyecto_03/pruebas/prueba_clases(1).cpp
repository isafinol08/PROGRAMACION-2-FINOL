// Pruebas automaticas del Caso de Uso 3 (setters que protegen el objeto) y de
// otras garantias del Proyecto 3. Se ejecuta desde la raiz del proyecto:
//     make prueba
// No modifica los archivos de datos/ (solo lee y prueba rechazos).
#include <cstdio>
#include <cstring>

#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/Vehiculo.hpp"

static int fallas = 0;
static int pruebas = 0;

#define VERIFICAR(cond, texto)                                          \
    do {                                                                \
        ++pruebas;                                                      \
        if (cond) std::printf("  [OK]    %s\n", texto);                 \
        else { std::printf("  [FALLA] %s\n", texto); ++fallas; }        \
    } while (0)

int main() {
    std::printf("== Estado inicial de los objetos ==\n");
    Vehiculo vacio;
    VERIFICAR(vacio.getId() == 0 && vacio.getAnio() == 0 && !vacio.estaEliminado(), "Vehiculo() queda en cero y eliminado=false");
    VERIFICAR(std::strlen(vacio.getPlaca()) == 0, "Vehiculo() tiene cadenas vacias");
    VERIFICAR(!vacio.estaCompleto(), "Vehiculo() no esta completo");

    std::printf("\n== Caso de Uso 3, pasos 1 y 2: el setter protege el anio ==\n");
    Vehiculo v("ABC123", "Toyota", "Corolla", 2015, 60000, "Juan Perez", "V-12345678", "0414-1234567");
    VERIFICAR(v.estaCompleto(), "Vehiculo valido esta completo");
    VERIFICAR(!v.setAnio(1900), "setAnio(1900) es rechazado");
    VERIFICAR(v.getAnio() == 2015, "el vehiculo conserva su anio anterior (2015)");
    VERIFICAR(!v.setAnio(2028), "setAnio(2028) es rechazado");
    VERIFICAR(v.setAnio(2020) && v.getAnio() == 2020, "setAnio(2020) es aceptado");
    VERIFICAR(!v.setKilometraje(100), "el kilometraje no puede bajar");
    VERIFICAR(v.getKilometraje() == 60000, "el kilometraje se conserva");
    VERIFICAR(!v.setMarca(""), "setMarca(\"\") es rechazado");
    VERIFICAR(std::strcmp(v.getMarca(), "Toyota") == 0, "la marca se conserva");

    std::printf("\n== Caso de Uso 3, paso 3: repuesto con precio 0 ==\n");
    Repuesto r("TST-001", "Prueba", "Marca", 10.0f, 5, 1);
    VERIFICAR(r.estaCompleto(), "Repuesto valido esta completo");
    VERIFICAR(!r.setPrecio(0.0f), "setPrecio(0) es rechazado");
    VERIFICAR(r.getPrecio() == 10.0f, "el repuesto conserva su precio");
    VERIFICAR(!r.setStock(-1), "setStock(-1) es rechazado");

    Repuesto malo("TST-002", "Prueba", "Marca", 0.0f, 5, 1);
    VERIFICAR(!malo.estaCompleto(), "Repuesto con precio 0 no esta completo");
    int antes = GestorArchivos::totalRegistros(RUTA_REPUESTOS);
    int idNuevo = 0;
    Resultado res = OperacionesRepuestos::registrar(malo, &idNuevo);
    int despues = GestorArchivos::totalRegistros(RUTA_REPUESTOS);
    VERIFICAR(res != RES_OK, "registrar() rechaza el repuesto con precio 0");
    VERIFICAR(antes == despues, "no se escribio nada en repuestos.bin (mismo total de registros)");

    std::printf("\n== Validaciones (formato) ==\n");
    VERIFICAR(Validaciones::esPlacaValida("ABC123"), "placa ABC123 valida");
    VERIFICAR(!Validaciones::esPlacaValida("AB1"), "placa AB1 (muy corta) invalida");
    VERIFICAR(!Validaciones::esPlacaValida("ABC-1234"), "placa con guion invalida");
    VERIFICAR(Validaciones::esFechaValida("2026-02-28") && !Validaciones::esFechaValida("2026-02-30"), "fechas reales");

    std::printf("\n== Tamanos (formato binario del Proyecto 2) ==\n");
    VERIFICAR(Vehiculo::tamanio() == 288, "Vehiculo::tamanio() == 288");
    VERIFICAR(Repuesto::tamanio() == 208, "Repuesto::tamanio() == 208");

    std::printf("\nResultado: %d pruebas, %d fallas\n", pruebas, fallas);
    return fallas == 0 ? 0 : 1;
}

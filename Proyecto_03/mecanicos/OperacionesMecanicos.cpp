#include "OperacionesMecanicos.hpp"

#include <cstring>

#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Constantes.hpp"

int OperacionesMecanicos::contarActivos() { return GestorArchivos::contarActivos(RUTA_MECANICOS); }
int OperacionesMecanicos::contarTotales() { return GestorArchivos::totalRegistros(RUTA_MECANICOS); }

Resultado OperacionesMecanicos::obtenerPorID(int id, Mecanico& salida, long* posicion) {
    Resultado r = resultadoDeLectura(GestorArchivos::leerPorID(RUTA_MECANICOS, id, salida, posicion),
                                     RES_MECANICO_NO_EXISTE);
    if (r == RES_OK && salida.estaEliminado()) return RES_MECANICO_DE_BAJA;
    return r;
}

Resultado OperacionesMecanicos::obtenerPorCedula(const char* cedula, Mecanico& salida) {
    RecorridoArchivo<Mecanico> it(RUTA_MECANICOS);
    Mecanico m;
    while (it.siguiente(m)) {
        if (std::strcmp(m.getCedula(), cedula) == 0) {
            salida = m;
            return RES_OK;
        }
    }
    if (it.huboError()) return RES_ERROR_ARCHIVO;
    return RES_MECANICO_NO_EXISTE;
}

Resultado OperacionesMecanicos::registrar(Mecanico datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;

    Mecanico existente;
    Resultado r = obtenerPorCedula(datos.getCedula(), existente);
    if (r == RES_OK) return RES_DUPLICADO;
    if (r != RES_MECANICO_NO_EXISTE) return r;

    return resultadoDeEscritura(GestorArchivos::guardar(RUTA_MECANICOS, datos, idNuevo));
}

Resultado OperacionesMecanicos::listar(Mecanico resultados[], int* cantidad, bool* hayMas, int saltar) {
    *cantidad = 0;
    *hayMas = false;
    RecorridoArchivo<Mecanico> it(RUTA_MECANICOS);
    int vistos = 0;
    Mecanico m;
    while (it.siguiente(m)) {
        if (vistos++ < saltar) continue;
        if (*cantidad == MAX_RESULTADOS) { *hayMas = true; return RES_OK; }
        resultados[(*cantidad)++] = m;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

Resultado OperacionesMecanicos::darDeBaja(int id) {
    Mecanico m;
    Resultado r = obtenerPorID(id, m);
    if (r != RES_OK) return r;                       // no existe o ya esta de baja
    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(id);
    if (abiertas < 0) return RES_ERROR_ARCHIVO;
    if (abiertas > 0) return RES_MECANICO_CON_ORDENES_ABIERTAS;
    return resultadoDeEscritura(GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id));
}

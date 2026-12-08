#include "OperacionesRepuestos.hpp"

#include <cstring>

#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"

int OperacionesRepuestos::contarActivos() { return GestorArchivos::contarActivos(RUTA_REPUESTOS); }

Resultado OperacionesRepuestos::obtenerPorID(int id, Repuesto& salida, long* posicion) {
    Resultado r = resultadoDeLectura(GestorArchivos::leerPorID(RUTA_REPUESTOS, id, salida, posicion),
                                     RES_REPUESTO_NO_EXISTE);
    if (r == RES_OK && salida.estaEliminado()) return RES_REPUESTO_ELIMINADO;
    return r;
}

Resultado OperacionesRepuestos::obtenerPorCodigo(const char* codigo, Repuesto& salida) {
    RecorridoArchivo<Repuesto> it(RUTA_REPUESTOS);
    Repuesto r;
    while (it.siguiente(r)) {
        if (!r.estaEliminado() && std::strcmp(r.getCodigo(), codigo) == 0) {
            salida = r;
            return RES_OK;
        }
    }
    if (it.huboError()) return RES_ERROR_ARCHIVO;
    return RES_REPUESTO_NO_EXISTE;
}

Resultado OperacionesRepuestos::registrar(Repuesto datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;     // precio <= 0, stock < 0... (nada se escribe)

    Repuesto existente;
    Resultado r = obtenerPorCodigo(datos.getCodigo(), existente);
    if (r == RES_OK) return RES_DUPLICADO;
    if (r != RES_REPUESTO_NO_EXISTE) return r;

    return resultadoDeEscritura(GestorArchivos::guardar(RUTA_REPUESTOS, datos, idNuevo));
}

Resultado OperacionesRepuestos::buscar(const char* texto, Repuesto resultados[], int* cantidad,
                                       bool* hayMas, int saltar) {
    *cantidad = 0;
    *hayMas = false;
    RecorridoArchivo<Repuesto> it(RUTA_REPUESTOS);
    int coincidencias = 0;
    Repuesto r;
    while (it.siguiente(r)) {
        if (r.estaEliminado()) continue;
        if (!Formatos::contieneTexto(r.getCodigo(), texto) && !Formatos::contieneTexto(r.getNombre(), texto)) continue;
        if (coincidencias++ < saltar) continue;
        if (*cantidad == MAX_RESULTADOS) { *hayMas = true; return RES_OK; }
        resultados[(*cantidad)++] = r;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

Resultado OperacionesRepuestos::listar(Repuesto resultados[], int* cantidad, bool* hayMas, int saltar) {
    return buscar("", resultados, cantidad, hayMas, saltar);
}

Resultado OperacionesRepuestos::registrarEntrada(int idRepuesto, int cantidad) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (!r.agregarStock(cantidad)) return RES_CANTIDAD_INVALIDA;
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_REPUESTOS, r));
}

Resultado OperacionesRepuestos::cambiarPrecio(int idRepuesto, float nuevoPrecio) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (!r.setPrecio(nuevoPrecio)) return RES_PRECIO_INVALIDO;
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_REPUESTOS, r));
}

Resultado OperacionesRepuestos::eliminar(int idRepuesto) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    int enUso = OperacionesOrdenes::repuestoEstaEnUso(idRepuesto);
    if (enUso < 0) return RES_ERROR_ARCHIVO;
    if (enUso > 0) return RES_REPUESTO_EN_USO;
    return resultadoDeEscritura(GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, idRepuesto));
}


// hola 
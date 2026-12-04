#include "OperacionesVehiculos.hpp"

#include <cstring>

#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"

int OperacionesVehiculos::contarActivos() { return GestorArchivos::contarActivos(RUTA_VEHICULOS); }

Resultado OperacionesVehiculos::registrar(Vehiculo datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;

    Vehiculo existente;
    Resultado r = obtenerPorPlaca(datos.getPlaca(), existente);
    if (r == RES_OK) return RES_DUPLICADO;
    if (r != RES_VEHICULO_NO_EXISTE) return r;               // error de archivo

    return resultadoDeEscritura(GestorArchivos::guardar(RUTA_VEHICULOS, datos, idNuevo));
}

Resultado OperacionesVehiculos::obtenerPorID(int id, Vehiculo& salida, long* posicion) {
    Resultado r = resultadoDeLectura(GestorArchivos::leerPorID(RUTA_VEHICULOS, id, salida, posicion),
                                     RES_VEHICULO_NO_EXISTE);
    if (r == RES_OK && salida.estaEliminado()) return RES_VEHICULO_ELIMINADO;
    return r;
}

Resultado OperacionesVehiculos::obtenerPorPlaca(const char* placa, Vehiculo& salida) {
    RecorridoArchivo<Vehiculo> it(RUTA_VEHICULOS);
    Vehiculo v;
    while (it.siguiente(v)) {
        if (!v.estaEliminado() && std::strcmp(v.getPlaca(), placa) == 0) {
            salida = v;
            return RES_OK;
        }
    }
    if (it.huboError()) return RES_ERROR_ARCHIVO;
    return RES_VEHICULO_NO_EXISTE;
}

Resultado OperacionesVehiculos::buscar(const char* texto, Vehiculo resultados[], int* cantidad,
                                       bool* hayMas, int saltar) {
    *cantidad = 0;
    *hayMas = false;
    RecorridoArchivo<Vehiculo> it(RUTA_VEHICULOS);
    int coincidencias = 0;
    Vehiculo v;
    while (it.siguiente(v)) {
        if (v.estaEliminado() || !Formatos::contieneTexto(v.getNombrePropietario(), texto)) continue;
        if (coincidencias++ < saltar) continue;
        if (*cantidad == MAX_RESULTADOS) { *hayMas = true; return RES_OK; }
        resultados[(*cantidad)++] = v;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

Resultado OperacionesVehiculos::listar(Vehiculo resultados[], int* cantidad, bool* hayMas, int saltar) {
    return buscar("", resultados, cantidad, hayMas, saltar);
}

Resultado OperacionesVehiculos::actualizar(int id, const char* marca, const char* modelo, int anio,
                                           const char* nombrePropietario, const char* cedulaPropietario,
                                           const char* telefonoPropietario) {
    Vehiculo v;
    Resultado r = obtenerPorID(id, v);
    if (r != RES_OK) return r;
    // Los setters validan; 'v' es una copia, si alguno rechaza no se escribe nada
    if (!v.setMarca(marca) || !v.setModelo(modelo) || !v.setAnio(anio) ||
        !v.setNombrePropietario(nombrePropietario) || !v.setCedulaPropietario(cedulaPropietario) ||
        !v.setTelefonoPropietario(telefonoPropietario))
        return RES_DATO_INVALIDO;
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_VEHICULOS, v));
}

Resultado OperacionesVehiculos::eliminar(int id) {
    Vehiculo v;
    Resultado r = obtenerPorID(id, v);
    if (r != RES_OK) return r;
    int n = OperacionesOrdenes::contarOrdenesDeVehiculo(id);
    if (n < 0) return RES_ERROR_ARCHIVO;
    if (n > 0) return RES_VEHICULO_CON_ORDENES;
    return resultadoDeEscritura(GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id));
}

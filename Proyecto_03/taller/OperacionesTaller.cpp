#include "OperacionesTaller.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/SistemaArchivos.hpp"
#include "../utilidades/Constantes.hpp"

Resultado OperacionesTaller::prepararArchivos(const char** archivoFallido) {
    *archivoFallido = RUTA_CARPETA;
    if (SistemaArchivos::crearCarpeta(RUTA_CARPETA) < 0) return RES_ERROR_ARCHIVO;

    const char* rutas[] = {RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES, RUTA_DETALLES};
    for (int i = 0; i < 5; i++) {
        if (!GestorArchivos::inicializar(rutas[i])) {
            *archivoFallido = rutas[i];
            return RES_ERROR_ARCHIVO;
        }
    }
    return RES_OK;
}

bool OperacionesTaller::existe() { return SistemaArchivos::existe(RUTA_TALLER); }

Resultado OperacionesTaller::registrar(Taller datos) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;
    return GestorArchivos::guardarUnico(RUTA_TALLER, datos) ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesTaller::obtener(Taller& salida) {
    return GestorArchivos::leerUnico(RUTA_TALLER, salida) ? RES_OK : RES_ERROR_ARCHIVO;
}

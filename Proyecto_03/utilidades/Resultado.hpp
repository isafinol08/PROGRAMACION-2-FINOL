#ifndef RESULTADO_HPP
#define RESULTADO_HPP

#include "../persistencia/ResArchivo.hpp"

// Resultado de una operacion de negocio. La interfaz lo traduce a mensajes.
enum Resultado {
    RES_OK,
    RES_ERROR_ARCHIVO,
    RES_DATO_INVALIDO,
    RES_DUPLICADO,
    RES_VEHICULO_NO_EXISTE,
    RES_VEHICULO_ELIMINADO,
    RES_MECANICO_NO_EXISTE,
    RES_MECANICO_DE_BAJA,
    RES_REPUESTO_NO_EXISTE,
    RES_REPUESTO_ELIMINADO,
    RES_ORDEN_NO_EXISTE,
    RES_CANTIDAD_INVALIDA,
    RES_PRECIO_INVALIDO,
    RES_VEHICULO_CON_ORDEN_ABIERTA,
    RES_VEHICULO_CON_ORDENES,
    RES_MECANICO_LLENO,
    RES_MECANICO_CON_ORDENES_ABIERTAS,
    RES_KM_MENOR,
    RES_ORDEN_NO_ABIERTA,
    RES_ORDEN_NO_ANULABLE,
    RES_STOCK_INSUFICIENTE,
    RES_LINEA_NO_EXISTE,
    RES_LIMITE_LINEAS,
    RES_ORDEN_SIN_CONTENIDO,
    RES_REPUESTO_EN_USO
};

// Convierte el resultado de una lectura de persistencia en un Resultado de
// negocio. 'siNoExiste' es lo que significa "ID fuera de rango" en cada entidad.
inline Resultado resultadoDeLectura(ResArchivo r, Resultado siNoExiste) {
    if (r == ARCH_OK) return RES_OK;
    if (r == ARCH_ID_NO_EXISTE) return siNoExiste;
    return RES_ERROR_ARCHIVO;
}

inline Resultado resultadoDeEscritura(ResArchivo r) {
    return r == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

#endif

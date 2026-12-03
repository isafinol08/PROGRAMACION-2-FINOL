#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP

#include "../utilidades/Resultado.hpp"
#include "Mecanico.hpp"

class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    static int contarActivos();     // -1 si fallo
    static int contarTotales();     // activos + dados de baja

    // Cedula unica (tambien entre los dados de baja: es la misma persona)
    static Resultado registrar(Mecanico datos, int* idNuevo);
    // RES_OK = activo, RES_MECANICO_DE_BAJA = de baja (igual se entrega), RES_MECANICO_NO_EXISTE
    static Resultado obtenerPorID(int id, Mecanico& salida, long* posicion = nullptr);
    static Resultado obtenerPorCedula(const char* cedula, Mecanico& salida);
    static Resultado listar(Mecanico resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado darDeBaja(int id);     // RES_MECANICO_CON_ORDENES_ABIERTAS si no se puede
};

#endif

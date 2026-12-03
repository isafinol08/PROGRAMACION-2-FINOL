#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP


#include "../utilidades/Resultado.hpp"
#include "Vehiculo.hpp"

// Reglas de negocio de vehiculos que involucran varios registros o archivos
class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    static int contarActivos();                                   // -1 si fallo

    // Placa unica entre los ACTIVOS
    static Resultado registrar(Vehiculo datos, int* idNuevo);
    // RES_OK, RES_VEHICULO_NO_EXISTE o RES_VEHICULO_ELIMINADO (en ese caso 'salida' trae los datos)
    static Resultado obtenerPorID(int id, Vehiculo& salida, long* posicion = nullptr);
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& salida);   // solo activos
    static Resultado buscar(const char* texto, Vehiculo resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado listar(Vehiculo resultados[], int* cantidad, bool* hayMas, int saltar);
    // No cambia id, placa ni kilometraje. Todo se valida sobre una copia antes de escribir.
    static Resultado actualizar(int id, const char* marca, const char* modelo, int anio,
                                const char* nombrePropietario, const char* cedulaPropietario,
                                const char* telefonoPropietario);
    static Resultado eliminar(int id);                            // RES_VEHICULO_CON_ORDENES si tiene ordenes
};

#endif

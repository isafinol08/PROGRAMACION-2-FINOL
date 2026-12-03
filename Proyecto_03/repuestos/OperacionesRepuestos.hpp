#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP

#include "../utilidades/Resultado.hpp"
#include "Repuesto.hpp"

class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    static int contarActivos();     // -1 si fallo

    static Resultado registrar(Repuesto datos, int* idNuevo);               // codigo unico entre activos
    static Resultado obtenerPorID(int id, Repuesto& salida, long* posicion = nullptr);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& salida); // solo activos
    static Resultado buscar(const char* texto, Repuesto resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado listar(Repuesto resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado registrarEntrada(int idRepuesto, int cantidad);
    static Resultado cambiarPrecio(int idRepuesto, float nuevoPrecio);      // no afecta ordenes ya registradas
    static Resultado eliminar(int idRepuesto);                              // RES_REPUESTO_EN_USO si esta en alguna orden
};

#endif

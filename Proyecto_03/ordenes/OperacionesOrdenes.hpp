#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

#include "../utilidades/Constantes.hpp"
#include "../utilidades/Resultado.hpp"
#include "DetalleOrden.hpp"
#include "OrdenServicio.hpp"

// Reglas de negocio de las ordenes. AQUI (y solo aqui) viven las reglas de las
// lineas de detalle: acumular un repuesto repetido, quitar una linea, respetar
// el limite y calcular el total con precios historicos (README_V3, seccion 6).
// Todas las validaciones se hacen ANTES de la primera escritura.
class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    // ---- consultas (-1 = error de archivo) ----
    static int contarTotales();
    static int contarPorEstado(const char* estado);                 // nullptr = todas
    static int contarOrdenesDeVehiculo(int idVehiculo);             // cualquier estado
    static int buscarAbiertaDeVehiculo(int idVehiculo);             // ID, 0 si no tiene
    static int contarAbiertasDeMecanico(int idMecanico);

    // ---- lineas de detalle ----
    static int contarLineasActivas(int idOrden);
    static int buscarLineaActiva(int idOrden, int idRepuesto, DetalleOrden& salida);   // ID de la linea, 0 si no hay
    static Resultado obtenerLineas(int idOrden, DetalleOrden lineas[], int* cantidad);
    static int repuestoEstaEnUso(int idRepuesto);                   // 1 si, 0 no (incluye ordenes anuladas)
    static float sumarLineas(const DetalleOrden lineas[], int n);   // suma cantidad * precio historico
    // total = manoObra + suma(lineas). El total NO se guarda: se calcula
    static Resultado calcularTotales(const OrdenServicio& o, float* totalRepuestos, float* totalOrden);

    // ---- operaciones ----
    static Resultado obtenerPorID(int id, OrdenServicio& salida, long* posicion = nullptr);
    static Resultado abrir(int idVehiculo, int idMecanico, int kmIngreso, const char* falla, int* idNuevo);
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    static Resultado cerrar(int idOrden, float manoObra);
    static Resultado anular(int idOrden);
    // estado == nullptr: todos; idVehiculo == 0: todos
    static Resultado listar(const char* estado, int idVehiculo, OrdenServicio resultados[],
                            int* cantidad, bool* hayMas, int saltar);
};

#endif

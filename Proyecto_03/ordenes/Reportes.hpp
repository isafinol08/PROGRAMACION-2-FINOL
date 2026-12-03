#ifndef REPORTES_HPP
#define REPORTES_HPP

#include "../utilidades/Constantes.hpp"
#include "../utilidades/Resultado.hpp"

struct UsoRepuesto {
    int  idRepuesto;
    long unidades;
};

// Reportes: solo cuentan las ordenes CERRADAS. Se calculan leyendo los archivos.
class Reportes {
public:
    Reportes() = delete;

    static Resultado facturacionVehiculo(int idVehiculo, float* total);
    static Resultado facturacionMecanico(int idMecanico, int* cerradas, float* manoObra, float* repuestos);
    static Resultado repuestosMasUsados(UsoRepuesto top[], int* cantidad);   // maximo TOP_REPUESTOS
};

#endif

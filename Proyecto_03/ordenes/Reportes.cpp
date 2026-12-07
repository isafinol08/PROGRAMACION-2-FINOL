#include "Reportes.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "DetalleOrden.hpp"
#include "OperacionesOrdenes.hpp"
#include "OrdenServicio.hpp"

Resultado Reportes::facturacionVehiculo(int idVehiculo, float* total) {
    *total = 0;
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    OrdenServicio o;
    while (it.siguiente(o)) {
        if (o.estaEliminado() || o.getIdVehiculo() != idVehiculo || !o.estaCerrada()) continue;
        float totalRep, totalOrden;
        Resultado r = OperacionesOrdenes::calcularTotales(o, &totalRep, &totalOrden);
        if (r != RES_OK) return r;
        *total += totalOrden;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

Resultado Reportes::facturacionMecanico(int idMecanico, int* cerradas, float* manoObra, float* repuestos) {
    *cerradas = 0;
    *manoObra = 0;
    *repuestos = 0;
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    OrdenServicio o;
    while (it.siguiente(o)) {
        if (o.estaEliminado() || o.getIdMecanico() != idMecanico || !o.estaCerrada()) continue;
        float totalRep, totalOrden;
        Resultado r = OperacionesOrdenes::calcularTotales(o, &totalRep, &totalOrden);
        if (r != RES_OK) return r;
        (*cerradas)++;
        *manoObra += o.getManoObra();
        *repuestos += totalRep;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

Resultado Reportes::repuestosMasUsados(UsoRepuesto top[], int* cantidad) {
    *cantidad = 0;
    int cantRep = GestorArchivos::totalRegistros(RUTA_REPUESTOS);
    if (cantRep < 0) return RES_ERROR_ARCHIVO;

    // Un contador por repuesto (indexado por ID). No son registros: son numeros.
    long* unidades = new long[cantRep + 1]();
    RecorridoArchivo<DetalleOrden> it(RUTA_DETALLES);
    DetalleOrden d;
    OrdenServicio o;
    while (it.siguiente(d)) {
        if (d.estaEliminado() || d.getIdRepuesto() < 1 || d.getIdRepuesto() > cantRep) continue;
        if (GestorArchivos::leerPorID(RUTA_ORDENES, d.getIdOrden(), o) != ARCH_OK) continue;
        if (o.estaCerrada()) unidades[d.getIdRepuesto()] += d.getCantidad();
    }
    if (it.huboError()) { delete[] unidades; return RES_ERROR_ARCHIVO; }

    while (*cantidad < TOP_REPUESTOS) {
        int mejor = 0;
        for (int i = 1; i <= cantRep; i++)
            if (unidades[i] > 0 && (mejor == 0 || unidades[i] > unidades[mejor])) mejor = i;
        if (mejor == 0) break;
        top[*cantidad].idRepuesto = mejor;
        top[*cantidad].unidades = unidades[mejor];
        (*cantidad)++;
        unidades[mejor] = 0;
    }
    delete[] unidades;
    return RES_OK;
}

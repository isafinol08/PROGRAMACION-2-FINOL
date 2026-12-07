#include "OperacionesOrdenes.hpp"

#include "OperacionesOrdenes.hpp"

#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"

// ------------------------------------------------------------------ consultas
int OperacionesOrdenes::contarTotales() { return GestorArchivos::totalRegistros(RUTA_ORDENES); }

int OperacionesOrdenes::contarPorEstado(const char* estado) {
    if (estado == nullptr) return contarTotales();
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    int n = 0;
    OrdenServicio o;
    while (it.siguiente(o))
        if (!o.estaEliminado() && o.tieneEstado(estado)) n++;
    return it.huboError() ? -1 : n;
}

int OperacionesOrdenes::contarOrdenesDeVehiculo(int idVehiculo) {
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    int n = 0;
    OrdenServicio o;
    while (it.siguiente(o))
        if (!o.estaEliminado() && o.getIdVehiculo() == idVehiculo) n++;
    return it.huboError() ? -1 : n;
}

int OperacionesOrdenes::buscarAbiertaDeVehiculo(int idVehiculo) {
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    OrdenServicio o;
    while (it.siguiente(o))
        if (!o.estaEliminado() && o.getIdVehiculo() == idVehiculo && o.estaAbierta()) return o.getId();
    return it.huboError() ? -1 : 0;
}

int OperacionesOrdenes::contarAbiertasDeMecanico(int idMecanico) {
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    int n = 0;
    OrdenServicio o;
    while (it.siguiente(o))
        if (!o.estaEliminado() && o.getIdMecanico() == idMecanico && o.estaAbierta()) n++;
    return it.huboError() ? -1 : n;
}

// ------------------------------------------------------------ lineas de detalle
int OperacionesOrdenes::contarLineasActivas(int idOrden) {
    RecorridoArchivo<DetalleOrden> it(RUTA_DETALLES);
    int n = 0;
    DetalleOrden d;
    while (it.siguiente(d))
        if (!d.estaEliminado() && d.getIdOrden() == idOrden) n++;
    return it.huboError() ? -1 : n;
}

int OperacionesOrdenes::buscarLineaActiva(int idOrden, int idRepuesto, DetalleOrden& salida) {
    RecorridoArchivo<DetalleOrden> it(RUTA_DETALLES);
    DetalleOrden d;
    while (it.siguiente(d)) {
        if (!d.estaEliminado() && d.getIdOrden() == idOrden && d.getIdRepuesto() == idRepuesto) {
            salida = d;
            return d.getId();
        }
    }
    return it.huboError() ? -1 : 0;
}

Resultado OperacionesOrdenes::obtenerLineas(int idOrden, DetalleOrden lineas[], int* cantidad) {
    *cantidad = 0;
    RecorridoArchivo<DetalleOrden> it(RUTA_DETALLES);
    DetalleOrden d;
    while (*cantidad < MAX_LINEAS_ORDEN && it.siguiente(d))
        if (!d.estaEliminado() && d.getIdOrden() == idOrden) lineas[(*cantidad)++] = d;
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

int OperacionesOrdenes::repuestoEstaEnUso(int idRepuesto) {
    RecorridoArchivo<DetalleOrden> it(RUTA_DETALLES);
    DetalleOrden d;
    while (it.siguiente(d))
        if (!d.estaEliminado() && d.getIdRepuesto() == idRepuesto) return 1;
    return it.huboError() ? -1 : 0;
}

float OperacionesOrdenes::sumarLineas(const DetalleOrden lineas[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) total += lineas[i].getSubtotal();
    return total;
}

Resultado OperacionesOrdenes::calcularTotales(const OrdenServicio& o, float* totalRepuestos, float* totalOrden) {
    DetalleOrden lineas[MAX_LINEAS_ORDEN];
    int n;
    Resultado r = obtenerLineas(o.getId(), lineas, &n);
    if (r != RES_OK) return r;
    *totalRepuestos = sumarLineas(lineas, n);
    *totalOrden = o.getManoObra() + *totalRepuestos;
    return RES_OK;
}

// ----------------------------------------------------------------- operaciones
Resultado OperacionesOrdenes::obtenerPorID(int id, OrdenServicio& salida, long* posicion) {
    return resultadoDeLectura(GestorArchivos::leerPorID(RUTA_ORDENES, id, salida, posicion), RES_ORDEN_NO_EXISTE);
}

// Escritura: primero la orden y despues el kilometraje del vehiculo
Resultado OperacionesOrdenes::abrir(int idVehiculo, int idMecanico, int kmIngreso, const char* falla, int* idNuevo) {
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorID(idVehiculo, v);
    if (r != RES_OK) return r;
    Mecanico m;
    r = OperacionesMecanicos::obtenerPorID(idMecanico, m);
    if (r != RES_OK) return r;                       // no existe o esta de baja

    char hoy[11];
    Formatos::fechaActual(hoy);
    OrdenServicio o(idVehiculo, idMecanico, kmIngreso, falla, hoy);
    if (!o.estaCompleto()) return RES_DATO_INVALIDO;

    int abierta = buscarAbiertaDeVehiculo(idVehiculo);
    if (abierta < 0) return RES_ERROR_ARCHIVO;
    if (abierta > 0) return RES_VEHICULO_CON_ORDEN_ABIERTA;

    int abiertasMec = contarAbiertasDeMecanico(idMecanico);
    if (abiertasMec < 0) return RES_ERROR_ARCHIVO;
    if (abiertasMec >= MAX_ORDENES_ABIERTAS) return RES_MECANICO_LLENO;

    if (!v.setKilometraje(kmIngreso)) return RES_KM_MENOR;   // el km nunca baja

    if (GestorArchivos::guardar(RUTA_ORDENES, o, idNuevo) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_VEHICULOS, v));
}

// Escritura: primero la LINEA y despues el STOCK (README_V2, pregunta 2)
Resultado OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta()) return RES_ORDEN_NO_ABIERTA;
    Repuesto rep;
    r = OperacionesRepuestos::obtenerPorID(idRepuesto, rep);
    if (r != RES_OK) return r;
    if (!DetalleOrden::cantidadValida(cantidad)) return RES_CANTIDAD_INVALIDA;
    if (!rep.descontarStock(cantidad)) return RES_STOCK_INSUFICIENTE;   // solo en memoria: aun no se escribe

    DetalleOrden linea;
    int idLinea = buscarLineaActiva(idOrden, idRepuesto, linea);
    if (idLinea < 0) return RES_ERROR_ARCHIVO;

    if (idLinea > 0) {
        // Ya estaba en la orden: se acumula en la misma linea (conserva su precio)
        if (!linea.acumular(cantidad)) return RES_CANTIDAD_INVALIDA;
        if (GestorArchivos::sobrescribir(RUTA_DETALLES, linea) != ARCH_OK) return RES_ERROR_ARCHIVO;
    } else {
        int n = contarLineasActivas(idOrden);
        if (n < 0) return RES_ERROR_ARCHIVO;
        if (n >= MAX_LINEAS_ORDEN) return RES_LIMITE_LINEAS;
        DetalleOrden nueva(idOrden, idRepuesto, cantidad, rep.getPrecio());   // precio vigente ahora
        if (!nueva.estaCompleto()) return RES_DATO_INVALIDO;
        if (GestorArchivos::guardar(RUTA_DETALLES, nueva) != ARCH_OK) return RES_ERROR_ARCHIVO;
    }
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep));
}

// Quita la LINEA COMPLETA (borrado logico) y devuelve sus unidades. Primero la linea, despues el stock.
Resultado OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta()) return RES_ORDEN_NO_ABIERTA;

    DetalleOrden linea;
    int idLinea = buscarLineaActiva(idOrden, idRepuesto, linea);
    if (idLinea < 0) return RES_ERROR_ARCHIVO;
    if (idLinea == 0) return RES_LINEA_NO_EXISTE;

    Repuesto rep;
    r = OperacionesRepuestos::obtenerPorID(idRepuesto, rep);
    if (r != RES_OK) return r;
    if (!rep.agregarStock(linea.getCantidad())) return RES_CANTIDAD_INVALIDA;

    if (GestorArchivos::marcarEliminado<DetalleOrden>(RUTA_DETALLES, idLinea) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep));
}

Resultado OperacionesOrdenes::cerrar(int idOrden, float manoObra) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta()) return RES_ORDEN_NO_ABIERTA;

    char hoy[11];
    Formatos::fechaActual(hoy);
    if (!o.cerrar(manoObra, hoy)) return RES_DATO_INVALIDO;      // mano de obra negativa (solo en memoria)
    int n = contarLineasActivas(idOrden);
    if (n < 0) return RES_ERROR_ARCHIVO;
    if (n == 0 && manoObra <= 0) return RES_ORDEN_SIN_CONTENIDO;

    return resultadoDeEscritura(GestorArchivos::sobrescribir(RUTA_ORDENES, o));
}

// Escritura: primero el ESTADO (asi no se puede anular dos veces) y despues el stock de cada linea
Resultado OperacionesOrdenes::anular(int idOrden) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.anular()) return RES_ORDEN_NO_ANULABLE;               // solo en memoria

    DetalleOrden lineas[MAX_LINEAS_ORDEN];
    int n;
    r = obtenerLineas(idOrden, lineas, &n);
    if (r != RES_OK) return r;

    // Validar antes de escribir: cada repuesto debe existir y poder recibir las unidades
    Repuesto repuestos[MAX_LINEAS_ORDEN];
    for (int i = 0; i < n; i++) {
        r = OperacionesRepuestos::obtenerPorID(lineas[i].getIdRepuesto(), repuestos[i]);
        if (r != RES_OK) return r;
        if (!repuestos[i].agregarStock(lineas[i].getCantidad())) return RES_CANTIDAD_INVALIDA;
    }

    if (GestorArchivos::sobrescribir(RUTA_ORDENES, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    for (int i = 0; i < n; i++)
        if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuestos[i]) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesOrdenes::listar(const char* estado, int idVehiculo, OrdenServicio resultados[],
                                     int* cantidad, bool* hayMas, int saltar) {
    *cantidad = 0;
    *hayMas = false;
    RecorridoArchivo<OrdenServicio> it(RUTA_ORDENES);
    int coincidencias = 0;
    OrdenServicio o;
    while (it.siguiente(o)) {
        if (o.estaEliminado()) continue;
        if (estado != nullptr && !o.tieneEstado(estado)) continue;
        if (idVehiculo != 0 && o.getIdVehiculo() != idVehiculo) continue;
        if (coincidencias++ < saltar) continue;
        if (*cantidad == MAX_RESULTADOS) { *hayMas = true; return RES_OK; }
        resultados[(*cantidad)++] = o;
    }
    return it.huboError() ? RES_ERROR_ARCHIVO : RES_OK;
}

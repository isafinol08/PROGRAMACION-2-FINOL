#include "DetalleOrden.hpp"

#include <climits>
#include <cstring>

DetalleOrden::DetalleOrden() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

DetalleOrden::DetalleOrden(int idOrden, int idRepuesto, int cantidad, float precioUnitario) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    idOrden_ = idOrden;
    idRepuesto_ = idRepuesto;
    cantidad_ = cantidad;
    precioUnitario_ = precioUnitario;
}

bool DetalleOrden::setCantidad(int v) {
    if (!cantidadValida(v)) return false;
    cantidad_ = v;
    return true;
}

bool DetalleOrden::acumular(int cantidad) {
    if (!cantidadValida(cantidad) || cantidad_ > INT_MAX - cantidad) return false;
    cantidad_ += cantidad;
    return true;
}

bool DetalleOrden::estaCompleto() const {
    return idOrden_ > 0 && idRepuesto_ > 0 && cantidad_ > 0 && precioUnitario_ > 0;
}

void DetalleOrden::inicializarRegistro(int id, time_t ahora) {
    id_ = id;
    eliminado_ = false;
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

void DetalleOrden::registrarModificacion(time_t ahora) { fechaUltimaModificacion_ = ahora; }
void DetalleOrden::marcarEliminado() { eliminado_ = true; }

#include "OrdenServicio.hpp"

#include <cstring>

#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

OrdenServicio::OrdenServicio() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

OrdenServicio::OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                             const char* descripcionFalla, const char* fechaApertura) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    idVehiculo_ = idVehiculo;
    idMecanico_ = idMecanico;
    kilometrajeIngreso_ = kilometrajeIngreso;
    Formatos::copiarTexto(descripcionFalla_, descripcionFalla, TAM_FALLA);
    Formatos::copiarTexto(fechaApertura_, fechaApertura, TAM_FECHA);
    Formatos::copiarTexto(estado_, ESTADO_ABIERTA, TAM_ESTADO);
    manoObra_ = 0;
}

bool OrdenServicio::tieneEstado(const char* estado) const { return std::strcmp(estado_, estado) == 0; }
bool OrdenServicio::estaAbierta() const { return tieneEstado(ESTADO_ABIERTA); }
bool OrdenServicio::estaCerrada() const { return tieneEstado(ESTADO_CERRADA); }
bool OrdenServicio::estaAnulada() const { return tieneEstado(ESTADO_ANULADA); }

bool OrdenServicio::cerrar(float manoObra, const char* fechaCierre) {
    if (!estaAbierta()) return false;
    if (!(manoObra >= 0)) return false;
    if (!Validaciones::esFechaValida(fechaCierre)) return false;
    manoObra_ = manoObra;
    Formatos::copiarTexto(fechaCierre_, fechaCierre, TAM_FECHA);
    Formatos::copiarTexto(estado_, ESTADO_CERRADA, TAM_ESTADO);
    return true;
}

bool OrdenServicio::anular() {
    if (!estaAbierta() && !estaCerrada()) return false;
    Formatos::copiarTexto(estado_, ESTADO_ANULADA, TAM_ESTADO);
    return true;
}

bool OrdenServicio::estaCompleto() const {
    bool estadoConocido = estaAbierta() || estaCerrada() || estaAnulada();
    return idVehiculo_ > 0 && idMecanico_ > 0 && Validaciones::esFechaValida(fechaApertura_) &&
           !Validaciones::esVacio(descripcionFalla_) && kilometrajeIngreso_ >= 0 &&
           manoObra_ >= 0 && estadoConocido;
}

void OrdenServicio::inicializarRegistro(int id, time_t ahora) {
    id_ = id;
    eliminado_ = false;
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

void OrdenServicio::registrarModificacion(time_t ahora) { fechaUltimaModificacion_ = ahora; }
void OrdenServicio::marcarEliminado() { eliminado_ = true; }

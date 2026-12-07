#include "Taller.hpp"

#include <cstring>

#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

Taller::Taller() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

Taller::Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    Formatos::copiarTexto(nombre_, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(rif_, rif, TAM_RIF);
    Formatos::copiarTexto(direccion_, direccion, TAM_DIRECCION);
    Formatos::copiarTexto(telefono_, telefono, TAM_TELEFONO);
}

bool Taller::setNombre(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_NOMBRE)) return false;
    Formatos::copiarTexto(nombre_, v, TAM_NOMBRE);
    return true;
}
bool Taller::setRif(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_RIF)) return false;
    Formatos::copiarTexto(rif_, v, TAM_RIF);
    return true;
}
bool Taller::setDireccion(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_DIRECCION)) return false;
    Formatos::copiarTexto(direccion_, v, TAM_DIRECCION);
    return true;
}
bool Taller::setTelefono(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_TELEFONO)) return false;
    Formatos::copiarTexto(telefono_, v, TAM_TELEFONO);
    return true;
}

bool Taller::estaCompleto() const {
    return !Validaciones::esVacio(nombre_) && !Validaciones::esVacio(rif_) &&
           !Validaciones::esVacio(direccion_) && !Validaciones::esVacio(telefono_);
}

void Taller::registrarCreacion(time_t ahora) {
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

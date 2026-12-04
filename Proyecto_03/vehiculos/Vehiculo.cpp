#include "Vehiculo.hpp"

#include <cstring>

#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

Vehiculo::Vehiculo() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

Vehiculo::Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
                   const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    Formatos::copiarTexto(placa_, placa, TAM_PLACA);
    Formatos::aMayusculas(placa_);
    Formatos::copiarTexto(marca_, marca, TAM_MARCA);
    Formatos::copiarTexto(modelo_, modelo, TAM_MODELO);
    anio_ = anio;                      // se valida en estaCompleto()
    kilometraje_ = kilometraje;
    Formatos::copiarTexto(nombrePropietario_, nombrePropietario, TAM_NOMBRE);
    Formatos::copiarTexto(cedulaPropietario_, cedulaPropietario, TAM_CEDULA);
    Formatos::aMayusculas(cedulaPropietario_);
    Formatos::copiarTexto(telefonoPropietario_, telefonoPropietario, TAM_TELEFONO);
}

bool Vehiculo::anioValido(int anio) {
    return Validaciones::enRango(anio, ANIO_MINIMO, ANIO_MAXIMO);
}

bool Vehiculo::setMarca(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_MARCA)) return false;
    Formatos::copiarTexto(marca_, v, TAM_MARCA);
    return true;
}

bool Vehiculo::setModelo(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_MODELO)) return false;
    Formatos::copiarTexto(modelo_, v, TAM_MODELO);
    return true;
}

bool Vehiculo::setAnio(int v) {
    if (!anioValido(v)) return false;
    anio_ = v;
    return true;
}

bool Vehiculo::setKilometraje(int v) {
    if (v < 0 || v < kilometraje_) return false;
    kilometraje_ = v;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_NOMBRE)) return false;
    Formatos::copiarTexto(nombrePropietario_, v, TAM_NOMBRE);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* v) {
    if (v == nullptr || (int)std::strlen(v) >= TAM_CEDULA) return false;
    char tmp[TAM_CEDULA];
    Formatos::copiarTexto(tmp, v, TAM_CEDULA);
    Formatos::aMayusculas(tmp);
    if (!Validaciones::esCedulaValida(tmp)) return false;
    Formatos::copiarTexto(cedulaPropietario_, tmp, TAM_CEDULA);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_TELEFONO)) return false;
    Formatos::copiarTexto(telefonoPropietario_, v, TAM_TELEFONO);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return Validaciones::esPlacaValida(placa_) &&
           !Validaciones::esVacio(marca_) && !Validaciones::esVacio(modelo_) &&
           anioValido(anio_) && kilometraje_ >= 0 &&
           !Validaciones::esVacio(nombrePropietario_) &&
           Validaciones::esCedulaValida(cedulaPropietario_) &&
           !Validaciones::esVacio(telefonoPropietario_);
}

void Vehiculo::inicializarRegistro(int id, time_t ahora) {
    id_ = id;
    eliminado_ = false;
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

void Vehiculo::registrarModificacion(time_t ahora) { fechaUltimaModificacion_ = ahora; }
void Vehiculo::marcarEliminado() { eliminado_ = true; }

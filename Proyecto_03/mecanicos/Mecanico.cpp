#include "Mecanico.hpp"

#include <cstring>

#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

Mecanico::Mecanico() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

Mecanico::Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    Formatos::copiarTexto(nombre_, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(cedula_, cedula, TAM_CEDULA);
    Formatos::aMayusculas(cedula_);
    Formatos::copiarTexto(especialidad_, especialidad, TAM_ESPECIALIDAD);
    Formatos::aMayusculas(especialidad_);
    Formatos::copiarTexto(fechaIngreso_, fechaIngreso, TAM_FECHA);
}

bool Mecanico::setNombre(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_NOMBRE)) return false;
    Formatos::copiarTexto(nombre_, v, TAM_NOMBRE);
    return true;
}

bool Mecanico::setEspecialidad(const char* v) {
    if (v == nullptr || (int)std::strlen(v) >= TAM_ESPECIALIDAD) return false;
    char tmp[TAM_ESPECIALIDAD];
    Formatos::copiarTexto(tmp, v, TAM_ESPECIALIDAD);
    Formatos::aMayusculas(tmp);
    if (!Validaciones::esEspecialidadValida(tmp)) return false;
    Formatos::copiarTexto(especialidad_, tmp, TAM_ESPECIALIDAD);
    return true;
}

bool Mecanico::estaCompleto() const {
    return !Validaciones::esVacio(nombre_) && Validaciones::esCedulaValida(cedula_) &&
           Validaciones::esEspecialidadValida(especialidad_) && Validaciones::esFechaValida(fechaIngreso_);
}

void Mecanico::inicializarRegistro(int id, time_t ahora) {
    id_ = id;
    eliminado_ = false;
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

void Mecanico::registrarModificacion(time_t ahora) { fechaUltimaModificacion_ = ahora; }
void Mecanico::marcarEliminado() { eliminado_ = true; }

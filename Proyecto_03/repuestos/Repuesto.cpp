#include "Repuesto.hpp"

#include <climits>
#include <cstring>

#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

Repuesto::Repuesto() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

Repuesto::Repuesto(const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo) {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    Formatos::copiarTexto(codigo_, codigo, TAM_CODIGO);
    Formatos::aMayusculas(codigo_);
    Formatos::copiarTexto(nombre_, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(marca_, marca, TAM_MARCA);
    precio_ = precio;               // se valida en estaCompleto()
    stock_ = stock;
    stockMinimo_ = stockMinimo;
}

bool Repuesto::setNombre(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_NOMBRE)) return false;
    Formatos::copiarTexto(nombre_, v, TAM_NOMBRE);
    return true;
}

bool Repuesto::setMarca(const char* v) {
    if (!Validaciones::esTextoValido(v, TAM_MARCA)) return false;
    Formatos::copiarTexto(marca_, v, TAM_MARCA);
    return true;
}

bool Repuesto::setPrecio(float v) {
    if (!(v > 0)) return false;
    precio_ = v;
    return true;
}

bool Repuesto::setStock(int v) {
    if (v < 0) return false;
    stock_ = v;
    return true;
}

bool Repuesto::setStockMinimo(int v) {
    if (v < 0) return false;
    stockMinimo_ = v;
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (cantidad <= 0 || stock_ > INT_MAX - cantidad) return false;
    stock_ += cantidad;
    return true;
}

bool Repuesto::descontarStock(int cantidad) {
    if (cantidad <= 0 || stock_ < cantidad) return false;
    stock_ -= cantidad;
    return true;
}

bool Repuesto::estaCompleto() const {
    return !Validaciones::esVacio(codigo_) && !Validaciones::esVacio(nombre_) &&
           !Validaciones::esVacio(marca_) && precio_ > 0 && stock_ >= 0 && stockMinimo_ >= 0;
}

void Repuesto::inicializarRegistro(int id, time_t ahora) {
    id_ = id;
    eliminado_ = false;
    fechaCreacion_ = ahora;
    fechaUltimaModificacion_ = ahora;
}

void Repuesto::registrarModificacion(time_t ahora) { fechaUltimaModificacion_ = ahora; }
void Repuesto::marcarEliminado() { eliminado_ = true; }

#ifndef TALLER_HPP
#define TALLER_HPP

#include <ctime>
#include <type_traits>

// Datos del taller (taller.bin: un unico registro, sin header)
class Taller {
public:
    enum { TAM_NOMBRE = 100, TAM_RIF = 20, TAM_DIRECCION = 200, TAM_TELEFONO = 20 };

    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    const char* getNombre() const { return nombre_; }
    const char* getRif() const { return rif_; }
    const char* getDireccion() const { return direccion_; }
    const char* getTelefono() const { return telefono_; }
    time_t getFechaCreacion() const { return fechaCreacion_; }
    time_t getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);

    bool estaCompleto() const;
    static int tamanio() { return (int)sizeof(Taller); }

private:
    friend class GestorArchivos;
    void registrarCreacion(time_t ahora);

    char   nombre_[TAM_NOMBRE];
    char   rif_[TAM_RIF];
    char   direccion_[TAM_DIRECCION];
    char   telefono_[TAM_TELEFONO];
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(Taller) == 360, "Taller debe medir 360 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe poder escribirse byte a byte");

#endif

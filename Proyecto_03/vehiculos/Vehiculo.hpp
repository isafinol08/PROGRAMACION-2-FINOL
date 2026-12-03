#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <type_traits>

class Vehiculo {
public:
    enum { ANIO_MINIMO = 1950, ANIO_MAXIMO = 2027 };
    enum { TAM_PLACA = 10, TAM_MARCA = 50, TAM_MODELO = 50, TAM_NOMBRE = 100,
           TAM_CEDULA = 20, TAM_TELEFONO = 20 };

    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario);

    // Getters
    int         getId() const { return id_; }
    const char* getPlaca() const { return placa_; }
    const char* getMarca() const { return marca_; }
    const char* getModelo() const { return modelo_; }
    int         getAnio() const { return anio_; }
    int         getKilometraje() const { return kilometraje_; }
    const char* getNombrePropietario() const { return nombrePropietario_; }
    const char* getCedulaPropietario() const { return cedulaPropietario_; }
    const char* getTelefonoPropietario() const { return telefonoPropietario_; }
    bool        estaEliminado() const { return eliminado_; }
    time_t      getFechaCreacion() const { return fechaCreacion_; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }

    // Setters con validacion: si el valor no es valido retornan false y el objeto no cambia.
    // (id, placa y fechaCreacion no tienen setter: no cambian despues de crearse)
    bool setMarca(const char* valor);
    bool setModelo(const char* valor);
    bool setAnio(int valor);
    bool setKilometraje(int valor);           // nunca puede bajar
    bool setNombrePropietario(const char* valor);
    bool setCedulaPropietario(const char* valor);
    bool setTelefonoPropietario(const char* valor);

    static bool anioValido(int anio);
    bool estaCompleto() const;                // todos los datos obligatorios presentes y validos
    static int tamanio() { return (int)sizeof(Vehiculo); }

private:
    friend class GestorArchivos;              // unico que asigna ID, fechas y marca de eliminado
    void inicializarRegistro(int id, time_t ahora);
    void registrarModificacion(time_t ahora);
    void marcarEliminado();

    int    id_;
    char   placa_[TAM_PLACA];
    char   marca_[TAM_MARCA];
    char   modelo_[TAM_MODELO];
    int    anio_;
    int    kilometraje_;
    char   nombrePropietario_[TAM_NOMBRE];
    char   cedulaPropietario_[TAM_CEDULA];
    char   telefonoPropietario_[TAM_TELEFONO];
    bool   eliminado_;
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe medir 288 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe poder escribirse byte a byte");

#endif

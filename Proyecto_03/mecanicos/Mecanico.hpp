#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <ctime>
#include <type_traits>

class Mecanico {
public:
    enum { TAM_NOMBRE = 100, TAM_CEDULA = 20, TAM_ESPECIALIDAD = 20, TAM_FECHA = 11 };

    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);

    int         getId() const { return id_; }
    const char* getNombre() const { return nombre_; }
    const char* getCedula() const { return cedula_; }
    const char* getEspecialidad() const { return especialidad_; }
    const char* getFechaIngreso() const { return fechaIngreso_; }
    bool        estaEliminado() const { return eliminado_; }      // true = dado de baja
    time_t      getFechaCreacion() const { return fechaCreacion_; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }

    // (id, cedula, fechaIngreso y fechaCreacion no tienen setter)
    bool setNombre(const char* valor);
    bool setEspecialidad(const char* valor);

    bool estaCompleto() const;
    static int tamanio() { return (int)sizeof(Mecanico); }

private:
    friend class GestorArchivos;
    void inicializarRegistro(int id, time_t ahora);
    void registrarModificacion(time_t ahora);
    void marcarEliminado();

    int    id_;
    char   nombre_[TAM_NOMBRE];
    char   cedula_[TAM_CEDULA];
    char   especialidad_[TAM_ESPECIALIDAD];   // MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL
    char   fechaIngreso_[TAM_FECHA];          // YYYY-MM-DD
    bool   eliminado_;
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(Mecanico) == 176, "Mecanico debe medir 176 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif

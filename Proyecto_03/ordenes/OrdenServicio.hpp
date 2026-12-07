#ifndef ORDEN_SERVICIO_HPP
#define ORDEN_SERVICIO_HPP

#include <ctime>
#include <type_traits>

// Una orden NO contiene sus lineas de detalle (viven en detalles.bin):
// esta clase solo conoce y protege los datos de su propio registro.
class OrdenServicio {
public:
    enum { TAM_FECHA = 11, TAM_ESTADO = 12, TAM_FALLA = 200 };

    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso, const char* descripcionFalla,
                  const char* fechaApertura);        // nace ABIERTA, sin cierre y sin mano de obra

    int         getId() const { return id_; }
    int         getIdVehiculo() const { return idVehiculo_; }
    int         getIdMecanico() const { return idMecanico_; }
    const char* getFechaApertura() const { return fechaApertura_; }
    const char* getFechaCierre() const { return fechaCierre_; }
    const char* getEstado() const { return estado_; }
    const char* getDescripcionFalla() const { return descripcionFalla_; }
    int         getKilometrajeIngreso() const { return kilometrajeIngreso_; }
    float       getManoObra() const { return manoObra_; }
    bool        estaEliminado() const { return eliminado_; }
    time_t      getFechaCreacion() const { return fechaCreacion_; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }

    bool tieneEstado(const char* estado) const;
    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // Transiciones de estado (reglas que dependen solo de este registro).
    // Retornan false (sin cambiar nada) si la transicion no es valida.
    bool cerrar(float manoObra, const char* fechaCierre);   // ABIERTA -> CERRADA, manoObra >= 0
    bool anular();                                          // ABIERTA o CERRADA -> ANULADA

    bool estaCompleto() const;
    static int tamanio() { return (int)sizeof(OrdenServicio); }

private:
    friend class GestorArchivos;
    void inicializarRegistro(int id, time_t ahora);
    void registrarModificacion(time_t ahora);
    void marcarEliminado();

    int    id_;
    int    idVehiculo_;
    int    idMecanico_;
    char   fechaApertura_[TAM_FECHA];
    char   fechaCierre_[TAM_FECHA];       // vacia mientras este ABIERTA
    char   estado_[TAM_ESTADO];           // "ABIERTA", "CERRADA" o "ANULADA"
    char   descripcionFalla_[TAM_FALLA];
    int    kilometrajeIngreso_;
    float  manoObra_;
    bool   eliminado_;                    // las ordenes no se eliminan: siempre false
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(OrdenServicio) == 280, "OrdenServicio debe medir 280 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe poder escribirse byte a byte");

#endif

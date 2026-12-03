#ifndef DETALLE_ORDEN_HPP
#define DETALLE_ORDEN_HPP

#include <ctime>
#include <type_traits>

// Una linea de detalle: un repuesto, su cantidad y el precio historico.
// Es un registro propio de detalles.bin y apunta a su orden por idOrden.
class DetalleOrden {
public:
    DetalleOrden();
    DetalleOrden(int idOrden, int idRepuesto, int cantidad, float precioUnitario);

    int    getId() const { return id_; }
    int    getIdOrden() const { return idOrden_; }
    int    getIdRepuesto() const { return idRepuesto_; }
    int    getCantidad() const { return cantidad_; }
    float  getPrecioUnitario() const { return precioUnitario_; }
    bool   estaEliminado() const { return eliminado_; }
    time_t getFechaCreacion() const { return fechaCreacion_; }
    time_t getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }
    float  getSubtotal() const { return cantidad_ * precioUnitario_; }

    // (id, idOrden, idRepuesto y precioUnitario no tienen setter: el precio es historico)
    bool setCantidad(int valor);              // > 0
    bool acumular(int cantidad);              // suma unidades (cantidad > 0, sin desbordar)

    static bool cantidadValida(int cantidad) { return cantidad > 0; }
    bool estaCompleto() const;
    static int tamanio() { return (int)sizeof(DetalleOrden); }

private:
    friend class GestorArchivos;
    void inicializarRegistro(int id, time_t ahora);
    void registrarModificacion(time_t ahora);
    void marcarEliminado();

    int    id_;
    int    idOrden_;
    int    idRepuesto_;
    int    cantidad_;
    float  precioUnitario_;       // precio AL MOMENTO de agregar la linea
    bool   eliminado_;            // quitar una linea = borrado logico
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(DetalleOrden) == 40, "DetalleOrden debe medir 40 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<DetalleOrden>::value, "DetalleOrden debe poder escribirse byte a byte");

#endif

#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <ctime>
#include <type_traits>

class Repuesto {
public:
    enum { TAM_CODIGO = 20, TAM_NOMBRE = 100, TAM_MARCA = 50 };

    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo);

    int         getId() const { return id_; }
    const char* getCodigo() const { return codigo_; }
    const char* getNombre() const { return nombre_; }
    const char* getMarca() const { return marca_; }
    float       getPrecio() const { return precio_; }
    int         getStock() const { return stock_; }
    int         getStockMinimo() const { return stockMinimo_; }
    bool        estaEliminado() const { return eliminado_; }
    time_t      getFechaCreacion() const { return fechaCreacion_; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion_; }

    // (id, codigo y fechaCreacion no tienen setter)
    bool setNombre(const char* valor);
    bool setMarca(const char* valor);
    bool setPrecio(float valor);              // > 0
    bool setStock(int valor);                 // >= 0
    bool setStockMinimo(int valor);           // >= 0

    // Reglas que dependen solo de este registro
    bool agregarStock(int cantidad);          // cantidad > 0 y sin desbordar
    bool descontarStock(int cantidad);        // cantidad > 0 y stock suficiente
    bool estaEnBajoStock() const { return stock_ <= stockMinimo_; }

    bool estaCompleto() const;
    static int tamanio() { return (int)sizeof(Repuesto); }

private:
    friend class GestorArchivos;
    void inicializarRegistro(int id, time_t ahora);
    void registrarModificacion(time_t ahora);
    void marcarEliminado();

    int    id_;
    char   codigo_[TAM_CODIGO];
    char   nombre_[TAM_NOMBRE];
    char   marca_[TAM_MARCA];
    float  precio_;
    int    stock_;
    int    stockMinimo_;
    bool   eliminado_;
    time_t fechaCreacion_;
    time_t fechaUltimaModificacion_;
};

static_assert(sizeof(Repuesto) == 208, "Repuesto debe medir 208 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe poder escribirse byte a byte");

#endif

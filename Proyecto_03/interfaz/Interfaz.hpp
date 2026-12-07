#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include <string>

#include "../mecanicos/Mecanico.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Resultado.hpp"
#include "../vehiculos/Vehiculo.hpp"

// Menus, lectura de datos del usuario y presentacion de resultados.
// NO abre archivos ni modifica registros: delega en los modulos de operaciones.
class Interfaz {
public:
    Interfaz();
    int ejecutar();                                     // ciclo principal; retorna el codigo de salida
    static void mostrarErrorArchivo(const char* archivo);

private:
    enum TipoDato { DATO_TEXTO, DATO_PLACA, DATO_CEDULA, DATO_ESPECIALIDAD, DATO_FECHA, DATO_CODIGO };
    enum { ANCHO_MENU = 45, ANCHO_CAJA = 64, MAX_OPCIONES_MENU = 16 };

    struct OpcionMenu {
        const char* texto;     // texto SIN numero
        int         codigo;    // identificador fijo de la accion
        bool        visible;   // false = no se dibuja ni se puede elegir
    };

    bool entradaTerminada_;

    // ---- InterfazBase.cpp: lectura de datos y utilidades de dibujo ----
    static void recortar(std::string& t);
    static bool esCancelar(const std::string& t);
    bool leerLinea(const char* mensaje, std::string& linea);
    bool pedirDato(const char* mensaje, char* destino, int tam, TipoDato tipo);
    bool pedirEntero(const char* mensaje, int* valor, int minimo, int maximo);
    bool pedirDecimal(const char* mensaje, float* valor, bool estricto);
    bool pedirConfirmacion(const char* mensaje);
    int  pedirOpcion(const char* mensaje, int maxOpcion);
    void limpiarPantalla();
    void pausar();
    static const char* textoResultado(Resultado r);
    static bool verificarHay(int cantidad, const char* faltante, const char* sugerencia);
    static int noNegativo(int n) { return n < 0 ? 0 : n; }
    static void repetir(const char* simbolo, int veces);
    static void imprimirPad(const char* texto, int ancho, bool derecha);
    static void imprimirBorde(const char* izq, const char* medio, const char* der, const int* anchos, int n);
    static void imprimirFila(const char* const* celdas, const int* anchos, const bool* derecha, int n);
    static void imprimirCajaMenu(const char* titulo, const char* subtitulo, const char* const* opciones, int n);
    static void imprimirLineaCaja(const char* texto);
    int  elegirOpcionMenu(const char* titulo, const char* subtitulo, const OpcionMenu ops[], int n,
                          const char* textoVolver);
    static bool hayVehiculos();
    static bool hayMecanicosActivos();
    static bool hayMecanicosTotales();
    static bool hayRepuestos();
    static bool hayOrdenes();
    static bool hayOrdenesAbiertas();
    static bool hayOrdenesCerradas();
    static bool hayOrdenesAnulables();
    static bool puedeAbrirOrden();
    static bool puedeAgregarRepuesto();

    // ---- InterfazVehiculos.cpp ----
    static void mostrarVehiculo(const Vehiculo& v);
    static void mostrarTablaVehiculos(const Vehiculo lista[], int cantidad);
    void mostrarVehiculosPaginados(const char* texto);
    bool pedirPlacaNueva(char* destino, int tam);
    void menuRegistrarVehiculo();
    void menuBuscarVehiculo();
    void menuActualizarVehiculo();
    void menuEliminarVehiculo();
    void menuListarVehiculos();
    void submenuVehiculos();

    // ---- InterfazMecanicos.cpp ----
    static void mostrarMecanico(const Mecanico& m);
    static void mostrarTablaMecanicos(const Mecanico lista[], int cantidad);
    void mostrarMecanicosPaginados();
    void menuRegistrarMecanico();
    void menuBuscarMecanico();
    void menuListarMecanicos();
    void menuDarBajaMecanico();
    void submenuMecanicos();

    // ---- InterfazRepuestos.cpp ----
    static void mostrarRepuesto(const Repuesto& r);
    static void mostrarTablaRepuestos(const Repuesto lista[], int cantidad);
    void mostrarRepuestosPaginados(const char* texto);
    void menuRegistrarRepuesto();
    void menuBuscarRepuesto();
    void menuEntradaMercancia();
    void menuCambiarPrecio();
    void menuEliminarRepuesto();
    void menuListarRepuestos();
    void submenuInventario();

    // ---- InterfazOrdenes.cpp ----
    static void mostrarOrden(const OrdenServicio& o);
    static void mostrarTablaOrdenes(const OrdenServicio lista[], int cantidad);
    void mostrarOrdenesPaginadas(const char* estado, int idVehiculo);
    bool pedirOrden(OrdenServicio* o);
    void menuAbrirOrden();
    void menuAgregarRepuestoAOrden();
    void menuQuitarRepuestoDeOrden();
    void menuCerrarOrden();
    void menuAnularOrden();
    void menuVerDetalleOrden();
    void menuListarOrdenes();
    void submenuOrdenes();

    // ---- InterfazSistema.cpp: reportes, mantenimiento, menu principal, primer arranque ----
    void menuReporteHistorialVehiculo();
    void menuReporteRepuestosMasUsados();
    void menuReporteFacturacionMecanicos();
    void submenuReportes();
    void menuVerificarIntegridad();
    void menuCrearBackup();
    void submenuMantenimiento();
    void menuPrincipal(const char* nombreTaller);
    bool pedirDatosTaller();
};

#endif

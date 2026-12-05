#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include <ctime>
#include <fstream>
#include <type_traits>

#include "ResArchivo.hpp"

// Header de todo archivo de entidades (16 bytes, igual que en el Proyecto 2)
struct ArchivoHeader {
    int cantidadRegistros;   // total historico (incluye eliminados logicamente)
    int proximoID;           // siguiente ID a asignar
    int registrosActivos;    // registros con eliminado == false
    int version;             // version del formato (inicia en 1)
};
static_assert(sizeof(ArchivoHeader) == 16, "ArchivoHeader debe medir 16 bytes (formato del Proyecto 2)");
static_assert(std::is_trivially_copyable<ArchivoHeader>::value, "ArchivoHeader debe poder escribirse byte a byte");

// ---------------------------------------------------------------------------
// GestorArchivos: lee y escribe headers y registros. NO conoce reglas de
// negocio ni usa cin/cout. Cada operacion se escribe UNA vez para cualquier T.
//
// Interfaz minima que debe ofrecer todo T (ver README_V3, seccion 5):
//   publicos : int getId() const;  bool estaEliminado() const;  static int tamanio();
//   privados (el gestor es 'friend'):
//              void inicializarRegistro(int id, time_t ahora);
//              void registrarModificacion(time_t ahora);
//              void marcarEliminado();
// ---------------------------------------------------------------------------
class GestorArchivos {
public:
    GestorArchivos() = delete;

    // ---- header (cualquier archivo de entidades; no necesitan template) ----
    static bool inicializar(const char* ruta);                          // crea el archivo si no existe
    static bool leerHeader(const char* ruta, ArchivoHeader& h);
    static bool escribirHeader(const char* ruta, const ArchivoHeader& h);
    static int  totalRegistros(const char* ruta);                       // -1 si fallo
    static int  contarActivos(const char* ruta);                        // -1 si fallo

    // ---- ubicacion por calculo: UNA sola vez para todos los tipos ----
    template <class T>
    static long calcularPosicion(int id) {
        return (long)sizeof(ArchivoHeader) + (long)(id - 1) * T::tamanio();
    }

    // Lee el registro numero 'numero' SIN consultar el header (para la verificacion de integridad)
    template <class T>
    static bool leerCrudo(const char* ruta, int numero, T& destino, long* posicion = nullptr) {
        if (numero < 1) return false;
        std::ifstream f(ruta, std::ios::binary);
        if (!f.is_open()) return false;
        long pos = calcularPosicion<T>(numero);
        f.seekg(pos, std::ios::beg);
        f.read(reinterpret_cast<char*>(&destino), T::tamanio());
        if (f.fail()) return false;
        if (posicion != nullptr) *posicion = pos;
        return true;
    }

    // ---- las cinco operaciones de registro ----

    // 1) Leer por ID (activo o eliminado), sin recorrer el archivo
    template <class T>
    static ResArchivo leerPorID(const char* ruta, int id, T& destino, long* posicion = nullptr) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ARCH_ERROR;
        if (id < 1 || id > h.cantidadRegistros) return ARCH_ID_NO_EXISTE;
        return leerCrudo(ruta, id, destino, posicion) ? ARCH_OK : ARCH_ERROR;
    }

    // 2) Guardar nuevo: asigna ID y fechas, escribe al final y DESPUES actualiza el header
    template <class T>
    static ResArchivo guardar(const char* ruta, T& objeto, int* idAsignado = nullptr) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ARCH_ERROR;
        if (h.proximoID != h.cantidadRegistros + 1) return ARCH_ERROR;     // header incoherente
        objeto.inicializarRegistro(h.proximoID, std::time(nullptr));
        std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!f.is_open()) return ARCH_ERROR;
        f.seekp(calcularPosicion<T>(h.proximoID), std::ios::beg);
        f.write(reinterpret_cast<const char*>(&objeto), T::tamanio());
        f.flush();
        if (f.fail()) return ARCH_ERROR;
        f.close();
        h.cantidadRegistros++;
        h.registrosActivos++;
        h.proximoID++;
        if (!escribirHeader(ruta, h)) return ARCH_ERROR;
        if (idAsignado != nullptr) *idAsignado = objeto.getId();
        return ARCH_OK;
    }

    // 3) Sobrescribir en su posicion original
    template <class T>
    static ResArchivo sobrescribir(const char* ruta, T& objeto) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ARCH_ERROR;
        int id = objeto.getId();
        if (id < 1 || id > h.cantidadRegistros) return ARCH_ID_NO_EXISTE;
        objeto.registrarModificacion(std::time(nullptr));
        std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!f.is_open()) return ARCH_ERROR;
        f.seekp(calcularPosicion<T>(id), std::ios::beg);
        f.write(reinterpret_cast<const char*>(&objeto), T::tamanio());
        f.flush();
        return f.fail() ? ARCH_ERROR : ARCH_OK;
    }

    // 4) Marcar como eliminado (borrado logico) y registrosActivos--
    template <class T>
    static ResArchivo marcarEliminado(const char* ruta, int id) {
        T objeto;
        ResArchivo r = leerPorID(ruta, id, objeto);
        if (r != ARCH_OK) return r;
        if (objeto.estaEliminado()) return ARCH_OK;
        objeto.marcarEliminado();
        r = sobrescribir(ruta, objeto);
        if (r != ARCH_OK) return r;
        return restarRegistroActivo(ruta) ? ARCH_OK : ARCH_ERROR;
    }

    // 5) Contar activos: ver contarActivos() (lee el header)

    // Cuantos registros caben realmente segun el tamano del archivo (-1 si no se pudo abrir)
    template <class T>
    static int contarRegistrosReales(const char* ruta) {
        std::ifstream f(ruta, std::ios::binary | std::ios::ate);
        if (!f.is_open()) return -1;
        long t = (long)f.tellg();
        if (t < (long)sizeof(ArchivoHeader)) return -1;
        return (int)((t - (long)sizeof(ArchivoHeader)) / T::tamanio());
    }

    // ---- archivo de un unico registro sin header (taller.bin) ----
    template <class T>
    static bool guardarUnico(const char* ruta, T& objeto) {
        objeto.registrarCreacion(std::time(nullptr));
        std::ofstream f(ruta, std::ios::binary | std::ios::out | std::ios::trunc);
        if (!f.is_open()) return false;
        f.write(reinterpret_cast<const char*>(&objeto), T::tamanio());
        f.flush();
        return !f.fail();
    }

    template <class T>
    static bool leerUnico(const char* ruta, T& destino) {
        std::ifstream f(ruta, std::ios::binary);
        if (!f.is_open()) return false;
        f.read(reinterpret_cast<char*>(&destino), T::tamanio());
        return !f.fail();
    }

private:
    static bool restarRegistroActivo(const char* ruta);
};

// ---------------------------------------------------------------------------
// Recorrido generico: entrega los registros de un archivo uno a uno (activos y
// eliminados, en orden fisico) con un solo registro en memoria.
//     RecorridoArchivo<Vehiculo> it(RUTA_VEHICULOS);
//     Vehiculo v;
//     while (it.siguiente(v)) { ... }
//     if (it.huboError()) ...
// ---------------------------------------------------------------------------
template <class T>
class RecorridoArchivo {
public:
    explicit RecorridoArchivo(const char* ruta) : total_(0), leidos_(0), error_(false) {
        ArchivoHeader h;
        if (!GestorArchivos::leerHeader(ruta, h)) { error_ = true; return; }
        total_ = h.cantidadRegistros;
        archivo_.open(ruta, std::ios::binary);
        if (!archivo_.is_open()) { error_ = true; return; }
        archivo_.seekg((long)sizeof(ArchivoHeader), std::ios::beg);
    }

    bool siguiente(T& destino) {
        if (error_ || leidos_ >= total_) return false;
        archivo_.read(reinterpret_cast<char*>(&destino), T::tamanio());
        if (archivo_.fail()) { error_ = true; return false; }
        leidos_++;
        return true;
    }

    bool huboError() const { return error_; }
    int  total() const { return total_; }

private:
    std::ifstream archivo_;
    int total_;
    int leidos_;
    bool error_;
};

#endif

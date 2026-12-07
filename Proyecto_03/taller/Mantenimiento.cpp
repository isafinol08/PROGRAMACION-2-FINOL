#include "Mantenimiento.hpp"

#include <cstdio>
#include <cstring>
#include <ctime>

#include "../mecanicos/Mecanico.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/SistemaArchivos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "Taller.hpp"

namespace {

struct Contexto { int nVeh, nMec, nRep, nOrd; };

void agregarProblema(ReporteIntegridad& rep, const char* texto) {
    rep.totalProblemas++;
    if (rep.guardados < MAX_PROBLEMAS) {
        Formatos::copiarTexto(rep.mensajes[rep.guardados], texto, 180);
        rep.guardados++;
    }
}

// Revisa el header: lo compara con el tamano real del archivo. false si no se pudo leer.
template <class T>
bool revisarEncabezado(ReporteIntegridad& rep, const char* ruta, ArchivoHeader& h, int* reales) {
    char texto[180];
    const char* nombre = SistemaArchivos::nombreBase(ruta);
    *reales = 0;
    long t = SistemaArchivos::tamano(ruta);
    if (t < 0) {
        snprintf(texto, sizeof(texto), "ROTO: No se pudo abrir %s", nombre);
        agregarProblema(rep, texto);
        return false;
    }
    if (t < (long)sizeof(ArchivoHeader) || !GestorArchivos::leerHeader(ruta, h)) {
        snprintf(texto, sizeof(texto), "ROTO: No se pudo leer el header de %s", nombre);
        agregarProblema(rep, texto);
        return false;
    }
    long cuerpo = t - (long)sizeof(ArchivoHeader);
    *reales = (int)(cuerpo / T::tamanio());
    if (cuerpo % T::tamanio() != 0) {
        snprintf(texto, sizeof(texto), "ROTO: %s tiene %ld bytes sobrantes (no es multiplo del tamanio del registro)",
                 nombre, cuerpo % T::tamanio());
        agregarProblema(rep, texto);
    }
    if (h.cantidadRegistros != *reales) {
        snprintf(texto, sizeof(texto), "ROTO: Header de %s indica %d registros; el archivo contiene %d",
                 nombre, h.cantidadRegistros, *reales);
        agregarProblema(rep, texto);
    }
    if (h.proximoID != h.cantidadRegistros + 1) {
        snprintf(texto, sizeof(texto), "ROTO: Header de %s tiene proximoID %d y se esperaba %d",
                 nombre, h.proximoID, h.cantidadRegistros + 1);
        agregarProblema(rep, texto);
    }
    return true;
}

// Revisa un archivo de entidades completo. 'extra' aplica las reglas propias de cada entidad.
// Retorna cuantos registros tiene realmente.
template <class T>
int revisarArchivo(ReporteIntegridad& rep, const char* ruta, const Contexto& ctx,
                   void (*extra)(ReporteIntegridad&, const T&, const Contexto&)) {
    ArchivoHeader h;
    int reales;
    if (!revisarEncabezado<T>(rep, ruta, h, &reales)) return 0;
    const char* nombre = SistemaArchivos::nombreBase(ruta);
    char texto[180];
    int activos = 0;
    T reg;
    for (int i = 1; i <= reales; i++) {
        if (!GestorArchivos::leerCrudo(ruta, i, reg)) {
            snprintf(texto, sizeof(texto), "ROTO: No se pudo leer el registro %d de %s", i, nombre);
            agregarProblema(rep, texto);
            continue;
        }
        if (reg.getId() != i) {
            snprintf(texto, sizeof(texto), "ROTO: El registro %d de %s tiene ID %d (deberia ser %d)",
                     i, nombre, reg.getId(), i);
            agregarProblema(rep, texto);
        }
        if (extra != nullptr) extra(rep, reg, ctx);
        if (!reg.estaEliminado()) activos++;
    }
    if (h.registrosActivos != activos) {
        snprintf(texto, sizeof(texto), "ROTO: Header de %s indica %d registros activos; se contaron %d",
                 nombre, h.registrosActivos, activos);
        agregarProblema(rep, texto);
    }
    return reales;
}

void extraRepuesto(ReporteIntegridad& rep, const Repuesto& r, const Contexto&) {
    if (r.getStock() < 0) {
        char texto[180];
        snprintf(texto, sizeof(texto), "ROTO: Repuesto %s (ID %d) tiene stock negativo (%d)",
                 r.getCodigo(), r.getId(), r.getStock());
        agregarProblema(rep, texto);
    }
}

void extraOrden(ReporteIntegridad& rep, const OrdenServicio& o, const Contexto& ctx) {
    char texto[180];
    bool abierta = o.estaAbierta();
    if (!abierta && !o.estaCerrada() && !o.estaAnulada()) {
        snprintf(texto, sizeof(texto), "ROTO: Orden #%d tiene un estado desconocido '%s'", o.getId(), o.getEstado());
        agregarProblema(rep, texto);
    }
    // vehiculo
    if (o.getIdVehiculo() < 1 || o.getIdVehiculo() > ctx.nVeh) {
        snprintf(texto, sizeof(texto), "ROTO: Orden #%d apunta al vehiculo ID %d (no existe en vehiculos.bin)",
                 o.getId(), o.getIdVehiculo());
        agregarProblema(rep, texto);
    } else {
        Vehiculo v;
        if (GestorArchivos::leerCrudo(RUTA_VEHICULOS, o.getIdVehiculo(), v)) {
            if (v.estaEliminado()) {
                snprintf(texto, sizeof(texto), "ROTO: Orden #%d (%s) apunta al vehiculo ID %d, que esta eliminado",
                         o.getId(), o.getEstado(), o.getIdVehiculo());
                agregarProblema(rep, texto);
            }
            if (o.getKilometrajeIngreso() > v.getKilometraje()) {
                snprintf(texto, sizeof(texto), "ROTO: Orden #%d tiene km de ingreso %d, mayor al km del vehiculo ID %d (%d)",
                         o.getId(), o.getKilometrajeIngreso(), v.getId(), v.getKilometraje());
                agregarProblema(rep, texto);
            }
        }
    }
    // mecanico (en ordenes CERRADAS o ANULADAS un mecanico de baja es valido)
    if (o.getIdMecanico() < 1 || o.getIdMecanico() > ctx.nMec) {
        snprintf(texto, sizeof(texto), "ROTO: Orden #%d apunta al mecanico ID %d (no existe en mecanicos.bin)",
                 o.getId(), o.getIdMecanico());
        agregarProblema(rep, texto);
    } else if (abierta) {
        Mecanico m;
        if (GestorArchivos::leerCrudo(RUTA_MECANICOS, o.getIdMecanico(), m) && m.estaEliminado()) {
            snprintf(texto, sizeof(texto), "ROTO: Orden #%d esta ABIERTA y su mecanico ID %d esta dado de baja",
                     o.getId(), o.getIdMecanico());
            agregarProblema(rep, texto);
        }
    }
}

void extraDetalle(ReporteIntegridad& rep, const DetalleOrden& d, const Contexto& ctx) {
    char texto[180];
    if (d.getIdRepuesto() < 1 || d.getIdRepuesto() > ctx.nRep) {
        snprintf(texto, sizeof(texto), "ROTO: Linea %d (orden #%d) apunta al repuesto ID %d (no existe en repuestos.bin)",
                 d.getId(), d.getIdOrden(), d.getIdRepuesto());
        agregarProblema(rep, texto);
    }
    if (d.getIdOrden() < 1 || d.getIdOrden() > ctx.nOrd) {
        snprintf(texto, sizeof(texto), "ROTO: Linea %d apunta a la orden #%d (no existe en ordenes.bin)",
                 d.getId(), d.getIdOrden());
        agregarProblema(rep, texto);
    }
    if (!d.estaEliminado() && d.getCantidad() <= 0) {
        snprintf(texto, sizeof(texto), "ROTO: Linea %d (orden #%d) tiene cantidad %d",
                 d.getId(), d.getIdOrden(), d.getCantidad());
        agregarProblema(rep, texto);
    }
}

}  // namespace

Resultado Mantenimiento::verificarIntegridad(ReporteIntegridad& rep) {
    std::memset(&rep, 0, sizeof(ReporteIntegridad));
    char texto[180];

    // taller.bin: un unico registro, sin header
    if (!SistemaArchivos::existe(RUTA_TALLER)) {
        agregarProblema(rep, "ROTO: No existe taller.bin");
    } else if (SistemaArchivos::tamano(RUTA_TALLER) != (long)Taller::tamanio()) {
        snprintf(texto, sizeof(texto), "ROTO: taller.bin mide %ld bytes y se esperaban %d",
                 SistemaArchivos::tamano(RUTA_TALLER), Taller::tamanio());
        agregarProblema(rep, texto);
    }

    Contexto ctx = {0, 0, 0, 0};
    ctx.nVeh = revisarArchivo<Vehiculo>(rep, RUTA_VEHICULOS, ctx, nullptr);
    ctx.nMec = revisarArchivo<Mecanico>(rep, RUTA_MECANICOS, ctx, nullptr);
    ctx.nRep = revisarArchivo<Repuesto>(rep, RUTA_REPUESTOS, ctx, extraRepuesto);
    ctx.nOrd = revisarArchivo<OrdenServicio>(rep, RUTA_ORDENES, ctx, extraOrden);
    int nDet = revisarArchivo<DetalleOrden>(rep, RUTA_DETALLES, ctx, extraDetalle);

    rep.vehiculos = ctx.nVeh;
    rep.mecanicos = ctx.nMec;
    rep.repuestos = ctx.nRep;
    rep.ordenes = ctx.nOrd;
    rep.detalles = nDet;
    return RES_OK;
}

Resultado Mantenimiento::crearBackup(char* rutaDestino, int tam) {
    time_t ahora = time(nullptr);
    tm* t = localtime(&ahora);
    char nombre[100];
    snprintf(nombre, sizeof(nombre), "backup_%04d-%02d-%02d_%02d-%02d",
             t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min);
    int c = SistemaArchivos::crearCarpeta(nombre);
    if (c == 1) {                                    // ya hay un respaldo en este minuto: agregar segundos
        snprintf(nombre, sizeof(nombre), "backup_%04d-%02d-%02d_%02d-%02d-%02d",
                 t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
        c = SistemaArchivos::crearCarpeta(nombre);
    }
    if (c != 0) return RES_ERROR_ARCHIVO;

    const char* rutas[] = {RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES, RUTA_DETALLES};
    for (int i = 0; i < 6; i++) {
        char destino[300];
        snprintf(destino, sizeof(destino), "%s/%s", nombre, SistemaArchivos::nombreBase(rutas[i]));
        if (!SistemaArchivos::copiar(rutas[i], destino)) return RES_ERROR_ARCHIVO;
    }
    Formatos::copiarTexto(rutaDestino, nombre, tam);
    return RES_OK;
}

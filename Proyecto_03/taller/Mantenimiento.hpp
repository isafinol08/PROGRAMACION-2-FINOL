#ifndef MANTENIMIENTO_HPP
#define MANTENIMIENTO_HPP

#include "../utilidades/Constantes.hpp"
#include "../utilidades/Resultado.hpp"

// La logica no imprime: llena este reporte y la interfaz lo dibuja
struct ReporteIntegridad {
    int vehiculos, mecanicos, repuestos, ordenes, detalles;
    int totalProblemas;                 // todos los problemas encontrados
    int guardados;                      // cuantos mensajes caben en 'mensajes'
    char mensajes[MAX_PROBLEMAS][180];
};

class Mantenimiento {
public:
    Mantenimiento() = delete;

    // Recorre todos los archivos (un registro a la vez) y anota todo lo que este fuera de lugar
    static Resultado verificarIntegridad(ReporteIntegridad& rep);
    // Crea backup_YYYY-MM-DD_HH-MM y copia byte a byte los 6 .bin. La ruta queda en rutaDestino.
    static Resultado crearBackup(char* rutaDestino, int tam);
};

#endif

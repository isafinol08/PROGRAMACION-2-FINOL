#ifndef SISTEMA_ARCHIVOS_HPP
#define SISTEMA_ARCHIVOS_HPP

// Operaciones generales del sistema de archivos (no conocen entidades).
class SistemaArchivos {
public:
    SistemaArchivos() = delete;
    static bool existe(const char* ruta);
    static int crearCarpeta(const char* ruta);          // 0 = creada, 1 = ya existia, -1 = error
    static const char* nombreBase(const char* ruta);    // "datos/a.bin" -> "a.bin"
    static long tamano(const char* ruta);               // bytes, -1 si no se pudo abrir
    static bool copiar(const char* origen, const char* destino);
};

#endif

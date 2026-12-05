#include "SistemaArchivos.hpp"

#include <cerrno>
#include <fstream>

#ifdef _WIN32
  #include <direct.h>
  #define CREAR_CARPETA(ruta) _mkdir(ruta)
#else
  #include <sys/stat.h>
  #include <sys/types.h>
  #define CREAR_CARPETA(ruta) mkdir(ruta, 0755)
#endif

bool SistemaArchivos::existe(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary);
    return f.is_open();
}

int SistemaArchivos::crearCarpeta(const char* ruta) {
    if (CREAR_CARPETA(ruta) == 0) return 0;
    if (errno == EEXIST) return 1;
    return -1;
}

const char* SistemaArchivos::nombreBase(const char* ruta) {
    const char* base = ruta;
    for (const char* p = ruta; *p != '\0'; p++)
        if (*p == '/' || *p == '\\') base = p + 1;
    return base;
}

long SistemaArchivos::tamano(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary | std::ios::ate);
    if (!f.is_open()) return -1;
    return (long)f.tellg();
}

bool SistemaArchivos::copiar(const char* origen, const char* destino) {
    std::ifstream in(origen, std::ios::binary);
    if (!in.is_open()) return false;
    std::ofstream out(destino, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    char buffer[4096];
    while (in.read(buffer, sizeof(buffer)) || in.gcount() > 0) {
        out.write(buffer, in.gcount());
        if (out.fail()) return false;
    }
    out.flush();
    return !out.fail() && in.eof();
}

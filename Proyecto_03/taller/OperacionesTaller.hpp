#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

#include "../utilidades/Resultado.hpp"
#include "Taller.hpp"

class OperacionesTaller {
public:
    OperacionesTaller() = delete;

    // Crea datos/ y los archivos de entidades que falten. Si falla, *archivoFallido dice cual.
    static Resultado prepararArchivos(const char** archivoFallido);
    static bool existe();
    static Resultado registrar(Taller datos);
    static Resultado obtener(Taller& salida);
};

#endif

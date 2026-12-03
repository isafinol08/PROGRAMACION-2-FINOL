#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <ctime>
#include <string>

// Presentacion consistente de datos. Solo metodos estaticos: no conoce
// entidades ni archivos y no puede instanciarse.
class Formatos {
public:
    Formatos() = delete;

    // Texto
    static void copiarTexto(char* destino, const char* origen, int tam);   // siempre termina en '\0'
    static void aMayusculas(char* texto);
    static bool contieneTexto(const char* texto, const char* sub);         // sin distinguir mayusculas

    // Fechas (destino de 11 bytes)
    static void fechaActual(char* destino);                                // YYYY-MM-DD de hoy
    static void formatearFecha(time_t momento, char* destino);             // time_t -> YYYY-MM-DD ("---" si es 0)

    // Tablas (cuenta caracteres visibles, no bytes UTF-8)
    static int longitudVisible(const char* texto);
    static std::string recortarVisible(const char* texto, int maxVisible);
    static std::string alinear(const char* texto, int ancho, bool derecha);
};

#endif

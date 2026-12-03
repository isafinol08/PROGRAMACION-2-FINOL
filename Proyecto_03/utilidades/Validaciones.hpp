#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

// Verifica el FORMATO de un dato. Solo metodos estaticos: no conoce entidades
// ni archivos y no puede instanciarse (constructor eliminado).
class Validaciones {
public:
    Validaciones() = delete;

    static bool esVacio(const char* texto);                    // nulo, "" o solo espacios
    static bool esTextoValido(const char* texto, int tam);     // no vacio y cabe en 'tam' bytes (con '\0')
    static bool enRango(int valor, int minimo, int maximo);
    static bool esFechaValida(const char* fecha);              // YYYY-MM-DD real
    static bool esPlacaValida(const char* placa);              // 6 o 7 alfanumericos
    static bool esCedulaValida(const char* cedula);            // digitos, prefijo opcional V-, E-, J-
    static bool esEspecialidadValida(const char* especialidad);
};

#endif

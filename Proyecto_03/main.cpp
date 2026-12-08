#include "interfaz/Interfaz.hpp"
#include "taller/OperacionesTaller.hpp"

int main() {
    // 1) Carpeta datos/ y archivos de entidades (solo se crean los que faltan:
    //    lo que ya existe NO se toca, asi los .bin del Proyecto 2 se abren sin conversion)
    const char* fallido;
    if (OperacionesTaller::prepararArchivos(&fallido) != RES_OK) {
        Interfaz::mostrarErrorArchivo(fallido);
        return 1;
    }
    // 2) Todo lo demas es de la Interfaz
    Interfaz interfaz;
    return interfaz.ejecutar();
}

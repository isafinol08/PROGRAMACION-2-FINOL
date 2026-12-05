#include "GestorArchivos.hpp"

#include "SistemaArchivos.hpp"

bool GestorArchivos::inicializar(const char* ruta) {
    if (SistemaArchivos::existe(ruta)) {
        std::ifstream f(ruta, std::ios::binary);
        ArchivoHeader h;
        f.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
        return !f.fail();                       // existe y tiene un header completo
    }
    ArchivoHeader h;
    h.cantidadRegistros = 0;
    h.proximoID = 1;
    h.registrosActivos = 0;
    h.version = 1;
    std::ofstream f(ruta, std::ios::binary | std::ios::out);
    if (!f.is_open()) return false;
    f.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    f.flush();
    return !f.fail();
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& h) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) return false;
    f.seekg(0, std::ios::beg);
    f.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    return !f.fail();
}

// Se abre con in|out para NO borrar el contenido del archivo
bool GestorArchivos::escribirHeader(const char* ruta, const ArchivoHeader& h) {
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) return false;
    f.seekp(0, std::ios::beg);
    f.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    f.flush();
    return !f.fail();
}

int GestorArchivos::totalRegistros(const char* ruta) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return -1;
    return h.cantidadRegistros;
}

int GestorArchivos::contarActivos(const char* ruta) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return -1;
    return h.registrosActivos;
}

bool GestorArchivos::restarRegistroActivo(const char* ruta) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return false;
    if (h.registrosActivos > 0) h.registrosActivos--;
    return escribirHeader(ruta, h);
}

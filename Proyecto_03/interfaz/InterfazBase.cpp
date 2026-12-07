#include "Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <iostream>

#ifdef _WIN32
  #include <io.h>
  #define ES_TERMINAL() _isatty(0)
#else
  #include <unistd.h>
  #define ES_TERMINAL() isatty(0)
#endif

#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"

using namespace std;

Interfaz::Interfaz() : entradaTerminada_(false) {}

void Interfaz::mostrarErrorArchivo(const char* archivo) {
    cout << "ERROR: No se pudo preparar el archivo '" << archivo << "'. Revise los permisos de la carpeta.\n";
}

// --------------------------------------------------------------------
//  Lectura de datos del usuario
// --------------------------------------------------------------------
void Interfaz::recortar(string& t) {
    size_t ini = 0;
    while (ini < t.size() && isspace((unsigned char)t[ini])) ini++;
    size_t fin = t.size();
    while (fin > ini && isspace((unsigned char)t[fin - 1])) fin--;
    t = t.substr(ini, fin - ini);
}

bool Interfaz::esCancelar(const string& t) {
    if (t.size() != 8) return false;
    string u = t;
    for (size_t i = 0; i < u.size(); i++) u[i] = (char)toupper((unsigned char)u[i]);
    return u == "CANCELAR";
}

// Cuando la entrada viene de un archivo la linea leida se muestra en pantalla
// y las lineas que empiezan con '#' son comentarios del archivo de pruebas.
bool Interfaz::leerLinea(const char* mensaje, string& linea) {
    if (ES_TERMINAL()) {
        cout << mensaje;
        if (!getline(cin, linea)) { entradaTerminada_ = true; return false; }
        recortar(linea);
        return true;
    }
    bool primerComentario = true;
    while (true) {
        if (!getline(cin, linea)) {
            cout << "\n[Fin de la entrada]\n";
            entradaTerminada_ = true;
            return false;
        }
        recortar(linea);
        if (!linea.empty() && linea[0] == '#') {
            if (primerComentario) cout << "\n";
            cout << linea << "\n";
            primerComentario = false;
            continue;
        }
        break;
    }
    cout << mensaje << linea << "\n";
    return true;
}

bool Interfaz::pedirDato(const char* mensaje, char* destino, int tam, TipoDato tipo) {
    string linea;
    while (true) {
        if (!leerLinea(mensaje, linea)) return false;
        if (esCancelar(linea)) return false;
        if (linea.empty()) {
            cout << "ERROR: Este dato no puede estar vacio.\n";
            continue;
        }
        if ((int)linea.size() >= tam) {
            cout << "ERROR: Maximo " << (tam - 1) << " caracteres.\n";
            continue;
        }
        Formatos::copiarTexto(destino, linea.c_str(), tam);
        if (tipo == DATO_PLACA || tipo == DATO_CEDULA || tipo == DATO_ESPECIALIDAD || tipo == DATO_CODIGO)
            Formatos::aMayusculas(destino);

        if (tipo == DATO_PLACA && !Validaciones::esPlacaValida(destino)) {
            cout << "ERROR: La placa '" << destino << "' no es valida (6 o 7 caracteres alfanumericos).\n";
            continue;
        }
        if (tipo == DATO_CEDULA && !Validaciones::esCedulaValida(destino)) {
            cout << "ERROR: La cedula '" << destino << "' no es valida (solo digitos, prefijo opcional V-, E- o J-).\n";
            continue;
        }
        if (tipo == DATO_ESPECIALIDAD && !Validaciones::esEspecialidadValida(destino)) {
            cout << "ERROR: La especialidad '" << destino
                 << "' no es valida. Use MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION o GENERAL.\n";
            continue;
        }
        if (tipo == DATO_FECHA && !Validaciones::esFechaValida(destino)) {
            cout << "ERROR: La fecha '" << destino << "' no es valida. Use el formato YYYY-MM-DD.\n";
            continue;
        }
        return true;
    }
}

bool Interfaz::pedirEntero(const char* mensaje, int* valor, int minimo, int maximo) {
    string linea;
    while (true) {
        if (!leerLinea(mensaje, linea)) return false;
        if (esCancelar(linea)) return false;

        char* fin;
        long long n = strtoll(linea.c_str(), &fin, 10);
        if (linea.empty() || *fin != '\0') {
            cout << "ERROR: '" << linea << "' no es un numero entero valido.\n";
            continue;
        }
        if (n < minimo || n > maximo) {
            if (maximo == INT_MAX) cout << "ERROR: El valor debe ser mayor o igual a " << minimo << ".\n";
            else cout << "ERROR: El valor debe estar entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        *valor = (int)n;
        return true;
    }
}

bool Interfaz::pedirDecimal(const char* mensaje, float* valor, bool estricto) {
    string linea;
    while (true) {
        if (!leerLinea(mensaje, linea)) return false;
        if (esCancelar(linea)) return false;

        string texto = linea;
        for (size_t i = 0; i < texto.size(); i++)
            if (texto[i] == ',') texto[i] = '.';
        char* fin;
        double n = strtod(texto.c_str(), &fin);
        if (texto.empty() || *fin != '\0' || n != n) {
            cout << "ERROR: '" << linea << "' no es un numero valido.\n";
            continue;
        }
        if (estricto && n <= 0) { cout << "ERROR: El valor debe ser mayor que 0.\n"; continue; }
        if (!estricto && n < 0) { cout << "ERROR: El valor debe ser mayor o igual a 0.\n"; continue; }
        if (n > 1000000000.0) { cout << "ERROR: El valor es demasiado grande.\n"; continue; }
        *valor = (float)n;
        return true;
    }
}

bool Interfaz::pedirConfirmacion(const char* mensaje) {
    string linea;
    while (true) {
        if (!leerLinea(mensaje, linea)) return false;
        if (linea == "S" || linea == "s") return true;
        if (linea == "N" || linea == "n" || esCancelar(linea)) return false;
        cout << "ERROR: Responda S o N.\n";
    }
}

int Interfaz::pedirOpcion(const char* mensaje, int maxOpcion) {
    string linea;
    while (true) {
        if (!leerLinea(mensaje, linea)) return 0;
        char* fin;
        long n = strtol(linea.c_str(), &fin, 10);
        if (linea.empty() || *fin != '\0') {
            cout << "ERROR: '" << linea << "' no es una opcion valida.\n";
            continue;
        }
        if (n < 0 || n > maxOpcion) {
            cout << "ERROR: Elija una opcion entre 0 y " << maxOpcion << ".\n";
            continue;
        }
        return (int)n;
    }
}

void Interfaz::limpiarPantalla() {
    if (!ES_TERMINAL()) return;
#ifdef _WIN32
    int r = system("cls");
#else
    int r = system("clear");
#endif
    (void)r;
}

void Interfaz::pausar() {
    if (!ES_TERMINAL()) return;
    cout << "\nPresione ENTER para continuar...";
    string descarte;
    if (!getline(cin, descarte)) entradaTerminada_ = true;
}

// --------------------------------------------------------------------
//  Mensajes y verificaciones comunes
// --------------------------------------------------------------------
const char* Interfaz::textoResultado(Resultado r) {
    switch (r) {
        case RES_OK:                             return "Operacion exitosa.";
        case RES_ERROR_ARCHIVO:                  return "No se pudo leer o escribir un archivo de la carpeta datos/.";
        case RES_DATO_INVALIDO:                  return "Datos invalidos.";
        case RES_DUPLICADO:                      return "Ya existe un registro con ese dato unico.";
        case RES_VEHICULO_NO_EXISTE:             return "El vehiculo no existe.";
        case RES_VEHICULO_ELIMINADO:             return "El vehiculo fue eliminado.";
        case RES_MECANICO_NO_EXISTE:             return "El mecanico no existe.";
        case RES_MECANICO_DE_BAJA:               return "El mecanico esta dado de baja.";
        case RES_REPUESTO_NO_EXISTE:             return "El repuesto no existe.";
        case RES_REPUESTO_ELIMINADO:             return "El repuesto fue eliminado.";
        case RES_ORDEN_NO_EXISTE:                return "La orden no existe.";
        case RES_CANTIDAD_INVALIDA:              return "Cantidad invalida.";
        case RES_PRECIO_INVALIDO:                return "Precio invalido (debe ser mayor que 0).";
        case RES_VEHICULO_CON_ORDEN_ABIERTA:     return "El vehiculo ya tiene una orden ABIERTA.";
        case RES_VEHICULO_CON_ORDENES:           return "El vehiculo tiene ordenes registradas.";
        case RES_MECANICO_LLENO:                 return "El mecanico ya tiene el maximo de ordenes abiertas.";
        case RES_MECANICO_CON_ORDENES_ABIERTAS:  return "El mecanico tiene ordenes ABIERTAS.";
        case RES_KM_MENOR:                       return "El kilometraje es menor al registrado del vehiculo.";
        case RES_ORDEN_NO_ABIERTA:               return "La orden no esta ABIERTA y no puede modificarse.";
        case RES_ORDEN_NO_ANULABLE:              return "La orden no puede anularse.";
        case RES_STOCK_INSUFICIENTE:             return "Stock insuficiente.";
        case RES_LINEA_NO_EXISTE:                return "Ese repuesto no esta en la orden.";
        case RES_LIMITE_LINEAS:                  return "La orden alcanzo el maximo de lineas de detalle.";
        case RES_ORDEN_SIN_CONTENIDO:            return "La orden no tiene repuestos ni mano de obra.";
        case RES_REPUESTO_EN_USO:                return "El repuesto aparece en ordenes de servicio.";
    }
    return "Error desconocido.";
}

bool Interfaz::verificarHay(int cantidad, const char* faltante, const char* sugerencia) {
    if (cantidad < 0) {
        cout << "ERROR: No se pudo leer un archivo de la carpeta datos/.\n";
        return false;
    }
    if (cantidad == 0) {
        cout << "ERROR: " << faltante << " " << sugerencia << "\n";
        return false;
    }
    return true;
}

// --------------------------------------------------------------------
//  Dibujo (cajas y tablas)
// --------------------------------------------------------------------
void Interfaz::repetir(const char* simbolo, int veces) {
    for (int i = 0; i < veces; i++) cout << simbolo;
}

void Interfaz::imprimirPad(const char* texto, int ancho, bool derecha) {
    cout << Formatos::alinear(texto, ancho, derecha);
}

void Interfaz::imprimirBorde(const char* izq, const char* medio, const char* der, const int* anchos, int n) {
    cout << izq;
    for (int i = 0; i < n; i++) {
        repetir("-", anchos[i]);
        if (i < n - 1) cout << medio;
    }
    cout << der << "\n";
}

void Interfaz::imprimirFila(const char* const* celdas, const int* anchos, const bool* derecha, int n) {
    for (int i = 0; i < n; i++) {
        cout << "| ";
        imprimirPad(celdas[i], anchos[i] - 2, derecha[i]);
        cout << " ";
    }
    cout << "|\n";
}

void Interfaz::imprimirCajaMenu(const char* titulo, const char* subtitulo, const char* const* opciones, int n) {
    cout << "\n";
    repetir("=", ANCHO_MENU); cout << "\n";
    int izq = (ANCHO_MENU - Formatos::longitudVisible(titulo)) / 2;
    repetir(" ", izq); cout << titulo << "\n";
    if (subtitulo != nullptr) {
        izq = (ANCHO_MENU - Formatos::longitudVisible(subtitulo)) / 2;
        if (izq < 0) izq = 0;
        repetir(" ", izq); cout << subtitulo << "\n";
    }
    repetir("=", ANCHO_MENU); cout << "\n";
    for (int i = 0; i < n; i++) cout << opciones[i] << "\n";
    repetir("=", ANCHO_MENU); cout << "\n";
}

void Interfaz::imprimirLineaCaja(const char* texto) {
    cout << "| "; imprimirPad(texto, ANCHO_CAJA - 2, false); cout << " |\n";
}

// Dibuja el menu con las opciones visibles (renumeradas 1..k) y retorna el CODIGO de la elegida (0 = volver)
int Interfaz::elegirOpcionMenu(const char* titulo, const char* subtitulo, const OpcionMenu ops[], int n,
                               const char* textoVolver) {
    char lineas[MAX_OPCIONES_MENU][80];
    const char* punteros[MAX_OPCIONES_MENU];
    int codigos[MAX_OPCIONES_MENU];
    int visibles = 0;
    for (int i = 0; i < n && visibles < MAX_OPCIONES_MENU - 1; i++) {
        if (!ops[i].visible) continue;
        snprintf(lineas[visibles], sizeof(lineas[visibles]), "%d. %s", visibles + 1, ops[i].texto);
        punteros[visibles] = lineas[visibles];
        codigos[visibles] = ops[i].codigo;
        visibles++;
    }
    snprintf(lineas[visibles], sizeof(lineas[visibles]), "0. %s", textoVolver);
    punteros[visibles] = lineas[visibles];
    imprimirCajaMenu(titulo, subtitulo, punteros, visibles + 1);

    int op = pedirOpcion("Seleccione una opcion: ", visibles);
    if (op == 0) return 0;
    return codigos[op - 1];
}

// Condiciones que deciden si una opcion se muestra (un contador < 0 = error = no se muestra)
bool Interfaz::hayVehiculos()         { return OperacionesVehiculos::contarActivos() > 0; }
bool Interfaz::hayMecanicosActivos()  { return OperacionesMecanicos::contarActivos() > 0; }
bool Interfaz::hayMecanicosTotales()  { return OperacionesMecanicos::contarTotales() > 0; }
bool Interfaz::hayRepuestos()         { return OperacionesRepuestos::contarActivos() > 0; }
bool Interfaz::hayOrdenes()           { return OperacionesOrdenes::contarTotales() > 0; }
bool Interfaz::hayOrdenesAbiertas()   { return OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA) > 0; }
bool Interfaz::hayOrdenesCerradas()   { return OperacionesOrdenes::contarPorEstado(ESTADO_CERRADA) > 0; }
bool Interfaz::hayOrdenesAnulables()  { return hayOrdenesAbiertas() || hayOrdenesCerradas(); }
bool Interfaz::puedeAbrirOrden()      { return hayVehiculos() && hayMecanicosActivos(); }
bool Interfaz::puedeAgregarRepuesto() { return hayOrdenesAbiertas() && hayRepuestos(); }

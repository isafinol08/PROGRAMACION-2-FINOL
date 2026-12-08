#include "Interfaz.hpp"

#include <cstdio>
#include <iostream>
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/Reportes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../taller/Mantenimiento.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../taller/Taller.hpp"
#include "../utilidades/Constantes.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../vehiculos/Vehiculo.hpp"

using namespace std;

// ---------------------------------------------------------------- reportes
void Interfaz::menuReporteHistorialVehiculo() {
    char placa[Vehiculo::TAM_PLACA];
    cout << "\n--- REPORTE 1: HISTORIAL DE VEHICULO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno en Gestion de Vehiculos.")) return;
    if (!pedirDato("Placa del vehiculo: ", placa, sizeof(placa), DATO_PLACA)) { cout << "Operacion cancelada.\n"; return; }
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }

    cout << "\n";
    mostrarVehiculo(v);
    cout << "\nOrdenes del vehiculo:\n";
    mostrarOrdenesPaginadas(nullptr, v.getId());
    float total;
    r = Reportes::facturacionVehiculo(v.getId(), &total);
    if (r == RES_OK) printf("Total facturado en ordenes CERRADAS: %.2f\n", total);
    else cout << "ERROR: " << textoResultado(r) << "\n";
}

void Interfaz::menuReporteRepuestosMasUsados() {
    cout << "\n--- REPORTE 2: REPUESTOS MAS UTILIZADOS (ordenes CERRADAS) ---\n";
    if (!verificarHay(OperacionesOrdenes::contarPorEstado(ESTADO_CERRADA), "No hay ordenes CERRADAS.",
                      "Este reporte solo cuenta repuestos de ordenes cerradas.")) return;

    UsoRepuesto top[TOP_REPUESTOS];
    int cantidad;
    Resultado r = Reportes::repuestosMasUsados(top, &cantidad);
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
    if (cantidad == 0) { cout << "Las ordenes cerradas no tienen repuestos.\n"; return; }

    const int anchos[] = {4, 10, 32, 10};
    const bool der[]   = {true, false, false, true};
    const char* titulos[] = {"#", "Codigo", "Repuesto", "Unidades"};
    imprimirBorde("+", "+", "+", anchos, 4);
    imprimirFila(titulos, anchos, der, 4);
    imprimirBorde("+", "+", "+", anchos, 4);
    for (int i = 0; i < cantidad; i++) {
        Repuesto rep;
        Resultado rr = OperacionesRepuestos::obtenerPorID(top[i].idRepuesto, rep);
        bool hay = (rr == RES_OK || rr == RES_REPUESTO_ELIMINADO);
        char pos[20], unidades[30];
        snprintf(pos, sizeof(pos), "%d", i + 1);
        snprintf(unidades, sizeof(unidades), "%ld", top[i].unidades);
        const char* fila[] = {pos, hay ? rep.getCodigo() : "?", hay ? rep.getNombre() : "(no encontrado)", unidades};
        imprimirFila(fila, anchos, der, 4);
    }
    imprimirBorde("+", "+", "+", anchos, 4);
}

void Interfaz::menuReporteFacturacionMecanicos() {
    cout << "\n--- REPORTE 3: FACTURACION POR MECANICO (ordenes CERRADAS) ---\n";
    if (!verificarHay(OperacionesMecanicos::contarTotales(), "No hay mecanicos registrados.",
                      "Primero registre uno en Gestion de Mecanicos.")) return;

    const int anchos[] = {28, 9, 12, 12};
    const bool der[]   = {false, true, true, true};
    const char* titulos[] = {"Mecanico", "Ordenes", "M. obra", "Repuestos"};
    imprimirBorde("+", "+", "+", anchos, 4);
    imprimirFila(titulos, anchos, der, 4);
    imprimirBorde("+", "+", "+", anchos, 4);

    int saltar = 0;
    while (true) {
        Mecanico pagina[MAX_RESULTADOS];
        int cantidad;
        bool hayMas;
        Resultado r = OperacionesMecanicos::listar(pagina, &cantidad, &hayMas, saltar);
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        for (int i = 0; i < cantidad; i++) {
            int cerradas;
            float manoObra, repuestos;
            Resultado rf = Reportes::facturacionMecanico(pagina[i].getId(), &cerradas, &manoObra, &repuestos);
            if (rf != RES_OK) { cout << "ERROR: " << textoResultado(rf) << "\n"; return; }
            char nombre[150], nOrd[20], mo[30], rp[30];
            snprintf(nombre, sizeof(nombre), "%s%s", pagina[i].getNombre(), pagina[i].estaEliminado() ? " (BAJA)" : "");
            snprintf(nOrd, sizeof(nOrd), "%d", cerradas);
            snprintf(mo, sizeof(mo), "%.2f", manoObra);
            snprintf(rp, sizeof(rp), "%.2f", repuestos);
            const char* fila[] = {nombre, nOrd, mo, rp};
            imprimirFila(fila, anchos, der, 4);
        }
        saltar += cantidad;
        if (!hayMas) break;
    }
    imprimirBorde("+", "+", "+", anchos, 4);
    cout << "(Las ordenes abiertas y anuladas no suman en los totales.)\n";
}

void Interfaz::submenuReportes() {
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        const OpcionMenu opciones[] = {
            {"Historial de un vehiculo",   1, hayVehiculos()},
            {"Repuestos mas utilizados",   2, hayOrdenesCerradas()},
            {"Facturacion por mecanico",   3, hayMecanicosTotales()}
        };
        limpiarPantalla();
        op = elegirOpcionMenu("REPORTES", nullptr, opciones, 3, "Volver al menu principal");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuReporteHistorialVehiculo(); break;
            case 2: menuReporteRepuestosMasUsados(); break;
            case 3: menuReporteFacturacionMecanicos(); break;
        }
        if (op != 0) pausar();
    }
}

// ----------------------------------------------------------- mantenimiento
void Interfaz::menuVerificarIntegridad() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD ---\n";
    static ReporteIntegridad rep;            // es grande: static para no cargar la pila
    Mantenimiento::verificarIntegridad(rep);

    for (int i = 0; i < rep.guardados; i++) cout << rep.mensajes[i] << "\n";
    if (rep.totalProblemas > rep.guardados)
        cout << "(... y " << (rep.totalProblemas - rep.guardados) << " problema(s) mas)\n";
    if (rep.totalProblemas > 0) cout << "\n";

    const int ancho = 55;
    char linea[120];
    cout << "="; repetir("=", ancho); cout << "=\n";
    imprimirPad(" REPORTE DE INTEGRIDAD DEL SISTEMA", ancho + 2, false); cout << "\n";
    cout << "="; repetir("=", ancho); cout << "=\n";
    snprintf(linea, sizeof(linea), " Vehiculos verificados : %d", rep.vehiculos);  cout << linea << "\n";
    snprintf(linea, sizeof(linea), " Mecanicos verificados : %d", rep.mecanicos);  cout << linea << "\n";
    snprintf(linea, sizeof(linea), " Repuestos verificados : %d", rep.repuestos);  cout << linea << "\n";
    snprintf(linea, sizeof(linea), " Ordenes verificadas   : %d", rep.ordenes);    cout << linea << "\n";
    snprintf(linea, sizeof(linea), " Lineas de detalle     : %d", rep.detalles);   cout << linea << "\n\n";
    snprintf(linea, sizeof(linea), " Problemas encontrados : %d", rep.totalProblemas); cout << linea << "\n";
    cout << (rep.totalProblemas == 0 ? " Estado: SISTEMA INTEGRO" : " Estado: SE ENCONTRARON PROBLEMAS") << "\n";
    cout << "="; repetir("=", ancho); cout << "=\n";
}

void Interfaz::menuCrearBackup() {
    cout << "\n--- RESPALDO DE DATOS ---\n";
    if (!pedirConfirmacion("Crear un respaldo de todos los archivos .bin? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }
    char ruta[200];
    Resultado r = Mantenimiento::crearBackup(ruta, sizeof(ruta));
    if (r == RES_OK) cout << "Respaldo creado correctamente en la carpeta: " << ruta << "\n";
    else cout << "ERROR: No se pudo crear el respaldo. " << textoResultado(r) << "\n";
}

void Interfaz::submenuMantenimiento() {
    const char* opciones[] = {"1. Verificar integridad", "2. Crear respaldo (backup)", "0. Volver al menu principal"};
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        limpiarPantalla();
        imprimirCajaMenu("MANTENIMIENTO", nullptr, opciones, 3);
        op = pedirOpcion("Seleccione una opcion: ", 2);
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuVerificarIntegridad(); break;
            case 2: menuCrearBackup(); break;
        }
        if (op != 0) pausar();
    }
}

// ----------------------------------------------------- menu principal y arranque
void Interfaz::menuPrincipal(const char* nombreTaller) {
    char subtitulo[150];
    snprintf(subtitulo, sizeof(subtitulo), "Taller: %s", nombreTaller);

    bool salir = false;
    while (!salir && !entradaTerminada_) {
        bool verOrdenes  = puedeAbrirOrden() || hayOrdenes();
        bool verReportes = hayVehiculos() || hayOrdenesCerradas() || hayMecanicosTotales();
        const OpcionMenu opciones[] = {
            {"Gestion de Vehiculos",    1, true},
            {"Gestion de Mecanicos",    2, true},
            {"Inventario de Repuestos", 3, true},
            {"Ordenes de Servicio",     4, verOrdenes},
            {"Reportes",                5, verReportes},
            {"Mantenimiento",           6, true}
        };
        limpiarPantalla();
        int op = elegirOpcionMenu("SISTEMA DE GESTION DE TALLER", subtitulo, opciones, 6, "Salir");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: submenuVehiculos(); break;
            case 2: submenuMecanicos(); break;
            case 3: submenuInventario(); break;
            case 4: submenuOrdenes(); break;
            case 5: submenuReportes(); break;
            case 6: submenuMantenimiento(); break;
            case 0:
                if (pedirConfirmacion("Seguro que desea salir? Sus datos ya estan guardados en disco (S/N): ")) salir = true;
                break;
        }
    }
}

// Primer arranque: pide los datos del taller y crea taller.bin
bool Interfaz::pedirDatosTaller() {
    char nombre[Taller::TAM_NOMBRE], rif[Taller::TAM_RIF], direccion[Taller::TAM_DIRECCION], telefono[Taller::TAM_TELEFONO];
    cout << "\n--- PRIMER ARRANQUE: DATOS DEL TALLER (escriba CANCELAR para salir) ---\n";
    bool completo =
        pedirDato("Nombre del taller: ", nombre, sizeof(nombre), DATO_TEXTO) &&
        pedirDato("RIF: ", rif, sizeof(rif), DATO_TEXTO) &&
        pedirDato("Direccion: ", direccion, sizeof(direccion), DATO_TEXTO) &&
        pedirDato("Telefono: ", telefono, sizeof(telefono), DATO_TEXTO);
    if (!completo) return false;
    Resultado r = OperacionesTaller::registrar(Taller(nombre, rif, direccion, telefono));
    if (r != RES_OK) {
        cout << "ERROR: No se pudo guardar el taller. " << textoResultado(r) << "\n";
        return false;
    }
    cout << "Datos del taller guardados en " << RUTA_TALLER << ".\n";
    return true;
}

// Primer arranque (si falta taller.bin), menu principal y despedida
int Interfaz::ejecutar() {
    if (!OperacionesTaller::existe()) {
        if (!pedirDatosTaller()) {
            cout << "\nNo se registro el taller. El programa se cierra.\n";
            return 0;
        }
    }
    Taller taller;
    if (OperacionesTaller::obtener(taller) != RES_OK) {
        cout << "ERROR: No se pudo leer '" << RUTA_TALLER << "'.\n";
        return 1;
    }
    menuPrincipal(taller.getNombre());

    cout << "\nHasta pronto.\n";
    return 0;
}
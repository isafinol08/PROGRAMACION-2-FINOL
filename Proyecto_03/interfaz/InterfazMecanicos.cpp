#include "Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <iostream>
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../utilidades/Constantes.hpp"
#include "../mecanicos/Mecanico.hpp"

using namespace std;

void Interfaz::mostrarMecanico(const Mecanico& m) {
    cout << "  Mecanico      : " << m.getNombre() << "  (ID " << m.getId() << ")" << (m.estaEliminado() ? "  ** DADO DE BAJA **" : "") << "\n";
    cout << "  Cedula        : " << m.getCedula() << "\n";
    cout << "  Especialidad  : " << m.getEspecialidad() << "\n";
    cout << "  Fecha ingreso : " << m.getFechaIngreso() << "\n";
    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(m.getId());
    cout << "  Ordenes abiertas: " << noNegativo(abiertas) << "\n";
}

void Interfaz::mostrarTablaMecanicos(const Mecanico lista[], int cantidad) {
    const int anchos[] = {4, 24, 14, 16, 12, 10, 8};
    const bool der[]   = {true, false, false, false, false, true, false};
    const char* titulos[] = {"ID", "Nombre", "Cedula", "Especialidad", "Ingreso", "Abiertas", "Estado"};

    imprimirBorde("+", "+", "+", anchos, 7);
    imprimirFila(titulos, anchos, der, 7);
    imprimirBorde("+", "+", "+", anchos, 7);
    for (int i = 0; i < cantidad; i++) {
        const Mecanico& m = lista[i];
        char id[20], abiertas[20];
        snprintf(id, sizeof(id), "%d", m.getId());
        snprintf(abiertas, sizeof(abiertas), "%d", noNegativo(OperacionesOrdenes::contarAbiertasDeMecanico(m.getId())));
        const char* fila[] = {id, m.getNombre(), m.getCedula(), m.getEspecialidad(), m.getFechaIngreso(), abiertas,
                              m.estaEliminado() ? "BAJA" : "ACTIVO"};
        imprimirFila(fila, anchos, der, 7);
    }
    imprimirBorde("+", "+", "+", anchos, 7);
}

void Interfaz::mostrarMecanicosPaginados() {
    int saltar = 0;
    while (true) {
        Mecanico pagina[MAX_RESULTADOS];
        int cantidad;
        bool hayMas;
        Resultado r = OperacionesMecanicos::listar(pagina, &cantidad, &hayMas, saltar);
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        if (cantidad == 0) {
            if (saltar == 0) cout << "No hay mecanicos registrados.\n";
            return;
        }
        mostrarTablaMecanicos(pagina, cantidad);
        saltar += cantidad;
        if (!hayMas) { cout << "Total de mecanicos mostrados: " << saltar << "\n"; return; }
        cout << "Se muestran " << saltar << " mecanicos; HAY MAS resultados.\n";
        if (!pedirConfirmacion("Ver los siguientes? (S/N): ")) return;
    }
}

void Interfaz::menuRegistrarMecanico() {
    char nombre[Mecanico::TAM_NOMBRE], cedula[Mecanico::TAM_CEDULA];
    char especialidad[Mecanico::TAM_ESPECIALIDAD], fecha[Mecanico::TAM_FECHA];
    cout << "\n--- REGISTRAR MECANICO (escriba CANCELAR para abortar) ---\n";

    bool completo = pedirDato("Nombre completo: ", nombre, sizeof(nombre), DATO_TEXTO);
    while (completo) {                      // la cedula debe ser unica: si ya existe, se vuelve a pedir
        completo = pedirDato("Cedula: ", cedula, sizeof(cedula), DATO_CEDULA);
        if (!completo) break;
        Mecanico existente;
        Resultado r = OperacionesMecanicos::obtenerPorCedula(cedula, existente);
        if (r == RES_MECANICO_NO_EXISTE) break;
        if (r == RES_OK) {
            cout << "ERROR: La cedula '" << cedula << "' ya pertenece al mecanico '" << existente.getNombre() << "'"
                 << (existente.estaEliminado() ? " (dado de baja)" : "") << ".\n";
            continue;
        }
        cout << "ERROR: " << textoResultado(r) << "\n";
        completo = false;
    }
    completo = completo &&
        pedirDato("Especialidad (MOTOR/FRENOS/ELECTRICIDAD/SUSPENSION/GENERAL): ", especialidad, sizeof(especialidad), DATO_ESPECIALIDAD) &&
        pedirDato("Fecha de ingreso (YYYY-MM-DD): ", fecha, sizeof(fecha), DATO_FECHA);

    if (!completo) {
        cout << "Registro cancelado. No se creo ningun mecanico.\n";
        return;
    }
    Mecanico nuevo(nombre, cedula, especialidad, fecha);
    cout << "\nDatos a guardar: " << nuevo.getNombre() << " | Cedula " << nuevo.getCedula() << " | "
         << nuevo.getEspecialidad() << " | Ingreso " << nuevo.getFechaIngreso() << "\n";
    if (!pedirConfirmacion("Guardar este mecanico? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun mecanico.\n";
        return;
    }
    int id = 0;
    Resultado r = OperacionesMecanicos::registrar(nuevo, &id);
    if (r == RES_OK) cout << "Mecanico '" << nuevo.getNombre() << "' registrado correctamente (ID " << id << ").\n";
    else if (r == RES_DUPLICADO) cout << "ERROR: La cedula '" << nuevo.getCedula() << "' ya esta registrada.\n";
    else cout << "ERROR: No se pudo registrar al mecanico '" << nuevo.getNombre() << "'. " << textoResultado(r) << "\n";
}

void Interfaz::menuBuscarMecanico() {
    int id;
    cout << "\n--- BUSCAR MECANICO POR ID ---\n";
    if (!verificarHay(OperacionesMecanicos::contarTotales(), "No hay mecanicos registrados.",
                      "Primero registre uno con la opcion 1.")) return;
    if (!pedirEntero("ID del mecanico: ", &id, 1, INT_MAX)) { cout << "Busqueda cancelada.\n"; return; }
    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == RES_OK || r == RES_MECANICO_DE_BAJA) mostrarMecanico(m);
    else if (r == RES_MECANICO_NO_EXISTE) cout << "ERROR: No existe un mecanico con ID " << id << ".\n";
    else cout << "ERROR: " << textoResultado(r) << "\n";
}

void Interfaz::menuListarMecanicos() {
    cout << "\n--- LISTA DE MECANICOS (activos y dados de baja) ---\n";
    if (!verificarHay(OperacionesMecanicos::contarTotales(), "No hay mecanicos registrados.",
                      "Primero registre uno con la opcion 1.")) return;
    mostrarMecanicosPaginados();
}

void Interfaz::menuDarBajaMecanico() {
    int id;
    cout << "\n--- DAR DE BAJA MECANICO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesMecanicos::contarActivos(), "No hay mecanicos activos.",
                      "Primero registre uno con la opcion 1.")) return;

    mostrarMecanicosPaginados();
    if (!pedirEntero("ID del mecanico a dar de baja: ", &id, 1, INT_MAX)) { cout << "Operacion cancelada.\n"; return; }
    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == RES_MECANICO_NO_EXISTE) { cout << "ERROR: No existe un mecanico con ID " << id << ".\n"; return; }
    if (r == RES_MECANICO_DE_BAJA) { cout << "ERROR: El mecanico '" << m.getNombre() << "' ya esta dado de baja.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }

    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(id);
    if (abiertas > 0) {
        cout << "ERROR: El mecanico '" << m.getNombre() << "' tiene " << abiertas
             << (abiertas == 1 ? " orden ABIERTA" : " ordenes ABIERTAS") << " y no puede darse de baja. Cierrelas o anulelas primero.\n";
        return;
    }
    mostrarMecanico(m);
    cout << "Un mecanico dado de baja no recibe ordenes nuevas, pero sus ordenes cerradas y anuladas conservan su nombre.\n";
    if (!pedirConfirmacion("Dar de baja a este mecanico? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    r = OperacionesMecanicos::darDeBaja(id);
    if (r == RES_OK) cout << "Mecanico '" << m.getNombre() << "' dado de baja correctamente.\n";
    else if (r == RES_MECANICO_CON_ORDENES_ABIERTAS) cout << "ERROR: El mecanico '" << m.getNombre() << "' tiene ordenes ABIERTAS.\n";
    else cout << "ERROR: No se pudo dar de baja al mecanico '" << m.getNombre() << "'. " << textoResultado(r) << "\n";
}

void Interfaz::submenuMecanicos() {
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        char sub[60];
        snprintf(sub, sizeof(sub), "Mecanicos activos: %d", noNegativo(OperacionesMecanicos::contarActivos()));
        const OpcionMenu opciones[] = {
            {"Registrar mecanico",      1, true},
            {"Buscar mecanico por ID",  2, hayMecanicosTotales()},
            {"Listar mecanicos",        3, hayMecanicosTotales()},
            {"Dar de baja mecanico",    4, hayMecanicosActivos()}
        };
        limpiarPantalla();
        op = elegirOpcionMenu("GESTION DE MECANICOS", sub, opciones, 4, "Volver al menu principal");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanico(); break;
            case 3: menuListarMecanicos(); break;
            case 4: menuDarBajaMecanico(); break;
        }
        if (op != 0) pausar();
    }
}

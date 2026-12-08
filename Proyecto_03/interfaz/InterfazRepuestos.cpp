#include "Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <iostream>
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include "../repuestos/Repuesto.hpp"

using namespace std;

void Interfaz::mostrarRepuesto(const Repuesto& r) {
    cout << "  Repuesto     : " << r.getCodigo() << " - " << r.getNombre();
    if (r.getId() > 0) cout << "  (ID " << r.getId() << ")";
    cout << "\n";
    cout << "  Marca        : " << r.getMarca() << "\n";
    printf("  Precio       : %.2f\n", r.getPrecio());
    cout << "  Stock        : " << r.getStock() << " (minimo " << r.getStockMinimo() << ")";
    if (r.estaEnBajoStock()) cout << "  ** BAJO STOCK **";
    cout << "\n";
    if (r.getFechaCreacion() != 0) {
        char fecha[11];
        Formatos::formatearFecha(r.getFechaCreacion(), fecha);
        cout << "  Registrado   : " << fecha << "\n";
    }
}

void Interfaz::mostrarTablaRepuestos(const Repuesto lista[], int cantidad) {
    const int anchos[] = {4, 10, 28, 14, 10, 7, 7, 14};
    const bool der[]   = {true, false, false, false, true, true, true, false};
    const char* titulos[] = {"ID", "Codigo", "Nombre", "Marca", "Precio", "Stock", "Min", "Estado"};

    imprimirBorde("+", "+", "+", anchos, 8);
    imprimirFila(titulos, anchos, der, 8);
    imprimirBorde("+", "+", "+", anchos, 8);
    for (int i = 0; i < cantidad; i++) {
        const Repuesto& r = lista[i];
        char id[20], precio[30], stock[20], minimo[20];
        snprintf(id, sizeof(id), "%d", r.getId());
        snprintf(precio, sizeof(precio), "%.2f", r.getPrecio());
        snprintf(stock, sizeof(stock), "%d", r.getStock());
        snprintf(minimo, sizeof(minimo), "%d", r.getStockMinimo());
        const char* estado = r.estaEnBajoStock() ? "BAJO STOCK" : "OK";
        const char* fila[] = {id, r.getCodigo(), r.getNombre(), r.getMarca(), precio, stock, minimo, estado};
        imprimirFila(fila, anchos, der, 8);
    }
    imprimirBorde("+", "+", "+", anchos, 8);
}

void Interfaz::mostrarRepuestosPaginados(const char* texto) {
    int saltar = 0;
    while (true) {
        Repuesto pagina[MAX_RESULTADOS];
        int cantidad;
        bool hayMas;
        Resultado r = OperacionesRepuestos::buscar(texto, pagina, &cantidad, &hayMas, saltar);
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        if (cantidad == 0) {
            if (saltar == 0) cout << "No se encontraron repuestos.\n";
            return;
        }
        mostrarTablaRepuestos(pagina, cantidad);
        saltar += cantidad;
        if (!hayMas) { cout << "Total de repuestos mostrados: " << saltar << "\n"; return; }
        cout << "Se muestran " << saltar << " repuestos; HAY MAS resultados.\n";
        if (!pedirConfirmacion("Ver los siguientes? (S/N): ")) return;
    }
}

void Interfaz::menuRegistrarRepuesto() {
    char codigo[Repuesto::TAM_CODIGO], nombre[Repuesto::TAM_NOMBRE], marca[Repuesto::TAM_MARCA];
    float precio = 0;
    int stock = 0, minimo = 0;
    cout << "\n--- REGISTRAR REPUESTO (escriba CANCELAR para abortar) ---\n";

    bool completo = true;
    while (completo) {                      // el codigo debe ser unico entre los activos
        completo = pedirDato("Codigo: ", codigo, sizeof(codigo), DATO_CODIGO);
        if (!completo) break;
        Repuesto existente;
        Resultado r = OperacionesRepuestos::obtenerPorCodigo(codigo, existente);
        if (r == RES_REPUESTO_NO_EXISTE) break;
        if (r == RES_OK) {
            cout << "ERROR: El codigo '" << codigo << "' ya esta registrado.\n";
            continue;
        }
        cout << "ERROR: " << textoResultado(r) << "\n";
        completo = false;
    }
    completo = completo &&
        pedirDato("Nombre: ", nombre, sizeof(nombre), DATO_TEXTO) &&
        pedirDato("Marca: ", marca, sizeof(marca), DATO_TEXTO) &&
        pedirDecimal("Precio unitario: ", &precio, true) &&
        pedirEntero("Stock inicial: ", &stock, 0, INT_MAX) &&
        pedirEntero("Stock minimo: ", &minimo, 0, INT_MAX);

    if (!completo) {
        cout << "Registro cancelado. No se creo ningun repuesto.\n";
        return;
    }
    Repuesto nuevo(codigo, nombre, marca, precio, stock, minimo);
    cout << "\nDatos a guardar:\n";
    mostrarRepuesto(nuevo);
    if (!pedirConfirmacion("Guardar este repuesto? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun repuesto.\n";
        return;
    }
    int id = 0;
    Resultado r = OperacionesRepuestos::registrar(nuevo, &id);
    if (r == RES_OK) cout << "Repuesto '" << nuevo.getCodigo() << " - " << nuevo.getNombre() << "' registrado correctamente (ID " << id << ").\n";
    else if (r == RES_DUPLICADO) cout << "ERROR: El codigo '" << nuevo.getCodigo() << "' ya esta registrado.\n";
    else cout << "ERROR: No se pudo registrar el repuesto '" << nuevo.getCodigo() << "'. " << textoResultado(r) << "\n";
}

void Interfaz::menuBuscarRepuesto() {
    cout << "\n--- BUSCAR REPUESTO ---\n";
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    cout << "1. Por ID\n2. Por codigo o nombre (parcial)\n0. Volver\n";
    int op = pedirOpcion("Seleccione una opcion: ", 2);

    if (op == 1) {
        int id;
        if (!pedirEntero("ID del repuesto: ", &id, 1, INT_MAX)) { cout << "Busqueda cancelada.\n"; return; }
        Repuesto r;
        Resultado res = OperacionesRepuestos::obtenerPorID(id, r);
        if (res == RES_OK) mostrarRepuesto(r);
        else if (res == RES_REPUESTO_ELIMINADO) cout << "ERROR: El repuesto con ID " << id << " fue eliminado (codigo " << r.getCodigo() << ").\n";
        else if (res == RES_REPUESTO_NO_EXISTE) cout << "ERROR: No existe un repuesto con ID " << id << ".\n";
        else cout << "ERROR: " << textoResultado(res) << "\n";
    } else if (op == 2) {
        char texto[100];
        if (!pedirDato("Codigo o nombre (o parte): ", texto, sizeof(texto), DATO_TEXTO)) { cout << "Busqueda cancelada.\n"; return; }
        mostrarRepuestosPaginados(texto);
    }
}

void Interfaz::menuEntradaMercancia() {
    char codigo[Repuesto::TAM_CODIGO];
    int cantidad;
    cout << "\n--- ENTRADA DE MERCANCIA (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    if (!pedirDato("Codigo del repuesto: ", codigo, sizeof(codigo), DATO_CODIGO)) { cout << "Operacion cancelada.\n"; return; }
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(codigo, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << codigo << "'.\n"; return; }
    if (res != RES_OK) { cout << "ERROR: " << textoResultado(res) << "\n"; return; }
    cout << "Stock actual de '" << r.getNombre() << "': " << r.getStock() << "\n";
    if (!pedirEntero("Cantidad a ingresar: ", &cantidad, 1, INT_MAX)) { cout << "Operacion cancelada.\n"; return; }
    if (!pedirConfirmacion("Registrar la entrada? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    res = OperacionesRepuestos::registrarEntrada(r.getId(), cantidad);
    if (res == RES_OK) {
        Repuesto actualizado;
        if (OperacionesRepuestos::obtenerPorID(r.getId(), actualizado) == RES_OK)
            cout << "Entrada registrada. Stock de '" << actualizado.getNombre() << "': " << actualizado.getStock() << ".\n";
        else cout << "Entrada registrada.\n";
    } else {
        cout << "ERROR: No se pudo registrar la entrada de '" << r.getNombre() << "'. " << textoResultado(res) << "\n";
    }
}

void Interfaz::menuCambiarPrecio() {
    char codigo[Repuesto::TAM_CODIGO];
    float nuevoPrecio;
    cout << "\n--- CAMBIAR PRECIO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    if (!pedirDato("Codigo del repuesto: ", codigo, sizeof(codigo), DATO_CODIGO)) { cout << "Operacion cancelada.\n"; return; }
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(codigo, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << codigo << "'.\n"; return; }
    if (res != RES_OK) { cout << "ERROR: " << textoResultado(res) << "\n"; return; }
    printf("Precio actual de '%s': %.2f\n", r.getNombre(), r.getPrecio());
    if (!pedirDecimal("Nuevo precio: ", &nuevoPrecio, true)) { cout << "Operacion cancelada.\n"; return; }
    if (!pedirConfirmacion("Actualizar el precio? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    res = OperacionesRepuestos::cambiarPrecio(r.getId(), nuevoPrecio);
    if (res == RES_OK) printf("Precio de '%s' actualizado a %.2f (las ordenes ya registradas no cambian).\n", r.getNombre(), nuevoPrecio);
    else cout << "ERROR: No se pudo cambiar el precio de '" << r.getNombre() << "'. " << textoResultado(res) << "\n";
}

void Interfaz::menuEliminarRepuesto() {
    char codigo[Repuesto::TAM_CODIGO];
    cout << "\n--- ELIMINAR REPUESTO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    if (!pedirDato("Codigo del repuesto: ", codigo, sizeof(codigo), DATO_CODIGO)) { cout << "Operacion cancelada.\n"; return; }
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(codigo, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << codigo << "'.\n"; return; }
    if (res != RES_OK) { cout << "ERROR: " << textoResultado(res) << "\n"; return; }

    int enUso = OperacionesOrdenes::repuestoEstaEnUso(r.getId());
    if (enUso < 0) { cout << "ERROR: " << textoResultado(RES_ERROR_ARCHIVO) << "\n"; return; }
    if (enUso > 0) {
        cout << "ERROR: El repuesto '" << r.getNombre() << "' aparece en ordenes de servicio y no puede eliminarse.\n";
        return;
    }
    mostrarRepuesto(r);
    if (!pedirConfirmacion("Eliminar este repuesto? (S/N): ")) { cout << "Eliminacion cancelada.\n"; return; }

    res = OperacionesRepuestos::eliminar(r.getId());
    if (res == RES_OK) cout << "Repuesto '" << r.getNombre() << "' eliminado correctamente.\n";
    else cout << "ERROR: No se pudo eliminar el repuesto '" << r.getNombre() << "'. " << textoResultado(res) << "\n";
}

void Interfaz::menuListarRepuestos() {
    cout << "\n--- INVENTARIO DE REPUESTOS ---\n";
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno con la opcion 1.")) return;
    mostrarRepuestosPaginados("");
}

void Interfaz::submenuInventario() {
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        char sub[60];
        snprintf(sub, sizeof(sub), "Repuestos registrados: %d", noNegativo(OperacionesRepuestos::contarActivos()));
        bool hay = hayRepuestos();
        const OpcionMenu opciones[] = {
            {"Registrar repuesto",              1, true},
            {"Buscar repuesto",                 2, hay},
            {"Registrar entrada de mercancia",  3, hay},
            {"Listar repuestos",                4, hay},
            {"Cambiar precio",                  5, hay},
            {"Eliminar repuesto",               6, hay}
        };
        limpiarPantalla();
        op = elegirOpcionMenu("INVENTARIO DE REPUESTOS", sub, opciones, 6, "Volver al menu principal");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuBuscarRepuesto(); break;
            case 3: menuEntradaMercancia(); break;
            case 4: menuListarRepuestos(); break;
            case 5: menuCambiarPrecio(); break;
            case 6: menuEliminarRepuesto(); break;
        }
        if (op != 0) pausar();
    }
}

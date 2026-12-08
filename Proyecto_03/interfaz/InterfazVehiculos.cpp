#include "Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <iostream>
#include <climits>
#include <cstdio>
#include <iostream>

#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"

using namespace std;

void Interfaz::mostrarVehiculo(const Vehiculo& v) {
    cout << "  Vehiculo    : " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << " " << v.getAnio();
    if (v.getId() > 0) cout << "  (ID " << v.getId() << ")";
    cout << "\n";
    cout << "  Kilometraje : " << v.getKilometraje() << " km\n";
    cout << "  Propietario : " << v.getNombrePropietario() << "  |  Cedula: " << v.getCedulaPropietario()
         << "  |  Tel: " << v.getTelefonoPropietario() << "\n";
    if (v.getFechaCreacion() != 0) {
        char fecha[11];
        Formatos::formatearFecha(v.getFechaCreacion(), fecha);
        cout << "  Registrado  : " << fecha << "\n";
    }
}

void Interfaz::mostrarTablaVehiculos(const Vehiculo lista[], int cantidad) {
    const int anchos[] = {4, 10, 22, 6, 10, 20};
    const bool der[]   = {true, false, false, true, true, false};
    const char* titulos[] = {"ID", "Placa", "Vehiculo", "Anio", "Km", "Propietario"};

    imprimirBorde("+", "+", "+", anchos, 6);
    imprimirFila(titulos, anchos, der, 6);
    imprimirBorde("+", "+", "+", anchos, 6);
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo& v = lista[i];
        char id[20], nombreVeh[120], anio[20], km[20];
        snprintf(id, sizeof(id), "%d", v.getId());
        snprintf(nombreVeh, sizeof(nombreVeh), "%s %s", v.getMarca(), v.getModelo());
        snprintf(anio, sizeof(anio), "%d", v.getAnio());
        snprintf(km, sizeof(km), "%d", v.getKilometraje());
        const char* fila[] = {id, v.getPlaca(), nombreVeh, anio, km, v.getNombrePropietario()};
        imprimirFila(fila, anchos, der, 6);
    }
    imprimirBorde("+", "+", "+", anchos, 6);
}

void Interfaz::mostrarVehiculosPaginados(const char* texto) {
    int saltar = 0;
    while (true) {
        Vehiculo pagina[MAX_RESULTADOS];
        int cantidad;
        bool hayMas;
        Resultado r = OperacionesVehiculos::buscar(texto, pagina, &cantidad, &hayMas, saltar);
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        if (cantidad == 0) {
            if (saltar == 0) cout << "No se encontraron vehiculos.\n";
            return;
        }
        mostrarTablaVehiculos(pagina, cantidad);
        saltar += cantidad;
        if (!hayMas) { cout << "Total de vehiculos mostrados: " << saltar << "\n"; return; }
        cout << "Se muestran " << saltar << " vehiculos; HAY MAS resultados.\n";
        if (!pedirConfirmacion("Ver los siguientes? (S/N): ")) return;
    }
}

// Pide una placa que NO exista todavia entre los vehiculos activos
bool Interfaz::pedirPlacaNueva(char* destino, int tam) {
    while (true) {
        if (!pedirDato("Placa: ", destino, tam, DATO_PLACA)) return false;
        Vehiculo existente;
        Resultado r = OperacionesVehiculos::obtenerPorPlaca(destino, existente);
        if (r == RES_VEHICULO_NO_EXISTE) return true;
        if (r == RES_OK) {
            cout << "ERROR: La placa '" << destino << "' ya esta registrada.\n";
            continue;
        }
        cout << "ERROR: " << textoResultado(r) << "\n";
        return false;
    }
}

void Interfaz::menuRegistrarVehiculo() {
    char placa[Vehiculo::TAM_PLACA], marca[Vehiculo::TAM_MARCA], modelo[Vehiculo::TAM_MODELO];
    char nombre[Vehiculo::TAM_NOMBRE], cedula[Vehiculo::TAM_CEDULA], telefono[Vehiculo::TAM_TELEFONO];
    int anio = 0, km = 0;
    cout << "\n--- REGISTRAR VEHICULO (escriba CANCELAR en cualquier momento para abortar) ---\n";

    bool completo =
        pedirPlacaNueva(placa, sizeof(placa)) &&
        pedirDato("Marca: ", marca, sizeof(marca), DATO_TEXTO) &&
        pedirDato("Modelo: ", modelo, sizeof(modelo), DATO_TEXTO) &&
        pedirEntero("Anio (1950-2027): ", &anio, Vehiculo::ANIO_MINIMO, Vehiculo::ANIO_MAXIMO) &&
        pedirEntero("Kilometraje: ", &km, 0, INT_MAX) &&
        pedirDato("Nombre del propietario: ", nombre, sizeof(nombre), DATO_TEXTO) &&
        pedirDato("Cedula del propietario: ", cedula, sizeof(cedula), DATO_CEDULA) &&
        pedirDato("Telefono del propietario: ", telefono, sizeof(telefono), DATO_TEXTO);

    if (!completo) {
        cout << "Registro cancelado. No se creo ningun vehiculo.\n";
        return;
    }
    Vehiculo nuevo(placa, marca, modelo, anio, km, nombre, cedula, telefono);
    cout << "\nDatos a guardar:\n";
    mostrarVehiculo(nuevo);
    if (!pedirConfirmacion("Guardar este vehiculo? (S/N): ")) {
        cout << "Registro cancelado. No se creo ningun vehiculo.\n";
        return;
    }
    int id = 0;
    Resultado r = OperacionesVehiculos::registrar(nuevo, &id);
    if (r == RES_OK) cout << "Vehiculo '" << nuevo.getPlaca() << "' registrado correctamente (ID " << id << ").\n";
    else if (r == RES_DUPLICADO) cout << "ERROR: La placa '" << nuevo.getPlaca() << "' ya esta registrada.\n";
    else cout << "ERROR: No se pudo registrar el vehiculo '" << nuevo.getPlaca() << "'. " << textoResultado(r) << "\n";
}

void Interfaz::menuBuscarVehiculo() {
    cout << "\n--- BUSCAR VEHICULO ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    cout << "1. Por placa exacta\n2. Por propietario (nombre parcial)\n3. Por ID\n0. Volver\n";
    int op = pedirOpcion("Seleccione una opcion: ", 3);

    if (op == 1) {
        char placa[Vehiculo::TAM_PLACA];
        if (!pedirDato("Placa: ", placa, sizeof(placa), DATO_PLACA)) { cout << "Busqueda cancelada.\n"; return; }
        Vehiculo v;
        Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
        if (r == RES_OK) mostrarVehiculo(v);
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n";
        else cout << "ERROR: " << textoResultado(r) << "\n";
    } else if (op == 2) {
        char texto[100];
        if (!pedirDato("Nombre del propietario (o parte): ", texto, sizeof(texto), DATO_TEXTO)) { cout << "Busqueda cancelada.\n"; return; }
        mostrarVehiculosPaginados(texto);
    } else if (op == 3) {
        int id;
        if (!pedirEntero("ID del vehiculo: ", &id, 1, INT_MAX)) { cout << "Busqueda cancelada.\n"; return; }
        Vehiculo v;
        long posicion = -1;
        Resultado r = OperacionesVehiculos::obtenerPorID(id, v, &posicion);
        if (posicion >= 0)       // mensaje de depuracion: donde se leyo el registro
            cout << "  [DEPURACION] Registro leido directamente en la posicion " << posicion
                 << " bytes (" << sizeof(ArchivoHeader) << " + (" << id << " - 1) * " << Vehiculo::tamanio() << ").\n";
        if (r == RES_OK) mostrarVehiculo(v);
        else if (r == RES_VEHICULO_ELIMINADO) cout << "ERROR: El vehiculo con ID " << id << " fue eliminado (placa " << v.getPlaca() << ").\n";
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con ID " << id << ".\n";
        else cout << "ERROR: " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuActualizarVehiculo() {
    char placa[Vehiculo::TAM_PLACA];
    cout << "\n--- ACTUALIZAR VEHICULO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    if (!pedirDato("Placa del vehiculo a actualizar: ", placa, sizeof(placa), DATO_PLACA)) {
        cout << "Actualizacion cancelada.\n";
        return;
    }
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
    cout << "Datos actuales:\n";
    mostrarVehiculo(v);

    char marca[Vehiculo::TAM_MARCA], modelo[Vehiculo::TAM_MODELO], nombre[Vehiculo::TAM_NOMBRE];
    char cedula[Vehiculo::TAM_CEDULA], telefono[Vehiculo::TAM_TELEFONO];
    int anio = 0;
    bool completo =
        pedirDato("Nueva marca: ", marca, sizeof(marca), DATO_TEXTO) &&
        pedirDato("Nuevo modelo: ", modelo, sizeof(modelo), DATO_TEXTO) &&
        pedirEntero("Nuevo anio (1950-2027): ", &anio, Vehiculo::ANIO_MINIMO, Vehiculo::ANIO_MAXIMO) &&
        pedirDato("Nuevo nombre del propietario: ", nombre, sizeof(nombre), DATO_TEXTO) &&
        pedirDato("Nueva cedula del propietario: ", cedula, sizeof(cedula), DATO_CEDULA) &&
        pedirDato("Nuevo telefono del propietario: ", telefono, sizeof(telefono), DATO_TEXTO);
    if (!completo || !pedirConfirmacion("Actualizar este vehiculo? (S/N): ")) {
        cout << "Actualizacion cancelada. No se modifico nada.\n";
        return;
    }
    r = OperacionesVehiculos::actualizar(v.getId(), marca, modelo, anio, nombre, cedula, telefono);
    if (r == RES_OK) {
        cout << "Vehiculo '" << v.getPlaca() << "' actualizado correctamente.\n";
        Vehiculo nuevo;
        if (OperacionesVehiculos::obtenerPorID(v.getId(), nuevo) == RES_OK) mostrarVehiculo(nuevo);
    } else {
        cout << "ERROR: No se pudo actualizar el vehiculo '" << v.getPlaca() << "'. " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuEliminarVehiculo() {
    char placa[Vehiculo::TAM_PLACA];
    cout << "\n--- ELIMINAR VEHICULO ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno con la opcion 1.")) return;

    if (!pedirDato("Placa del vehiculo a eliminar: ", placa, sizeof(placa), DATO_PLACA)) {
        cout << "Eliminacion cancelada.\n";
        return;
    }
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }

    int nOrdenes = OperacionesOrdenes::contarOrdenesDeVehiculo(v.getId());
    if (nOrdenes < 0) { cout << "ERROR: " << textoResultado(RES_ERROR_ARCHIVO) << "\n"; return; }
    if (nOrdenes > 0) {
        cout << "ERROR: El vehiculo '" << v.getPlaca() << "' tiene " << nOrdenes
             << (nOrdenes == 1 ? " orden registrada" : " ordenes registradas") << " y no puede eliminarse.\n";
        return;
    }
    mostrarVehiculo(v);
    if (!pedirConfirmacion("Eliminar este vehiculo? (S/N): ")) {
        cout << "Eliminacion cancelada.\n";
        return;
    }
    r = OperacionesVehiculos::eliminar(v.getId());
    if (r == RES_OK) cout << "Vehiculo '" << v.getPlaca() << "' eliminado correctamente.\n";
    else cout << "ERROR: No se pudo eliminar el vehiculo '" << v.getPlaca() << "'. " << textoResultado(r) << "\n";
}

void Interfaz::menuListarVehiculos() {
    cout << "\n--- LISTA DE VEHICULOS ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno con la opcion 1.")) return;
    mostrarVehiculosPaginados("");
}

void Interfaz::submenuVehiculos() {
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        char sub[60];
        snprintf(sub, sizeof(sub), "Vehiculos registrados: %d", noNegativo(OperacionesVehiculos::contarActivos()));
        bool hay = hayVehiculos();
        const OpcionMenu opciones[] = {
            {"Registrar vehiculo", 1, true},
            {"Buscar vehiculo",    2, hay},
            {"Actualizar vehiculo",3, hay},
            {"Eliminar vehiculo",  4, hay},
            {"Listar vehiculos",   5, hay}
        };
        limpiarPantalla();
        op = elegirOpcionMenu("GESTION DE VEHICULOS", sub, opciones, 5, "Volver al menu principal");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculo(); break;
            case 3: menuActualizarVehiculo(); break;
            case 4: menuEliminarVehiculo(); break;
            case 5: menuListarVehiculos(); break;
        }
        if (op != 0) pausar();
    }
}

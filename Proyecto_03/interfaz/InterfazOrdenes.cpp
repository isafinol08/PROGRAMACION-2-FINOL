#include "Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <iostream>

#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/Constantes.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../vehiculos/Vehiculo.hpp"

using namespace std;

// Dibuja el detalle completo de una orden. Los nombres del vehiculo, del
// mecanico (aunque este de baja) y de cada repuesto se leen desde sus archivos.
void Interfaz::mostrarOrden(const OrdenServicio& o) {
    Vehiculo v;
    Resultado rv = OperacionesVehiculos::obtenerPorID(o.getIdVehiculo(), v);
    bool hayVeh = (rv == RES_OK || rv == RES_VEHICULO_ELIMINADO);
    Mecanico m;
    Resultado rm = OperacionesMecanicos::obtenerPorID(o.getIdMecanico(), m);
    bool hayMec = (rm == RES_OK || rm == RES_MECANICO_DE_BAJA);
    char linea[500];

    cout << "+"; repetir("-", ANCHO_CAJA); cout << "+\n";
    snprintf(linea, sizeof(linea), "ORDEN DE SERVICIO #%d", o.getId());
    imprimirLineaCaja(linea);
    cout << "+"; repetir("-", ANCHO_CAJA); cout << "+\n";

    snprintf(linea, sizeof(linea), "Estado   : %-8s Apertura: %s", o.getEstado(), o.getFechaApertura());
    imprimirLineaCaja(linea);
    snprintf(linea, sizeof(linea), "Cierre   : %s", o.getFechaCierre()[0] == '\0' ? "---" : o.getFechaCierre());
    imprimirLineaCaja(linea);
    if (hayVeh) {
        snprintf(linea, sizeof(linea), "Vehiculo : %s - %s %s %d (%d km)", v.getPlaca(), v.getMarca(), v.getModelo(),
                 v.getAnio(), o.getKilometrajeIngreso());
        imprimirLineaCaja(linea);
        snprintf(linea, sizeof(linea), "Dueno    : %s", v.getNombrePropietario());
        imprimirLineaCaja(linea);
    }
    if (hayMec) {
        snprintf(linea, sizeof(linea), "Mecanico : %s (%s)%s", m.getNombre(), m.getEspecialidad(),
                 m.estaEliminado() ? " - DADO DE BAJA" : "");
        imprimirLineaCaja(linea);
    }
    snprintf(linea, sizeof(linea), "Falla    : %s", o.getDescripcionFalla());
    imprimirLineaCaja(linea);

    DetalleOrden lineas[MAX_LINEAS_ORDEN];
    int n = 0;
    Resultado rl = OperacionesOrdenes::obtenerLineas(o.getId(), lineas, &n);
    if (rl != RES_OK) { imprimirLineaCaja("(no se pudieron leer las lineas de detalle)"); n = 0; }

    const int anchos[] = {10, 27, 6, 9, 8};
    const bool der[]   = {false, false, true, true, true};
    const char* titulos[] = {"Codigo", "Repuesto", "Cant", "P.Unit", "Total"};

    if (n == 0) {
        cout << "+"; repetir("-", ANCHO_CAJA); cout << "+\n";
        imprimirLineaCaja("(sin repuestos registrados)");
        cout << "+"; repetir("-", 55); cout << "+"; repetir("-", 8); cout << "+\n";
    } else {
        imprimirBorde("+", "+", "+", anchos, 5);
        imprimirFila(titulos, anchos, der, 5);
        imprimirBorde("+", "+", "+", anchos, 5);
        for (int i = 0; i < n; i++) {
            Repuesto r;
            Resultado rr = OperacionesRepuestos::obtenerPorID(lineas[i].getIdRepuesto(), r);
            bool hayRep = (rr == RES_OK || rr == RES_REPUESTO_ELIMINADO);
            char cant[20], pu[30], tot[30];
            snprintf(cant, sizeof(cant), "%d", lineas[i].getCantidad());
            snprintf(pu, sizeof(pu), "%.2f", lineas[i].getPrecioUnitario());
            snprintf(tot, sizeof(tot), "%.2f", lineas[i].getSubtotal());
            const char* fila[] = {hayRep ? r.getCodigo() : "?", hayRep ? r.getNombre() : "(repuesto no encontrado)", cant, pu, tot};
            imprimirFila(fila, anchos, der, 5);
        }
        cout << "+"; repetir("-", 10); cout << "+"; repetir("-", 27); cout << "+"; repetir("-", 6);
        cout << "+"; repetir("-", 9); cout << "+"; repetir("-", 8); cout << "+\n";
    }

    const int anchosResumen[] = {55, 8};
    const bool derResumen[]   = {false, true};
    float totalRep = OperacionesOrdenes::sumarLineas(lineas, n);
    char totRep[30], totMano[30], totTotal[30];
    snprintf(totRep, sizeof(totRep), "%.2f", totalRep);
    snprintf(totMano, sizeof(totMano), "%.2f", o.getManoObra());
    snprintf(totTotal, sizeof(totTotal), "%.2f", o.getManoObra() + totalRep);
    const char* f1[] = {"Repuestos", totRep};
    const char* f2[] = {"Mano de obra", totMano};
    const char* f3[] = {"TOTAL", totTotal};
    imprimirFila(f1, anchosResumen, derResumen, 2);
    imprimirFila(f2, anchosResumen, derResumen, 2);
    imprimirFila(f3, anchosResumen, derResumen, 2);
    imprimirBorde("+", "+", "+", anchosResumen, 2);
    cout << "(Lineas de detalle: " << n << " | maximo por orden: " << MAX_LINEAS_ORDEN << ")\n";
}

void Interfaz::mostrarTablaOrdenes(const OrdenServicio lista[], int cantidad) {
    const int anchos[] = {8, 10, 32, 28, 12, 10};
    const bool der[]   = {true, false, false, false, false, true};
    const char* titulos[] = {"Orden", "Estado", "Vehiculo", "Mecanico", "Apertura", "Total"};

    imprimirBorde("+", "+", "+", anchos, 6);
    imprimirFila(titulos, anchos, der, 6);
    imprimirBorde("+", "+", "+", anchos, 6);
    for (int i = 0; i < cantidad; i++) {
        const OrdenServicio& o = lista[i];
        Vehiculo v;
        Resultado rv = OperacionesVehiculos::obtenerPorID(o.getIdVehiculo(), v);
        Mecanico m;
        Resultado rm = OperacionesMecanicos::obtenerPorID(o.getIdMecanico(), m);
        char num[20], veh[150], mec[150], total[30];
        snprintf(num, sizeof(num), "#%d", o.getId());
        if (rv == RES_OK || rv == RES_VEHICULO_ELIMINADO) snprintf(veh, sizeof(veh), "%s - %s %s", v.getPlaca(), v.getMarca(), v.getModelo());
        else snprintf(veh, sizeof(veh), "(no encontrado)");
        if (rm == RES_OK) snprintf(mec, sizeof(mec), "%s", m.getNombre());
        else if (rm == RES_MECANICO_DE_BAJA) snprintf(mec, sizeof(mec), "%s (BAJA)", m.getNombre());
        else snprintf(mec, sizeof(mec), "(no encontrado)");
        float totalRep, totalOrden;
        if (OperacionesOrdenes::calcularTotales(o, &totalRep, &totalOrden) == RES_OK) snprintf(total, sizeof(total), "%.2f", totalOrden);
        else snprintf(total, sizeof(total), "?");
        const char* fila[] = {num, o.getEstado(), veh, mec, o.getFechaApertura(), total};
        imprimirFila(fila, anchos, der, 6);
    }
    imprimirBorde("+", "+", "+", anchos, 6);
}

void Interfaz::mostrarOrdenesPaginadas(const char* estado, int idVehiculo) {
    int saltar = 0;
    while (true) {
        OrdenServicio pagina[MAX_RESULTADOS];
        int cantidad;
        bool hayMas;
        Resultado r = OperacionesOrdenes::listar(estado, idVehiculo, pagina, &cantidad, &hayMas, saltar);
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        if (cantidad == 0) {
            if (saltar == 0) cout << "No hay ordenes para mostrar.\n";
            return;
        }
        mostrarTablaOrdenes(pagina, cantidad);
        saltar += cantidad;
        if (!hayMas) { cout << "Total de ordenes mostradas: " << saltar << "\n"; return; }
        cout << "Se muestran " << saltar << " ordenes; HAY MAS resultados.\n";
        if (!pedirConfirmacion("Ver las siguientes? (S/N): ")) return;
    }
}

bool Interfaz::pedirOrden(OrdenServicio* o) {
    int idOrden;
    if (!pedirEntero("Numero de orden: ", &idOrden, 1, INT_MAX)) { cout << "Operacion cancelada.\n"; return false; }
    Resultado r = OperacionesOrdenes::obtenerPorID(idOrden, *o);
    if (r == RES_OK) return true;
    if (r == RES_ORDEN_NO_EXISTE) cout << "ERROR: No existe la orden #" << idOrden << ".\n";
    else cout << "ERROR: " << textoResultado(r) << "\n";
    return false;
}

void Interfaz::menuAbrirOrden() {
    char placa[Vehiculo::TAM_PLACA], falla[OrdenServicio::TAM_FALLA];
    int idMecanico, km;
    cout << "\n--- ABRIR ORDEN DE SERVICIO (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesVehiculos::contarActivos(), "No hay vehiculos registrados.",
                      "Primero registre uno en Gestion de Vehiculos.")) return;
    if (!verificarHay(OperacionesMecanicos::contarActivos(), "No hay mecanicos activos.",
                      "Primero registre uno en Gestion de Mecanicos.")) return;

    if (!pedirDato("Placa del vehiculo: ", placa, sizeof(placa), DATO_PLACA)) { cout << "Operacion cancelada.\n"; return; }
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
    cout << "Vehiculo: " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << " (" << v.getKilometraje()
         << " km), propietario " << v.getNombrePropietario() << "\n";

    int abierta = OperacionesOrdenes::buscarAbiertaDeVehiculo(v.getId());
    if (abierta > 0) { cout << "ERROR: El vehiculo '" << v.getPlaca() << "' ya tiene la orden #" << abierta << " ABIERTA.\n"; return; }

    mostrarMecanicosPaginados();
    if (!pedirEntero("ID del mecanico: ", &idMecanico, 1, INT_MAX)) { cout << "Operacion cancelada.\n"; return; }
    Mecanico m;
    r = OperacionesMecanicos::obtenerPorID(idMecanico, m);
    if (r == RES_MECANICO_NO_EXISTE) { cout << "ERROR: No existe un mecanico con ID " << idMecanico << ".\n"; return; }
    if (r == RES_MECANICO_DE_BAJA) { cout << "ERROR: El mecanico '" << m.getNombre() << "' esta dado de baja y no recibe ordenes nuevas.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }

    if (!pedirEntero("Kilometraje de ingreso: ", &km, 0, INT_MAX) ||
        !pedirDato("Falla reportada: ", falla, sizeof(falla), DATO_TEXTO)) {
        cout << "Operacion cancelada.\n";
        return;
    }
    cout << "Se abrira una orden para '" << v.getPlaca() << "' con el mecanico " << m.getNombre() << " (" << km << " km).\n";
    if (!pedirConfirmacion("Abrir esta orden? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    int idNuevo = 0;
    r = OperacionesOrdenes::abrir(v.getId(), m.getId(), km, falla, &idNuevo);
    switch (r) {
        case RES_OK:
            cout << "Orden #" << idNuevo << " abierta para el vehiculo '" << v.getPlaca() << "' con el mecanico " << m.getNombre() << ".\n";
            break;
        case RES_VEHICULO_CON_ORDEN_ABIERTA:
            cout << "ERROR: El vehiculo '" << v.getPlaca() << "' ya tiene una orden ABIERTA.\n";
            break;
        case RES_MECANICO_LLENO:
            cout << "ERROR: El mecanico '" << m.getNombre() << "' ya tiene " << MAX_ORDENES_ABIERTAS << " ordenes abiertas.\n";
            break;
        case RES_KM_MENOR:
            cout << "ERROR: El kilometraje " << km << " es menor al ultimo registrado del vehiculo '"
                 << v.getPlaca() << "' (" << v.getKilometraje() << " km).\n";
            break;
        default:
            cout << "ERROR: No se pudo abrir la orden. " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuAgregarRepuestoAOrden() {
    int cantidad;
    char codigo[Repuesto::TAM_CODIGO];
    cout << "\n--- AGREGAR REPUESTO A ORDEN (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA), "No hay ordenes ABIERTAS.",
                      "Primero abra una orden.")) return;
    if (!verificarHay(OperacionesRepuestos::contarActivos(), "No hay repuestos registrados.",
                      "Primero registre uno en el Inventario de Repuestos.")) return;

    OrdenServicio o;
    if (!pedirOrden(&o)) return;
    if (!o.estaAbierta()) {
        cout << "ERROR: La orden #" << o.getId() << " esta " << o.getEstado() << " y no puede modificarse.\n";
        return;
    }
    if (!pedirDato("Codigo del repuesto: ", codigo, sizeof(codigo), DATO_CODIGO)) { cout << "Operacion cancelada.\n"; return; }
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorCodigo(codigo, rep);
    if (r == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << codigo << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
    cout << "Stock disponible de '" << rep.getNombre() << "': " << rep.getStock() << "\n";

    if (!pedirEntero("Cantidad: ", &cantidad, 1, INT_MAX)) { cout << "Operacion cancelada.\n"; return; }

    r = OperacionesOrdenes::agregarRepuesto(o.getId(), rep.getId(), cantidad);
    switch (r) {
        case RES_OK: {
            Repuesto actual;
            int restante = (OperacionesRepuestos::obtenerPorID(rep.getId(), actual) == RES_OK) ? actual.getStock() : rep.getStock() - cantidad;
            cout << "Se agregaron " << cantidad << " unidad(es) de '" << rep.getNombre() << "' a la orden #" << o.getId()
                 << ". Stock restante: " << restante << ".\n";
            break;
        }
        case RES_ORDEN_NO_ABIERTA:
            cout << "ERROR: La orden #" << o.getId() << " no esta ABIERTA y no puede modificarse.\n";
            break;
        case RES_STOCK_INSUFICIENTE:
            cout << "ERROR: Stock insuficiente de '" << rep.getNombre() << "'. Disponible: " << rep.getStock()
                 << ", solicitado: " << cantidad << ".\n";
            break;
        case RES_LIMITE_LINEAS:
            cout << "ERROR: La orden #" << o.getId() << " ya tiene el maximo de " << MAX_LINEAS_ORDEN
                 << " lineas de detalle. La linea no se agrego.\n";
            break;
        default:
            cout << "ERROR: No se pudo agregar el repuesto a la orden #" << o.getId() << ". " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuQuitarRepuestoDeOrden() {
    char codigo[Repuesto::TAM_CODIGO];
    cout << "\n--- QUITAR REPUESTO DE ORDEN (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA), "No hay ordenes ABIERTAS.",
                      "Primero abra una orden.")) return;

    OrdenServicio o;
    if (!pedirOrden(&o)) return;
    if (!o.estaAbierta()) {
        cout << "ERROR: La orden #" << o.getId() << " esta " << o.getEstado() << " y no puede modificarse.\n";
        return;
    }
    int nLineas = OperacionesOrdenes::contarLineasActivas(o.getId());
    if (nLineas == 0) { cout << "ERROR: La orden #" << o.getId() << " no tiene repuestos para quitar.\n"; return; }
    mostrarOrden(o);

    if (!pedirDato("Codigo del repuesto a quitar: ", codigo, sizeof(codigo), DATO_CODIGO)) { cout << "Operacion cancelada.\n"; return; }
    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorCodigo(codigo, rep);
    if (r == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << codigo << "'.\n"; return; }
    if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }

    DetalleOrden linea;
    int idLinea = OperacionesOrdenes::buscarLineaActiva(o.getId(), rep.getId(), linea);
    int unidades = (idLinea > 0) ? linea.getCantidad() : 0;       // la linea desaparecera: guardamos la cantidad

    r = OperacionesOrdenes::quitarRepuesto(o.getId(), rep.getId());
    switch (r) {
        case RES_OK: {
            Repuesto actual;
            int stock = (OperacionesRepuestos::obtenerPorID(rep.getId(), actual) == RES_OK) ? actual.getStock() : rep.getStock() + unidades;
            cout << "Se quito '" << rep.getNombre() << "' de la orden #" << o.getId() << " (" << unidades
                 << " unidad(es) devueltas al inventario). Stock actual: " << stock << ".\n";
            break;
        }
        case RES_ORDEN_NO_ABIERTA:
            cout << "ERROR: La orden #" << o.getId() << " no esta ABIERTA y no puede modificarse.\n";
            break;
        case RES_LINEA_NO_EXISTE:
            cout << "ERROR: El repuesto '" << rep.getNombre() << "' no esta en la orden #" << o.getId() << ".\n";
            break;
        default:
            cout << "ERROR: No se pudo quitar el repuesto de la orden #" << o.getId() << ". " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuCerrarOrden() {
    float manoObra;
    cout << "\n--- CERRAR ORDEN (escriba CANCELAR para abortar) ---\n";
    if (!verificarHay(OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA), "No hay ordenes ABIERTAS.",
                      "Primero abra una orden.")) return;

    OrdenServicio o;
    if (!pedirOrden(&o)) return;
    if (!o.estaAbierta()) {
        cout << "ERROR: La orden #" << o.getId() << " esta " << o.getEstado() << " y no puede modificarse.\n";
        return;
    }
    if (!pedirDecimal("Mano de obra: ", &manoObra, false)) { cout << "Operacion cancelada.\n"; return; }
    if (!pedirConfirmacion("Cerrar esta orden? Ya no podra modificarse (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    Resultado r = OperacionesOrdenes::cerrar(o.getId(), manoObra);
    switch (r) {
        case RES_OK: {
            OrdenServicio cerrada;
            float totalRep = 0, total = manoObra;
            if (OperacionesOrdenes::obtenerPorID(o.getId(), cerrada) == RES_OK) OperacionesOrdenes::calcularTotales(cerrada, &totalRep, &total);
            printf("Orden #%d cerrada correctamente. Total: %.2f\n", o.getId(), total);
            break;
        }
        case RES_ORDEN_SIN_CONTENIDO:
            cout << "ERROR: La orden #" << o.getId() << " no tiene repuestos ni mano de obra y no puede cerrarse.\n";
            break;
        default:
            cout << "ERROR: No se pudo cerrar la orden #" << o.getId() << ". " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuAnularOrden() {
    cout << "\n--- ANULAR ORDEN (escriba CANCELAR para abortar) ---\n";
    int anulables = OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA);
    int cerradas = OperacionesOrdenes::contarPorEstado(ESTADO_CERRADA);
    if (anulables >= 0 && cerradas >= 0) anulables += cerradas;
    else anulables = -1;
    if (!verificarHay(anulables, "No hay ordenes ABIERTAS ni CERRADAS que anular.",
                      "Las ordenes anuladas no pueden anularse otra vez.")) return;

    OrdenServicio o;
    if (!pedirOrden(&o)) return;
    if (!o.estaAbierta() && !o.estaCerrada()) {
        cout << "ERROR: La orden #" << o.getId() << " esta " << o.getEstado() << " y no puede anularse.\n";
        return;
    }
    DetalleOrden lineas[MAX_LINEAS_ORDEN];
    int n = 0;
    OperacionesOrdenes::obtenerLineas(o.getId(), lineas, &n);
    int unidades = 0;
    for (int i = 0; i < n; i++) unidades += lineas[i].getCantidad();

    cout << "La orden #" << o.getId() << " esta " << o.getEstado() << ". Al anularla se devolveran "
         << unidades << " unidad(es) al inventario.\n";
    if (!pedirConfirmacion("Anular esta orden? (S/N): ")) { cout << "Operacion cancelada.\n"; return; }

    Resultado r = OperacionesOrdenes::anular(o.getId());
    if (r == RES_OK) {
        OrdenServicio actual;
        if (OperacionesOrdenes::obtenerPorID(o.getId(), actual) == RES_OK)
            cout << "Orden #" << o.getId() << " anulada. Estado actual: " << actual.getEstado() << ".\n";
        else cout << "Orden #" << o.getId() << " anulada.\n";
    } else {
        cout << "ERROR: No se pudo anular la orden #" << o.getId() << ". " << textoResultado(r) << "\n";
    }
}

void Interfaz::menuVerDetalleOrden() {
    cout << "\n--- DETALLE DE ORDEN ---\n";
    if (!verificarHay(OperacionesOrdenes::contarTotales(), "No hay ordenes registradas.",
                      "Primero abra una orden.")) return;
    OrdenServicio o;
    if (!pedirOrden(&o)) return;
    mostrarOrden(o);
}

void Interfaz::menuListarOrdenes() {
    cout << "\n--- LISTAR ORDENES ---\n";
    if (!verificarHay(OperacionesOrdenes::contarTotales(), "No hay ordenes registradas.",
                      "Primero abra una orden.")) return;

    cout << "1. Todas\n2. Abiertas\n3. Cerradas\n4. Anuladas\n5. Historial de un vehiculo\n0. Volver\n";
    int op = pedirOpcion("Seleccione una opcion: ", 5);
    if (op == 0) return;

    if (op == 1) mostrarOrdenesPaginadas(nullptr, 0);
    else if (op == 2) mostrarOrdenesPaginadas(ESTADO_ABIERTA, 0);
    else if (op == 3) mostrarOrdenesPaginadas(ESTADO_CERRADA, 0);
    else if (op == 4) mostrarOrdenesPaginadas(ESTADO_ANULADA, 0);
    else {
        char placa[Vehiculo::TAM_PLACA];
        if (!pedirDato("Placa del vehiculo: ", placa, sizeof(placa), DATO_PLACA)) { cout << "Operacion cancelada.\n"; return; }
        Vehiculo v;
        Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
        if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
        if (r != RES_OK) { cout << "ERROR: " << textoResultado(r) << "\n"; return; }
        mostrarOrdenesPaginadas(nullptr, v.getId());
    }
}

void Interfaz::submenuOrdenes() {
    int op = -1;
    while (op != 0 && !entradaTerminada_) {
        char sub[80];
        snprintf(sub, sizeof(sub), "Ordenes: %d (abiertas: %d)", noNegativo(OperacionesOrdenes::contarTotales()),
                 noNegativo(OperacionesOrdenes::contarPorEstado(ESTADO_ABIERTA)));
        bool abiertas = hayOrdenesAbiertas();
        bool hay = hayOrdenes();
        const OpcionMenu opciones[] = {
            {"Abrir orden",                 1, puedeAbrirOrden()},
            {"Agregar repuesto a orden",    2, puedeAgregarRepuesto()},
            {"Quitar repuesto de orden",    3, abiertas},
            {"Cerrar orden",                4, abiertas},
            {"Anular orden",                5, hayOrdenesAnulables()},
            {"Ver detalle de orden",        6, hay},
            {"Listar ordenes",              7, hay}
        };
        limpiarPantalla();
        op = elegirOpcionMenu("ORDENES DE SERVICIO", sub, opciones, 7, "Volver al menu principal");
        if (entradaTerminada_) break;
        if (op != 0) limpiarPantalla();
        switch (op) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoAOrden(); break;
            case 3: menuQuitarRepuestoDeOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuVerDetalleOrden(); break;
            case 7: menuListarOrdenes(); break;
        }
        if (op != 0) pausar();
    }
}

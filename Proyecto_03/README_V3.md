# Taller Mecánico v3: POO y modularización

Programación 2 · Proyecto 3 · 2026-C

## 1. Estructura y responsabilidades

| Carpeta / archivo | Responsabilidad |
|---|---|
| `taller/` | Entidad `Taller`, sus operaciones, verificación de integridad y backup |
| `vehiculos/`, `mecanicos/`, `repuestos/` | Entidad y reglas de negocio de cada dominio |
| `ordenes/` | `OrdenServicio`, `DetalleOrden`, operaciones compuestas y reportes |
| `persistencia/` | `GestorArchivos` (templates), `RecorridoArchivo` y `SistemaArchivos` |
| `interfaz/` | Clase `Interfaz`: menús, lectura de datos y presentación |
| `utilidades/` | `Validaciones`, `Formatos`, constantes y códigos de resultado |
| `main.cpp` | Prepara los archivos y entrega el control a `Interfaz` |
| `datos/` | Archivos `.bin` |
| `pruebas/` | Entradas, salidas y scripts de los casos de uso |

Cada validación vive en un nivel: `Validaciones` revisa el formato, la entidad revisa que el dato tenga sentido para su registro y el módulo de operaciones lo compara con los demás registros.

## 2. Compilación y ejecución

Desde la carpeta del proyecto (en Windows con MinGW, usar `mingw32-make`):

```
make            # compila cada .cpp a su .o y enlaza taller_app
make clean      # borra objetos, dependencias y ejecutables
make prueba     # pruebas de setters, validaciones y tamaños
./taller_app    # Windows: .\taller_app.exe
```

El programa usa la carpeta `datos/` relativa al lugar desde donde se ejecuta.

Pruebas completas:

```
bash pruebas/ejecutar_pruebas.sh                                          # casos 1 a 6
powershell -ExecutionPolicy Bypass -File .\pruebas\ejecutar_pruebas.ps1   # casos 1 a 3
```

## 3. Clases con Firmas públicas

Los setters retornan `bool`: si rechazan el valor, el objeto conserva el anterior. Las operaciones retornan `Resultado`, que `Interfaz` traduce a mensajes.

**Taller** (`taller/Taller.hpp`)

```cpp
    enum { TAM_NOMBRE = 100, TAM_RIF = 20, TAM_DIRECCION = 200, TAM_TELEFONO = 20 };
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);
    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;
    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);
    bool estaCompleto() const;
    static int tamanio();
```

**OperacionesTaller** (`taller/OperacionesTaller.hpp`)

```cpp
    OperacionesTaller() = delete;
    static Resultado prepararArchivos(const char** archivoFallido);
    static bool existe();
    static Resultado registrar(Taller datos);
    static Resultado obtener(Taller& salida);
```

**Mantenimiento** (`taller/Mantenimiento.hpp`)

```cpp
    Mantenimiento() = delete;
    static Resultado verificarIntegridad(ReporteIntegridad& rep);
    static Resultado crearBackup(char* rutaDestino, int tam);
```

**Vehiculo** (`vehiculos/Vehiculo.hpp`)

```cpp
    enum { ANIO_MINIMO = 1950, ANIO_MAXIMO = 2027 };
    enum { TAM_PLACA = 10, TAM_MARCA = 50, TAM_MODELO = 50, TAM_NOMBRE = 100,
           TAM_CEDULA = 20, TAM_TELEFONO = 20 };
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario);
    int         getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int         getAnio() const;
    int         getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;
    bool setMarca(const char* valor);
    bool setModelo(const char* valor);
    bool setAnio(int valor);
    bool setKilometraje(int valor);
    bool setNombrePropietario(const char* valor);
    bool setCedulaPropietario(const char* valor);
    bool setTelefonoPropietario(const char* valor);
    static bool anioValido(int anio);
    bool estaCompleto() const;
    static int tamanio();
```

**OperacionesVehiculos** (`vehiculos/OperacionesVehiculos.hpp`)

```cpp
    OperacionesVehiculos() = delete;
    static int contarActivos();
    static Resultado registrar(Vehiculo datos, int* idNuevo);
    static Resultado obtenerPorID(int id, Vehiculo& salida, long* posicion = nullptr);
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& salida);
    static Resultado buscar(const char* texto, Vehiculo resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado listar(Vehiculo resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado actualizar(int id, const char* marca, const char* modelo, int anio,
                                const char* nombrePropietario, const char* cedulaPropietario,
                                const char* telefonoPropietario);
    static Resultado eliminar(int id);
```

**Mecanico** (`mecanicos/Mecanico.hpp`)

```cpp
    enum { TAM_NOMBRE = 100, TAM_CEDULA = 20, TAM_ESPECIALIDAD = 20, TAM_FECHA = 11 };
    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);
    int         getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;
    bool setNombre(const char* valor);
    bool setEspecialidad(const char* valor);
    bool estaCompleto() const;
    static int tamanio();
```

**OperacionesMecanicos** (`mecanicos/OperacionesMecanicos.hpp`)

```cpp
    OperacionesMecanicos() = delete;
    static int contarActivos();
    static int contarTotales();
    static Resultado registrar(Mecanico datos, int* idNuevo);
    static Resultado obtenerPorID(int id, Mecanico& salida, long* posicion = nullptr);
    static Resultado obtenerPorCedula(const char* cedula, Mecanico& salida);
    static Resultado listar(Mecanico resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado darDeBaja(int id);
```

**Repuesto** (`repuestos/Repuesto.hpp`)

```cpp
    enum { TAM_CODIGO = 20, TAM_NOMBRE = 100, TAM_MARCA = 50 };
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo);
    int         getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float       getPrecio() const;
    int         getStock() const;
    int         getStockMinimo() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;
    bool setNombre(const char* valor);
    bool setMarca(const char* valor);
    bool setPrecio(float valor);
    bool setStock(int valor);
    bool setStockMinimo(int valor);
    bool agregarStock(int cantidad);
    bool descontarStock(int cantidad);
    bool estaEnBajoStock() const;
    bool estaCompleto() const;
    static int tamanio();
```

**OperacionesRepuestos** (`repuestos/OperacionesRepuestos.hpp`)

```cpp
    OperacionesRepuestos() = delete;
    static int contarActivos();
    static Resultado registrar(Repuesto datos, int* idNuevo);
    static Resultado obtenerPorID(int id, Repuesto& salida, long* posicion = nullptr);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& salida);
    static Resultado buscar(const char* texto, Repuesto resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado listar(Repuesto resultados[], int* cantidad, bool* hayMas, int saltar);
    static Resultado registrarEntrada(int idRepuesto, int cantidad);
    static Resultado cambiarPrecio(int idRepuesto, float nuevoPrecio);
    static Resultado eliminar(int idRepuesto);
```

**OrdenServicio** (`ordenes/OrdenServicio.hpp`)

```cpp
    enum { TAM_FECHA = 11, TAM_ESTADO = 12, TAM_FALLA = 200 };
    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso, const char* descripcionFalla,
                  const char* fechaApertura);
    int         getId() const;
    int         getIdVehiculo() const;
    int         getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int         getKilometrajeIngreso() const;
    float       getManoObra() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;
    bool tieneEstado(const char* estado) const;
    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;
    bool cerrar(float manoObra, const char* fechaCierre);
    bool anular();
    bool estaCompleto() const;
    static int tamanio();
```

**DetalleOrden** (`ordenes/DetalleOrden.hpp`)

```cpp
    DetalleOrden();
    DetalleOrden(int idOrden, int idRepuesto, int cantidad, float precioUnitario);
    int    getId() const;
    int    getIdOrden() const;
    int    getIdRepuesto() const;
    int    getCantidad() const;
    float  getPrecioUnitario() const;
    bool   estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;
    float  getSubtotal() const;
    bool setCantidad(int valor);
    bool acumular(int cantidad);
    static bool cantidadValida(int cantidad);
    bool estaCompleto() const;
    static int tamanio();
```

**OperacionesOrdenes** (`ordenes/OperacionesOrdenes.hpp`)

```cpp
    OperacionesOrdenes() = delete;
    static int contarTotales();
    static int contarPorEstado(const char* estado);
    static int contarOrdenesDeVehiculo(int idVehiculo);
    static int buscarAbiertaDeVehiculo(int idVehiculo);
    static int contarAbiertasDeMecanico(int idMecanico);
    static int contarLineasActivas(int idOrden);
    static int buscarLineaActiva(int idOrden, int idRepuesto, DetalleOrden& salida);
    static Resultado obtenerLineas(int idOrden, DetalleOrden lineas[], int* cantidad);
    static int repuestoEstaEnUso(int idRepuesto);
    static float sumarLineas(const DetalleOrden lineas[], int n);
    static Resultado calcularTotales(const OrdenServicio& o, float* totalRepuestos, float* totalOrden);
    static Resultado obtenerPorID(int id, OrdenServicio& salida, long* posicion = nullptr);
    static Resultado abrir(int idVehiculo, int idMecanico, int kmIngreso, const char* falla, int* idNuevo);
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    static Resultado cerrar(int idOrden, float manoObra);
    static Resultado anular(int idOrden);
    static Resultado listar(const char* estado, int idVehiculo, OrdenServicio resultados[],
                            int* cantidad, bool* hayMas, int saltar);
```

**Reportes** (`ordenes/Reportes.hpp`)

```cpp
    Reportes() = delete;
    static Resultado facturacionVehiculo(int idVehiculo, float* total);
    static Resultado facturacionMecanico(int idMecanico, int* cerradas, float* manoObra, float* repuestos);
    static Resultado repuestosMasUsados(UsoRepuesto top[], int* cantidad);
```

**GestorArchivos** (`persistencia/GestorArchivos.hpp`)

```cpp
    GestorArchivos() = delete;
    static bool inicializar(const char* ruta);
    static bool leerHeader(const char* ruta, ArchivoHeader& h);
    static bool escribirHeader(const char* ruta, const ArchivoHeader& h);
    static int  totalRegistros(const char* ruta);
    static int  contarActivos(const char* ruta);
    template <class T>
    static long calcularPosicion(int id);
    template <class T>
    static bool leerCrudo(const char* ruta, int numero, T& destino, long* posicion = nullptr);
    template <class T>
    static ResArchivo leerPorID(const char* ruta, int id, T& destino, long* posicion = nullptr);
    template <class T>
    static ResArchivo guardar(const char* ruta, T& objeto, int* idAsignado = nullptr);
    template <class T>
    static ResArchivo sobrescribir(const char* ruta, T& objeto);
    template <class T>
    static ResArchivo marcarEliminado(const char* ruta, int id);
    template <class T>
    static int contarRegistrosReales(const char* ruta);
    template <class T>
    static bool guardarUnico(const char* ruta, T& objeto);
    template <class T>
    static bool leerUnico(const char* ruta, T& destino);
```

**RecorridoArchivo** (`persistencia/GestorArchivos.hpp`)

```cpp
    explicit RecorridoArchivo(const char* ruta);
    bool siguiente(T& destino);
    bool huboError() const;
    int  total() const;
```

**SistemaArchivos** (`persistencia/SistemaArchivos.hpp`)

```cpp
    SistemaArchivos() = delete;
    static bool existe(const char* ruta);
    static int crearCarpeta(const char* ruta);
    static const char* nombreBase(const char* ruta);
    static long tamano(const char* ruta);
    static bool copiar(const char* origen, const char* destino);
```

**Validaciones** (`utilidades/Validaciones.hpp`)

```cpp
    Validaciones() = delete;
    static bool esVacio(const char* texto);
    static bool esTextoValido(const char* texto, int tam);
    static bool enRango(int valor, int minimo, int maximo);
    static bool esFechaValida(const char* fecha);
    static bool esPlacaValida(const char* placa);
    static bool esCedulaValida(const char* cedula);
    static bool esEspecialidadValida(const char* especialidad);
```

**Formatos** (`utilidades/Formatos.hpp`)

```cpp
    Formatos() = delete;
    static void copiarTexto(char* destino, const char* origen, int tam);
    static void aMayusculas(char* texto);
    static bool contieneTexto(const char* texto, const char* sub);
    static void fechaActual(char* destino);
    static void formatearFecha(time_t momento, char* destino);
    static int longitudVisible(const char* texto);
    static std::string recortarVisible(const char* texto, int maxVisible);
    static std::string alinear(const char* texto, int ancho, bool derecha);
```

**Interfaz** (`interfaz/Interfaz.hpp`)

```cpp
    Interfaz();
    int ejecutar();
    static void mostrarErrorArchivo(const char* archivo);
```


## 4. Compatibilidad binaria

| Tipo | Bytes |
|---|---|
| `ArchivoHeader` | 16 |
| `Taller` | 360 |
| `Vehiculo` | 288 |
| `Mecanico` | 176 |
| `Repuesto` | 208 |
| `OrdenServicio` | 280 |
| `DetalleOrden` | 40 |

Cada uno tiene un `static_assert` de tamaño y otro de `std::is_trivially_copyable`. Los atributos conservan el orden y los tipos del Proyecto 2. La posición de un registro es `16 + (id - 1) * T::tamanio()`.

## 5. Interfaz mínima que exige GestorArchivos

| Método de `T` | Para qué lo necesita el gestor |
|---|---|
| `static int tamanio()` | Calcular posiciones y saber cuántos bytes leer o escribir |
| `int getId() const` | Ubicar el registro al sobrescribir y devolver el ID asignado |
| `bool estaEliminado() const` | No descontar dos veces un registro ya eliminado |
| `void inicializarRegistro(int id, time_t ahora)` | Asignar ID y fechas al guardar |
| `void registrarModificacion(time_t ahora)` | Actualizar la fecha al sobrescribir |
| `void marcarEliminado()` | Hacer el borrado lógico |

Los tres últimos son privados y el gestor es `friend`, para que nadie más pueda cambiar el ID o la marca de eliminado. Un template solo exige los métodos de las funciones que se usan con ese tipo. `Taller` es un registro único sin ID: usa `guardarUnico` y `leerUnico`, que piden `tamanio()` y `registrarCreacion()`.

## 6. Dónde viven las reglas de las líneas de la orden

Viven en `OperacionesOrdenes`. En nuestro diseño las líneas no forman parte del registro de la orden: cada una es un `DetalleOrden` en `detalles.bin` que apunta a su orden con `idOrden`. `OrdenServicio` no puede verlas sin abrir archivos, y una clase de entidad no debe hacerlo.

- Un repuesto repetido se acumula en la misma línea y conserva su precio.
- El límite es de 20 líneas activas por orden.
- Quitar una línea es un borrado lógico y devuelve las unidades al stock.
- El total no se guarda: es la mano de obra más cantidad por precio histórico de cada línea.

`DetalleOrden` solo protege sus propios datos (cantidad positiva y sin desbordamiento). Las validaciones se hacen antes de la primera escritura.

## 7. Casos de uso

| Caso | Evidencia en `pruebas/` |
|---|---|
| 1. Compatibilidad (orden 1, 4 líneas, total 196.00) | `caso1_compatibilidad_entrada.txt` y `_salida.txt` |
| 2. Regresión | `caso2_regresion/` y `caso2_diff_resultado.txt` |
| 3. Setters (año 1900, precio 0) | `caso3_setters_entrada.txt` y `_salida.txt` |
| 4. `static_assert` | `caso4_resultado.txt` |
| 5. Compilación incremental | `caso5_resultado.txt` |
| 6. Utilidades no instanciables | `caso6_resultado.txt` |

Mensaje del caso 4 al agregar un `std::string` a `Vehiculo`:

```
error: static assertion failed: Vehiculo debe medir 288 bytes (formato del Proyecto 2)
note: the comparison reduces to '(320 == 288)'
error: static assertion failed: Vehiculo debe poder escribirse byte a byte
```

## 8. Resultado de la regresión (Caso de Uso 2)

Las 18 ejecuciones producen la misma salida que el Proyecto 2 después de igualar dos datos que dependen del momento de ejecución:

1. La fecha del día, porque las órdenes se abren y cierran con la fecha actual.
2. El nombre de la carpeta de backup, que incluye fecha y hora.

Las salidas que venían en `Proyecto_02/pruebas/` estaban desactualizadas respecto al propio `proyecto_II.cpp`. Por eso las salidas de referencia (`salida_p2_*.txt`) se generaron de nuevo compilando ese programa.

## 9. Preguntas de análisis

### ¿Por qué los métodos template van en el .hpp?

Un template no es código todavía, es un molde. El compilador genera la función cuando ve que se usa con un tipo concreto, y para eso necesita el cuerpo en ese mismo `.cpp`. Como cada `.cpp` se compila por separado, si el cuerpo está en otro archivo nadie genera la función.

Probamos mover `leerPorID` a `GestorArchivos.cpp`. Cada `.cpp` compiló, pero falló el enlazado:

```
undefined reference to `ResArchivo GestorArchivos::leerPorID<Vehiculo>(char const*, int, Vehiculo&, long*)'
undefined reference to `ResArchivo GestorArchivos::leerPorID<Mecanico>(char const*, int, Mecanico&, long*)'
```

### Otros cambios que rompen "trivialmente copiable"

- **Un destructor propio, aunque esté vacío:** falla `Vehiculo debe poder escribirse byte a byte`.
- **Un constructor de copia propio:** falla el mismo `static_assert`.
- **Una función virtual:** fallan los dos, porque además el tamaño pasa de 288 a 296 por el puntero a la tabla virtual.

Si se permitieran, `read` y `write` copiarían bytes sin ejecutar la lógica de copia o destrucción que la clase declara. Con una función virtual se guardaría en disco una dirección de memoria que no es válida en otra ejecución, y cambiaría la posición de los datos, así que los `.bin` anteriores se leerían mal. Con un `std::string` se guardaría su estado interno, que puede apuntar a memoria que ya no existe.

### ¿Por qué "placa única" no va en el setter de Vehiculo?

Porque para saberlo hay que comparar con los demás vehículos del archivo, y la entidad solo conoce su propio registro y no puede abrir archivos. Además, la placa no tiene setter porque no cambia después de crear el vehículo. La regla está en `OperacionesVehiculos::registrar`, que revisa los vehículos activos antes de guardar.

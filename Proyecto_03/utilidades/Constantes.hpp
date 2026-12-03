#ifndef CONSTANTES_HPP
#define CONSTANTES_HPP

// Limites del negocio (los mismos del Proyecto 2)
const int MAX_ORDENES_ABIERTAS = 3;     // por mecanico
const int MAX_RESULTADOS       = 20;    // maximo de registros por busqueda/lista
const int MAX_LINEAS_ORDEN     = 20;    // maximo de lineas ACTIVAS de detalle por orden
const int TOP_REPUESTOS        = 10;    // reporte de repuestos mas utilizados
const int MAX_PROBLEMAS        = 100;   // problemas que guarda el reporte de integridad

// Estados de una orden
const char* const ESTADO_ABIERTA = "ABIERTA";
const char* const ESTADO_CERRADA = "CERRADA";
const char* const ESTADO_ANULADA = "ANULADA";

// Rutas de los archivos
const char* const RUTA_CARPETA   = "datos";
const char* const RUTA_TALLER    = "datos/taller.bin";
const char* const RUTA_VEHICULOS = "datos/vehiculos.bin";
const char* const RUTA_MECANICOS = "datos/mecanicos.bin";
const char* const RUTA_REPUESTOS = "datos/repuestos.bin";
const char* const RUTA_ORDENES   = "datos/ordenes.bin";
const char* const RUTA_DETALLES  = "datos/detalles.bin";

#endif

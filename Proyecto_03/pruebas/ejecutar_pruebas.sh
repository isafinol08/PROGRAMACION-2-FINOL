#!/bin/bash
# Ejecuta los casos de uso del Proyecto 3 y compara contra las salidas esperadas.
#   bash pruebas/ejecutar_pruebas.sh            -> verifica (PASA / FALLA)
#   bash pruebas/ejecutar_pruebas.sh --generar  -> regenera las salidas esperadas (solo si el cambio fue consciente)
# Cada caso funcional corre sobre una COPIA de pruebas/datos_p2/ (los .bin originales del Proyecto 2),
# asi datos/ y datos_p2/ nunca se modifican.
RAIZ=$(cd "$(dirname "$0")/.." && pwd)
P="$RAIZ/pruebas"; T="$P/_trabajo"; O="$P/_obtenidas"
GENERAR=0; [ "$1" = "--generar" ] && GENERAR=1
EXE="$RAIZ/taller_app"; FALLAS=0
[ -x "$EXE" ] || { echo "Falta taller_app: ejecute make primero"; exit 1; }
mkdir -p "$O"

resultado() { if [ "$1" = 0 ]; then echo "  PASA   $2"; else echo "  FALLA  $2"; FALLAS=$((FALLAS+1)); fi; }

# $1 = nombre del caso, $2 = esperada (ruta), $3 = entrada, $4 = "solo_lectura" si no debe cambiar ningun .bin
correr() {
    rm -rf "$T"; mkdir -p "$T"; cp -r "$P/datos_p2" "$T/datos"
    (cd "$T" && "$EXE" < "$3" > "$O/$1.txt")
    if [ $GENERAR = 1 ]; then tr -d '\r' < "$O/$1.txt" > "$2"; echo "  generado $2"; return; fi
    diff -q "$2" "$O/$1.txt" > /dev/null; resultado $? "$1: la salida coincide con la esperada"
    if [ "$4" = solo_lectura ]; then
        ok=0; for b in "$P"/datos_p2/*.bin; do cmp -s "$b" "$T/datos/$(basename "$b")" || ok=1; done
        resultado $ok "$1: ningun .bin cambio"
    fi
}

echo "== Caso 1: compatibilidad con los .bin del Proyecto 2"
correr caso1 "$P/caso1_compatibilidad_salida.txt" "$P/caso1_compatibilidad_entrada.txt" solo_lectura
echo "== Caso 3: setters que protegen el objeto"
correr caso3 "$P/caso3_setters_salida.txt" "$P/caso3_setters_entrada.txt" solo_lectura

echo "== Caso 2: regresion contra el Proyecto 2 (17 ejecuciones encadenadas, igual que ejecutar_pruebas.sh del P2)"
if [ $GENERAR = 0 ]; then
    R="$P/caso2_regresion"; HOY=$(date +%F); GEN=$(tr -d '\r\n' < "$R/fecha_generacion.txt")
    # La fecha del dia y el nombre del backup cambian en cada ejecucion: se igualan antes de comparar
    norm() { tr -d '\r' | sed -E "s/backup_[0-9]{4}-[0-9]{2}-[0-9]{2}_[0-9]{2}-[0-9]{2}/backup_<FECHA>/g; s/$1/<HOY>/g"; }
    cmp2() {   # $1 = nombre
        norm "$GEN" < "$R/salida_p2_$1.txt" > "$O/esp.tmp"; norm "$HOY" < "$O/c2_$1.txt" > "$O/obt.tmp"
        diff -q "$O/esp.tmp" "$O/obt.tmp" > /dev/null; resultado $? "caso 2 / $1: salida identica a la del P2"
    }
    ejec() { "$EXE" < "$R/entrada_$1.txt" > "$O/c2_$1.txt" 2>&1; }   # corre en el directorio actual

    # origen de datos para las validaciones (9a-9c): el que genera la entrada de "poblar"
    rm -rf "$T"; mkdir -p "$T/poblar"; (cd "$T/poblar" && ejec 0_poblar); cmp2 0_poblar
    # cadena de casos de uso 1 a 8, partiendo de datos vacios
    mkdir -p "$T/cadena"; cd "$T/cadena"
    for n in 1a 1b 2 3a 3b 3c 4a 4b 5a 5b 6 7a; do ejec $n; cmp2 $n; done
    mkdir datos_antes && cp datos/*.bin datos_antes/
    cp backup_*/vehiculos.bin datos/vehiculos.bin          # CU7 paso 3: restauracion parcial
    ejec 7b; cmp2 7b
    cp datos_antes/*.bin datos/; ejec 8; cmp2 8
    # validaciones 9a-9c sobre copias de los datos poblados
    cd "$T"; rm -rf cadena
    mkdir v9; cd v9; cp -r ../poblar/datos datos; ejec 9a; cmp2 9a
    rm -rf datos; cp -r ../poblar/datos datos; rm datos/vehiculos.bin datos/ordenes.bin; ejec 9b; cmp2 9b
    rm -rf datos; cp -r ../poblar/datos datos; head -c 5 ../poblar/datos/mecanicos.bin > datos/mecanicos.bin
    "$EXE" < "$R/entrada_9c.txt" > "$O/c2_9c.txt" 2>&1; echo "codigo de salida del programa: $?   (se esperaba 1)" >> "$O/c2_9c.txt"; cmp2 9c
    cd "$RAIZ"; rm -f "$O/esp.tmp" "$O/obt.tmp"
fi

[ $GENERAR = 1 ] && exit 0

# --- Casos que se prueban compilando una copia del codigo ---
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
copiar() { rm -rf "$W/src"; mkdir "$W/src"; (cd "$RAIZ" && cp -r taller vehiculos mecanicos repuestos ordenes persistencia interfaz utilidades main.cpp Makefile "$W/src/"); }

echo "== Caso 4: la compatibilidad se protege sola (static_assert)"
copiar
sed -i 's|^public:|public:\n    std::string extra_;|; 0,/#include </s||#include <string>\n#include <|' "$W/src/vehiculos/Vehiculo.hpp"
g++ -std=c++11 -I"$W/src" -c "$W/src/vehiculos/Vehiculo.cpp" -o "$W/v.o" 2> "$W/e4.txt"
[ $? != 0 ]; resultado $? "std::string en Vehiculo: la compilacion falla"
grep -q "static assertion failed" "$W/e4.txt"; resultado $? "el error es un static_assert"
grep -E "static assertion|reduces to" "$W/e4.txt" > "$O/caso4_mensajes.txt"

echo "== Caso 5: compilacion incremental"
copiar; (cd "$W/src" && make > /dev/null 2>&1)
sleep 1; echo "// cambio de prueba" >> "$W/src/repuestos/OperacionesRepuestos.cpp"
(cd "$W/src" && make 2>&1) > "$O/caso5_make.txt"
[ "$(grep -c -E -- ' -c ' "$O/caso5_make.txt")" = 1 ]; resultado $? "solo se recompila 1 archivo .cpp"
grep -q -- "-c repuestos/OperacionesRepuestos.cpp" "$O/caso5_make.txt"; resultado $? "ese archivo es OperacionesRepuestos.cpp"
grep -q -- "-o taller_app" "$O/caso5_make.txt"; resultado $? "el programa se vuelve a enlazar"

echo "== Caso 6: las utilidades no se instancian"
for U in Validaciones Formatos; do
    copiar; printf '#include "utilidades/%s.hpp"\nint main() { %s x; (void)x; return 0; }\n' $U $U > "$W/src/main.cpp"
    g++ -std=c++11 -I"$W/src" -c "$W/src/main.cpp" -o "$W/m.o" 2> "$W/e6.txt"
    [ $? != 0 ]; resultado $? "$U x;  no compila"
    grep -q "deleted\|private" "$W/e6.txt"; resultado $? "el error es por constructor eliminado/privado"
done

echo; if [ $FALLAS = 0 ]; then echo "TODO PASA"; else echo "$FALLAS prueba(s) fallaron"; fi
exit $FALLAS

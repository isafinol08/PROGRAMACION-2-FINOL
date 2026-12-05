#include "Validaciones.hpp"

#include <cctype>
#include <cstdlib>
#include <cstring>

bool Validaciones::esVacio(const char* t) {
    if (t == nullptr) return true;
    for (int i = 0; t[i] != '\0'; i++)
        if (!isspace((unsigned char)t[i])) return false;
    return true;
}

bool Validaciones::esTextoValido(const char* t, int tam) {
    return !esVacio(t) && (int)strlen(t) < tam;
}

bool Validaciones::enRango(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}

bool Validaciones::esFechaValida(const char* f) {
    if (f == nullptr || strlen(f) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (f[i] != '-') return false;
        } else if (!isdigit((unsigned char)f[i])) {
            return false;
        }
    }
    int anio = atoi(f);
    int mes  = atoi(f + 5);
    int dia  = atoi(f + 8);
    if (anio < 1900 || mes < 1 || mes > 12 || dia < 1) return false;
    int diasDelMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    int maxDia = diasDelMes[mes - 1];
    if (mes == 2 && bisiesto) maxDia = 29;
    return dia <= maxDia;
}

bool Validaciones::esPlacaValida(const char* p) {
    if (p == nullptr) return false;
    int n = (int)strlen(p);
    if (n < 6 || n > 7) return false;
    for (int i = 0; i < n; i++)
        if (!isalnum((unsigned char)p[i])) return false;
    return true;
}

bool Validaciones::esCedulaValida(const char* c) {
    if (c == nullptr) return false;
    int i = 0;
    if (strlen(c) >= 2 && c[1] == '-') {
        char pref = (char)toupper((unsigned char)c[0]);
        if (pref == 'V' || pref == 'E' || pref == 'J') i = 2;
    }
    if (c[i] == '\0') return false;
    for (; c[i] != '\0'; i++)
        if (!isdigit((unsigned char)c[i])) return false;
    return true;
}

bool Validaciones::esEspecialidadValida(const char* e) {
    if (e == nullptr) return false;
    return strcmp(e, "MOTOR") == 0 || strcmp(e, "FRENOS") == 0 ||
           strcmp(e, "ELECTRICIDAD") == 0 || strcmp(e, "SUSPENSION") == 0 ||
           strcmp(e, "GENERAL") == 0;
}

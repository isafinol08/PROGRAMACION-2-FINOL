#include "Formatos.hpp"

#include <cctype>
#include <cstdio>
#include <cstring>

void Formatos::copiarTexto(char* destino, const char* origen, int tam) {
    strncpy(destino, origen, tam - 1);
    destino[tam - 1] = '\0';
}

void Formatos::aMayusculas(char* t) {
    for (int i = 0; t[i] != '\0'; i++) t[i] = (char)toupper((unsigned char)t[i]);
}

bool Formatos::contieneTexto(const char* texto, const char* sub) {
    int n = (int)strlen(texto);
    int m = (int)strlen(sub);
    for (int i = 0; i + m <= n; i++) {
        bool igual = true;
        for (int j = 0; j < m; j++) {
            if (tolower((unsigned char)texto[i + j]) != tolower((unsigned char)sub[j])) {
                igual = false;
                break;
            }
        }
        if (igual) return true;
    }
    return false;
}

void Formatos::fechaActual(char* destino) {
    formatearFecha(time(nullptr), destino);
}

void Formatos::formatearFecha(time_t momento, char* destino) {
    if (momento == 0) { copiarTexto(destino, "---", 11); return; }
    tm* t = localtime(&momento);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    copiarTexto(destino, buffer, 11);
}

int Formatos::longitudVisible(const char* t) {
    int n = 0;
    for (; *t != '\0'; t++)
        if (((unsigned char)*t & 0xC0) != 0x80) n++;
    return n;
}

std::string Formatos::recortarVisible(const char* origen, int maxVisible) {
    std::string destino;
    int visibles = 0;
    for (int i = 0; origen[i] != '\0'; i++) {
        bool inicioDeCaracter = (((unsigned char)origen[i]) & 0xC0) != 0x80;
        if (inicioDeCaracter) {
            if (visibles == maxVisible) break;
            visibles++;
        }
        destino += origen[i];
    }
    return destino;
}

std::string Formatos::alinear(const char* texto, int ancho, bool derecha) {
    std::string recortado = recortarVisible(texto, ancho);
    int relleno = ancho - longitudVisible(recortado.c_str());
    if (relleno < 0) relleno = 0;
    std::string espacios(relleno, ' ');
    return derecha ? espacios + recortado : recortado + espacios;
}
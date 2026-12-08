# Proyecto 3 - Taller Mecanico (POO y modularizacion)
# Uso:  make | make clean | make prueba      (en Windows/MinGW: mingw32-make ...)

CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -MMD -MP

ifeq ($(OS),Windows_NT)
  EXE := .exe
endif
TARGET := taller_app$(EXE)
PRUEBA := pruebas/prueba_clases$(EXE)

# Solo las carpetas de dominio (no se usa un comodin sobre todo el proyecto)
DIRS := taller vehiculos mecanicos repuestos ordenes persistencia interfaz utilidades
SRC  := main.cpp $(foreach d,$(DIRS),$(wildcard $(d)/*.cpp))
OBJ  := $(SRC:.cpp=.o)
DEP  := $(OBJ:.o=.d)

# Objetos sin main.o (para el programa de pruebas)
LIBOBJ := $(filter-out main.o,$(OBJ))

all: $(TARGET)

# Enlazar al final
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Cada .cpp se compila por separado a su .o (se recompila si cambia el .cpp o algun .hpp que incluye)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Pruebas de setters, static_assert y persistencia (Caso de Uso 3)
$(PRUEBA): pruebas/prueba_clases.cpp $(LIBOBJ)
	$(CXX) $(CXXFLAGS) -I. -o $@ $^

prueba: $(PRUEBA)
	$(PRUEBA)

# make clean: funciona con sh (Linux/MSYS2) y con cmd.exe (Windows sin sh)
ifeq ($(OS),Windows_NT)
ifeq ($(findstring sh,$(SHELL)),)
clean:
	-del /Q /F $(subst /,\,$(OBJ)) $(subst /,\,$(DEP)) $(TARGET) $(subst /,\,$(PRUEBA)) 2>nul
else
clean:
	rm -f $(OBJ) $(DEP) $(TARGET) $(PRUEBA)
endif
else
clean:
	rm -f $(OBJ) $(DEP) $(TARGET) $(PRUEBA)
endif

.PHONY: all clean prueba

-include $(DEP)

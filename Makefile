# Compilador a usar
GCC = gcc

# Bibliotecas necesarias (ejemplo: -lm para operaciones matemáticas)
BIBLIOTECAS = -lm

# Nombre del ejecutable final
PROGRAMAS = mod_bautista

# Regla principal: compila modulo.c + mod_bautista.c y genera el ejecutable
mod_bautista:
	$(GCC) modulo.c $@.c -o $@ $(BIBLIOTECAS)

# Limpieza de archivos compilados y ejecutables
clear:
	$(RM) $(PROGRAMAS) *.o

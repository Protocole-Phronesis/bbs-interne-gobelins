# Makefile pour BBS Gobelins v0.1
# Compatible avec Microsoft Make et Borland Make
# Octobre 1987

# Compilateur et options
CC=cl
CFLAGS=/c /AL /Ox
LFLAGS=/F 2000

# Fichiers source
SOURCES=bbs.c
OBJECTS=bbs.obj
TARGET=bbs.exe

# Regle principale
$(TARGET): $(OBJECTS)
	$(CC) $(LFLAGS) $(OBJECTS) /Fe$(TARGET)

# Compilation des fichiers source
bbs.obj: bbs.c
	$(CC) $(CFLAGS) bbs.c

# Nettoyage des fichiers temporaires
clean:
	del *.obj
	del *.bak

# Installation (copie vers le repertoire systeme)
install: $(TARGET)
	copy $(TARGET) C:\BBS\
	copy README.TXT C:\BBS\

# Creation d'une disquette de distribution
disk: $(TARGET)
	copy $(TARGET) A:
	copy README.TXT A:
	copy INSTALL.BAT A:

# Compilation pour debug
debug:
	$(CC) /Zi /Od bbs.c /Fe$(TARGET)

# Aide
help:
	@echo Cibles disponibles:
	@echo   bbs.exe    - Compile le programme principal
	@echo   clean      - Supprime les fichiers temporaires
	@echo   install    - Installe dans C:\BBS\
	@echo   disk       - Cree une disquette de distribution
	@echo   debug      - Compile en mode debug
	@echo   help       - Affiche ce

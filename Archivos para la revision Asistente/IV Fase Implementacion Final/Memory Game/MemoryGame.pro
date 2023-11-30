QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = MemoryGame
TEMPLATE = app

# Asegúrate de que las rutas a los archivos fuente sean correctas
SOURCES += main.cpp \
           Models/matrix.s \
           Models/Memory.cc \
           Models/Game.cc

# Incluye aquí tus archivos de cabecera si los tienes
# HEADERS += ... # Añade tus archivos de cabecera

# Agrega aquí cualquier otra configuración que puedas necesitar

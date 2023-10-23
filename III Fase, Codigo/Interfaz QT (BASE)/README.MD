# COMPILAR
```
qmake HolaMundo.pro
make
./HolaMundo
```
# COMANDOS PARA INSTALAR LIBRERIAS LINUX UBUNTU 
### PASO 1
#### Puedes instalar Qt y sus herramientas de desarrollo desde los repositorios oficiales de Ubuntu usando apt. Esto instalará la versión de Qt que está disponible en los repositorios de Ubuntu, que podría no ser la más reciente.
```
sudo apt update
sudo apt install qt5-default

```
### PASO 2
#### Instalar el kit de herramientas de desarrollo de Qt: Esto instalará las herramientas necesarias para desarrollar aplicaciones con Qt, como qmake. 
```
sudo apt install qttools5-dev-tools
```
### PASO 3
#### Instalar otros módulos y complementos de Qt: Si necesitas otros módulos o complementos específicos de Qt, puedes buscarlos e instalarlos desde los repositorios de Ubuntu. Por ejemplo, para instalar el módulo qt5-multimedia:

```
sudo apt install qtmultimedia5-dev
```

### PASO 4
#### Instalar Qt Creator (Opcional creo no me acuerdo bien): Qt Creator es un IDE (entorno de desarrollo integrado) diseñado específicamente para el desarrollo con Qt. Si deseas usarlo, puedes instalarlo con:

```
sudo apt install qtcreator
```
### PASO 5

#### Instalar la versión más reciente de Qt (opcional): Si necesitas una versión más reciente de Qt que la proporcionada por los repositorios de Ubuntu, puedes descargar el instalador oficial de Qt desde el sitio web de Qt. Sin embargo, ten en cuenta que esto podría requerir una licencia dependiendo de tus necesidades de desarrollo.

#### Ve al sitio web oficial de Qt y descarga el instalador para Linux.

#### Dale permisos de ejecución al archivo descargado y ejecútalo:
```
chmod +x nombre_del_archivo_descargado.run
./nombre_del_archivo_descargado.run
```

# QMAKE INFO 
#### El archivo .pro es un archivo de proyecto utilizado por el sistema de construcción qmake de Qt. Define cómo se debe construir tu aplicación. Vamos a desglosar las líneas que has proporcionado:
```
QT += core gui
```
#### Esto indica que tu proyecto utiliza los módulos core y gui de Qt. El módulo core proporciona las características esenciales de Qt, mientras que el módulo gui proporciona las herramientas para crear interfaces gráficas de usuario.
```
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
```
#### Esta línea es una condición que verifica si la versión principal de Qt (QT_MAJOR_VERSION) es mayor que 4. Si es cierto, añade el módulo widgets a tu proyecto. El módulo widgets proporciona clases para crear aplicaciones con interfaces gráficas de usuario basadas en widgets.
```
TARGET = HolaMundo
```
#### Esto define el nombre del ejecutable de salida. En este caso, cuando compiles el proyecto, obtendrás un ejecutable llamado HolaMundo.
```
TEMPLATE = app
```
#### Esto indica que estás construyendo una aplicación. qmake tiene diferentes plantillas, y app es la que se utiliza para construir aplicaciones. Otras opciones comunes son lib (para construir bibliotecas) y subdirs (para proyectos que contienen subdirectorios).
```
SOURCES += main.cpp
```
### Esto añade el archivo main.cpp a la lista de archivos fuente que deben ser compilados para construir la aplicación.En resumen, este archivo .pro indica que estás construyendo una aplicación de Qt que utiliza los módulos core, gui y posiblemente widgets (si estás usando una versión de Qt mayor que 4). El ejecutable resultante se llamará HolaMundo y se compilará a partir del archivo fuente main.cpp.


// SE IMPLEMENTARA DESPUES YA QUE ES PARA ORDENAR TODO EL CODIGO 

#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QStackedWidget>
#include <QDebug>
#include <QFontDatabase>
#include <QTimer>
#include <QDesktopWidget>

#include <QGridLayout>
#include <QVector>
#include <QPixmap>
#include <QIcon>
#include <random>

#include "Memory.h"
#include "Game.h"

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setupUI();
}

MainWindow::~MainWindow() {
    // Aquí puedes liberar recursos si es necesario
}

void MainWindow::setupUI() {
    // Implementa la configuración inicial de la UI
    setupFonts();
    createMainLayout();
    createMenuButtons();

    // ... y así sucesivamente para los otros métodos de configuración de la UI
}

void MainWindow::setupFonts() {
    int id = QFontDatabase::addApplicationFont("fonts/PixelFont.ttf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(id);
    if (fontFamilies.isEmpty()) {
        qWarning() << "Font not loaded";
    } else {
        QString fontFamily = fontFamilies.at(0);
        QFont pixelFont(fontFamily);
        app.setFont(pixelFont);
    }
}

void MainWindow::createMainLayout() {
    stackedWidget = new QStackedWidget(this);
    stackedWidget.addWidget(&window);                   // Índice 0: Ventana principal
    stackedWidget.addWidget(&creditWindow);             // Índice 1: Ventana de créditos
    stackedWidget.addWidget(&instructionWindow);        // Índice 2: Ventana de instrucciones
    stackedWidget.addWidget(&modeSelectWindow);         // Índice 3: Ventana de seleccionar modo de juego
    stackedWidget.addWidget(&difficultySelectWindow);   // Índice 4: Ventana de seleccionar dificultad
    stackedWidget.addWidget(&timerWindow);              // Índice 5: Ventana del temporizador
    stackedWidget.addWidget(&gameWindow);               // Indice 6: Añade la ventana del juego al QStackedWidget
}

void MainWindow::createMenuButtons() {

    // Crea y configura los botones del menú principal

}

// ... Implementa los demás métodos de configuración de la UI aquí ...

void MainWindow::onPlayClicked() {
    // Slot que se activa cuando se hace clic en el botón Jugar
}

void MainWindow::onInstructionsClicked() {
    // Slot que se activa cuando se hace clic en el botón Instrucciones
}

void MainWindow::onCreditsClicked() {
    // Slot que se activa cuando se hace clic en el botón Créditos
}

void MainWindow::onExitClicked() {
    // Slot que se activa cuando se hace clic en el botón Salir
}

void MainWindow::onBackClicked() {
    // Slot que se activa cuando se hace clic en los botones de regreso
}

void MainWindow::onDifficultySelected() {
    // Slot que se activa cuando se selecciona una dificultad
}

void MainWindow::onModeSelected() {
    // Slot que se activa cuando se selecciona un modo de juego
}

void MainWindow::onTimerTick() {
    // Slot que se activa en cada tick del temporizador
}
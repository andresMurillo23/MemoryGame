// se implementara despues 



#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>


#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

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

extern "C" long eleget(long*, int);


// Incluir otros headers necesarios...

class MainWindow : public QWidget {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    // Otros métodos públicos...

private:
    void setupUI();
    void setupFonts();
    void createMainLayout();
    void createMenuButtons();
    void createCreditWindow();
    void createInstructionWindow();
    void createModeSelectWindow();
    void createDifficultySelectWindow();
    void createGameWindow();
    void createTimerWindow();
    void initializeGame();
    void startGame();
    void updateTimerDisplay();
    void showWindow(int index);
    void loadImages();
    void setupCards();
    void flipCard(int index);
    void checkMatch();

    // UI components
    QStackedWidget *stackedWidget;
    QPushButton *buttonJugar;
    QPushButton *buttonOpciones;
    QPushButton *buttonCreditos;
    QPushButton *buttonSalir;
    QTimer *timer;
    QLabel *timerLabel;

private slots:
    void onPlayClicked();
    void onInstructionsClicked();
    void onCreditsClicked();
    void onExitClicked();
    void onBackClicked();
    void onDifficultySelected();
    void onModeSelected();
    void onTimerTick();
};
#endif // MAINWINDOW_H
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
#include "./Headers/Memory.h"
#include "./Headers/Game.h"
#include <QMessageBox>

extern "C" long eleget(long*, int);
int main(int argc, char *argv[]) {

    QApplication app(argc, argv);

    //+-------------------------------------------------------------------------------------------------+
    //|                                 SE CARGA LA FUENTE DE PIXEL ART                                 |
    //+-------------------------------------------------------------------------------------------------+
    int id = QFontDatabase::addApplicationFont("fonts/PixelFont.ttf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(id);
    if (fontFamilies.isEmpty()) {

        qWarning() << "Font not loaded";

    } else {
        QString fontFamily = fontFamilies.at(0);
        QFont pixelFont(fontFamily);
        app.setFont(pixelFont);
    }

    // Crear un QStackedWidget para contener todas las ventanas
    QStackedWidget stackedWidget;
    stackedWidget.resize(1650, 950);

    //+-------------------------------------------------------------------------------------------------+
    //|                              VENTANA DE PRINCIPAL DEL INICIO                                    |
    //+-------------------------------------------------------------------------------------------------+
    QWidget window; 
    window.resize(1650, 950); // Ajustar el tamaño de la ventana

    // Configurar el layout principal
    QVBoxLayout mainLayout(&window);
    mainLayout.setSpacing(5); 

    // Reducir el espacio entre el título y los botones
    mainLayout.addSpacing(150);

    QLabel label("JUEGO DE MEMORIA");
    label.setAlignment(Qt::AlignCenter);
    label.setStyleSheet("background: transparent; font-size: 80px; color: white;");
    mainLayout.addWidget(&label);

    // Estilo de los botones
    QString buttonStyle = "font-size: 24px; background-color: white; border-radius: 15px; border: 2px solid #333; color: white;";

    QPushButton buttonJugar("JUGAR");
    buttonJugar.setFixedSize(200, 60);
    buttonJugar.setStyleSheet(buttonStyle);
    mainLayout.addWidget(&buttonJugar);

    mainLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonOpciones("INSTRUCCIONES");
    buttonOpciones.setFixedSize(200, 60);
    buttonOpciones.setStyleSheet(buttonStyle);
    mainLayout.addWidget(&buttonOpciones);

    mainLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonCreditos("CREDITOS");
    buttonCreditos.setFixedSize(200, 60);
    buttonCreditos.setStyleSheet(buttonStyle);
    mainLayout.addWidget(&buttonCreditos);

    mainLayout.addSpacing(20); // Añadir espaciado antes del botón de salir

    QPushButton buttonSalir("SALIR");
    buttonSalir.setFixedSize(200, 60);
    buttonSalir.setStyleSheet(buttonStyle);
    mainLayout.addWidget(&buttonSalir);

    // Ajustar el tamaño de la imagen de fondo al tamaño de la ventana
    window.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");

    //+-------------------------------------------------------------------------------------------------+
    //|                                      VENTANA DE CREDITOS                                        |
    //+-------------------------------------------------------------------------------------------------+
    QWidget creditWindow;
    QVBoxLayout creditLayout(&creditWindow);

    creditLayout.addSpacing(180);
    QLabel creditLabel("CREDITOS \n\n\n Tatiana Paramo Lopez ID: C25795 \n\n Isabella Rodriguez Sanchez ID: C26701 \n\n Andres Murillo Murillo ID: C15424");
    creditLabel.setAlignment(Qt::AlignCenter);
    creditLabel.setStyleSheet("font-size: 24px; background: transparent; color: white;");
    creditLayout.addWidget(&creditLabel);
    
    creditLayout.addSpacing(50);  // Añade un espacio de 50 píxeles antes del botón "Regresar"

    QPushButton backButton("Regresar");
    backButton.setFixedSize(200, 60);
    backButton.setStyleSheet(buttonStyle);
    creditLayout.addWidget(&backButton, 0, Qt::AlignCenter);
    creditLayout.addStretch();

    creditWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    creditWindow.resize(1400, 800); // Configura el tamaño de la ventana de créditos

    QObject::connect(&buttonCreditos, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(1);
    });

    QObject::connect(&backButton, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(0);
    });


    // Configuración restante de la ventana principal LISTO 
    mainLayout.addSpacing(100);
    mainLayout.addWidget(&buttonJugar, 0, Qt::AlignCenter);
    mainLayout.addSpacing(20);
    mainLayout.addWidget(&buttonOpciones, 0, Qt::AlignCenter);
    mainLayout.addSpacing(20);
    mainLayout.addWidget(&buttonCreditos, 0, Qt::AlignCenter);
    mainLayout.addSpacing(20);
    mainLayout.addWidget(&buttonSalir, 0, Qt::AlignCenter);
    mainLayout.addStretch();
    
    QObject::connect(&buttonSalir, &QPushButton::clicked, &app, &QApplication::quit);


    //+-------------------------------------------------------------------------------------------------+
    //|                         VENTANA QUE CONTIENE LAS INSTRUCCIONES                                  |
    //+-------------------------------------------------------------------------------------------------+
    QWidget instructionWindow;
    QVBoxLayout instructionLayout(&instructionWindow);

    instructionLayout.addSpacing(180);
    QLabel instructionLabel("INSTRUCCIONES DEL JUEGO DE MEMORIA \n\n PACIFICO \nEste modo muestra, tres niveles de dificultad, facil [4x4], intermedio [4x6], dificl [5x6] \n\n MULTIJUGADOR \n Este modo de jueg muestra de igual forma tres dificultades, las cuales son para dos jugadores, \n si un jugador acierta, continua su turno hasta que falle, posteriormete sigue el otro \n\n COMPETITIVO \n Contiene tres dificultades las cuales se ven diferenciadas por la dimension de la matriz, \n y ademas un cronometro, facil[30s], intermedio [1:00min], dificil[1:30min] \n\n Objetivo: Empareja todas las cartas en el menor número de intentos");
    instructionLabel.setAlignment(Qt::AlignCenter);
    instructionLabel.setStyleSheet("font-size: 24px; background: transparent; color: white;");
    instructionLayout.addWidget(&instructionLabel);

    instructionLayout.addSpacing(50);  // Añade un espacio de 50 píxeles antes del botón "Regresar"

    QPushButton instructionBackButton("Regresar");
    instructionBackButton.setFixedSize(200, 60);
    instructionBackButton.setStyleSheet(buttonStyle);
    instructionLayout.addWidget(&instructionBackButton, 0, Qt::AlignCenter);
    instructionLayout.addStretch();

    instructionWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    instructionWindow.resize(1400, 800); // Tamaño de la ventana de instrucciones

    QObject::connect(&buttonOpciones, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(2);
    });

    QObject::connect(&instructionBackButton, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(0);
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                             VENTANA DE SELECCIONAR MODO DE JUEGO                                |
    //+-------------------------------------------------------------------------------------------------+
    QWidget modeSelectWindow;
    QVBoxLayout modeSelectLayout(&modeSelectWindow); // Layout vertical

    modeSelectLayout.addSpacing(270);
    modeSelectLayout.setSpacing(5);

    // Etiqueta
    QLabel modeSelectLabel("Seleccione modo de juego");
    modeSelectLabel.setAlignment(Qt::AlignCenter);
    modeSelectLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    modeSelectLayout.addWidget(&modeSelectLabel);

    modeSelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    // Botones de selección de modo
    QPushButton buttonPacifico1("PACIFICO");
    buttonPacifico1.setFixedSize(200, 60);
    buttonPacifico1.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonPacifico1, 0, Qt::AlignCenter);
    
    modeSelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonMultiplayer("MULTIJUGADOR");
    buttonMultiplayer.setFixedSize(200, 60);
    buttonMultiplayer.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonMultiplayer, 0, Qt::AlignCenter);

    modeSelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonPacifico2("COMPETITIVO");
    buttonPacifico2.setFixedSize(200, 60);
    buttonPacifico2.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonPacifico2, 0, Qt::AlignCenter);
    modeSelectLayout.addSpacing(20); // Añadir espaciado entre los botones


    QPushButton buttonModeSalir("REGRESAR");
    buttonModeSalir.setFixedSize(200, 60);
    buttonModeSalir.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonModeSalir, 0, Qt::AlignCenter);
    modeSelectLayout.addStretch();

    modeSelectWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    modeSelectWindow.resize(1400, 800);

    QObject::connect(&buttonModeSalir, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(0);
    });

    QObject::connect(&buttonJugar, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(3);
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                       VENTANA DE SELECCIONAR DIFICULTAD PACIFICO                                |
    //+-------------------------------------------------------------------------------------------------+
    QWidget difficultySelectWindow;
    QVBoxLayout difficultySelectLayout(&difficultySelectWindow); // Layout vertical

    difficultySelectLayout.addSpacing(270);
    difficultySelectLayout.setSpacing(5);

    // Etiqueta
    QLabel difficultySelectLabel("Seleccione la dificultad");
    difficultySelectLabel.setAlignment(Qt::AlignCenter);
    difficultySelectLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    difficultySelectLayout.addWidget(&difficultySelectLabel);

    difficultySelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    // Botones de selección de dificultad
    QPushButton buttonFacil("FACIL");
    buttonFacil.setFixedSize(200, 60);
    buttonFacil.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonFacil, 0, Qt::AlignCenter);

    difficultySelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonIntermedio("INTERMEDIO");
    buttonIntermedio.setFixedSize(200, 60);
    buttonIntermedio.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonIntermedio, 0, Qt::AlignCenter);

    difficultySelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDificil("DIFICIL");
    buttonDificil.setFixedSize(200, 60);
    buttonDificil.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonDificil, 0, Qt::AlignCenter);

    difficultySelectLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDifficultySalir("REGRESAR");
    buttonDifficultySalir.setFixedSize(200, 60);
    buttonDifficultySalir.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonDifficultySalir, 0, Qt::AlignCenter);
    difficultySelectLayout.addStretch();

    difficultySelectWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    difficultySelectWindow.resize(1400, 800);

    QObject::connect(&buttonDifficultySalir, &QPushButton::clicked, [&](){
        difficultySelectWindow.hide();
        modeSelectWindow.show();
    });

    // Acción al seleccionar un modo
    auto showDifficultyWindow = [&]() {
        stackedWidget.setCurrentIndex(4);
    };
    

    QObject::connect(&buttonPacifico1, &QPushButton::clicked, showDifficultyWindow);

    // seleccionar ventana de multijugador
    QObject::connect(&buttonMultiplayer, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(9);
    });
    QObject::connect(&buttonPacifico2, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(16);
    });
        
    //+-------------------------------------------------------------------------------------------------+
    //|                                      ventanas en el stack                                       |
    //+-------------------------------------------------------------------------------------------------+
    stackedWidget.addWidget(&window);                   // Índice 0:
    stackedWidget.addWidget(&creditWindow);             // Índice 1: 
    stackedWidget.addWidget(&instructionWindow);        // Índice 2: 
    stackedWidget.addWidget(&modeSelectWindow);         // Índice 3: 
    stackedWidget.addWidget(&difficultySelectWindow);   // Índice 4:
    stackedWidget.show();
    window.resize(1650, 950);
    window.show();

    //+-------------------------------------------------------------------------------------------------+
    //|                            VENTANA DE MODO DE JUEGO FACIL                                       |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindow;
    QGridLayout gameLayout;
    gameWindow.setLayout(&gameLayout);
    gameWindow.setStyleSheet("background-image: url(InterfaceImages/h.png);");

    QPixmap backImage("InterfaceImages/lucky.png"); // Ruta actualizada a la imagen predeterminada///////////////
    
    // Instancia de la clase Memory
    Memory memoryGame(16); // Suponiendo que el constructor toma el número total de elementos
    int pairsFound = 0;  // varible que va contando las parejas encontradas 

    // Cargar imágenes para las cartas
    QVector<QPixmap> images;
    for (int i = 1; i <= 8; ++i) {

        QPixmap pixmap(QString("PlanetImages/image%1.png").arg(i));
        if (pixmap.isNull()) {

            qDebug() << "Failed to load image:" << i;
        }

        images.push_back(pixmap);
    }

    // Crear botones y asignar imágenes basadas en la matriz de Memory
    QVector<QPushButton*> buttons(16);
    QVector<int> flippedIndices; // Almacena los índices de las cartas volteadas
    int flippedCount = 0; // Cuenta las cartas que se han volteado

    // Función para reiniciar el juego
    auto resetGame = [&]() {
        memoryGame.fillMatrix();
        pairsFound = 0;

        for (auto &button : buttons) {
            button->setVisible(true);
            button->setIcon(QIcon(backImage));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    for (int i = 0; i < 16; ++i) {
        buttons[i] = new QPushButton(&gameWindow); 
        buttons[i]->setFixedSize(100, 100);
        buttons[i]->setStyleSheet("background-color: white;");
        buttons[i]->setIcon(QIcon(backImage)); 
        buttons[i]->setIconSize(QSize(96, 96));
        buttons[i]->setProperty("flipped", false); // Inicializa la propiedad 'flipped'
        // Calcula la fila y la columna basada en el índice lineal
        int row = i / 4;
        int col = i % 4;

        // Añade el botón al layout
        gameLayout.addWidget(buttons[i], row, col);

        // Conectar el evento clicked a una función lambda que maneja la lógica del juego
        QObject::connect(buttons[i], &QPushButton::clicked, [&, i]() {
            if (flippedCount < 2 && !buttons[i]->property("flipped").toBool()) {
                // Muestra la imagen
                long imageIndex = memoryGame.get(i);
                buttons[i]->setIcon(QIcon(images[imageIndex % images.size()]));
                buttons[i]->setIconSize(QSize(96, 96));
                buttons[i]->setProperty("flipped", true);
                flippedIndices.push_back(i);
                flippedCount++;


                // Si hay dos cartas volteadas, verifica si hacen match
                if (flippedCount == 2) {
                    int firstCardIndex = flippedIndices[0];
                    int secondCardIndex = flippedIndices[1];

                    // Verifica si las dos cartas seleccionadas hacen match
                    bool match = memoryGame.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttons[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttons[firstCardIndex]->setEnabled(false);
                            buttons[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttons[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttons[secondCardIndex]->setEnabled(false);
                            buttons[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndices.clear();
                            flippedCount = 0;
                            pairsFound++; // Incrementa el contador de parejas encontradas

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFound == images.size()) { 
                                // Muestra la ventana de felicitaciones
                                resetGame();
                                stackedWidget.setCurrentIndex(8);
                            }
                        });
                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttons[firstCardIndex]->setIcon(QIcon(backImage)); // Restablece la imagen de fondo
                            buttons[firstCardIndex]->setProperty("flipped", false);
                            buttons[secondCardIndex]->setIcon(QIcon(backImage)); // Restablece la imagen de fondo
                            buttons[secondCardIndex]->setProperty("flipped", false);
                            flippedIndices.clear();
                            flippedCount = 0;
                        });
                    }
                }
            }

            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCount == 2) {
                for (auto &button : buttons) {
                    button->setEnabled(false);
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttons) {
                        // Solo reactiva los botones que no están emparejados
                        if (!button->property("matched").toBool()) {
                            button->setEnabled(true);
                        }
                    }
                });
            }
        });
    }

    QObject::connect(&buttonFacil, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(5); 
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                          VENTANA DE MODO DE JUEGO INTERMEDIO                                    |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowIntermediate;
    QGridLayout gameLayoutIntermediate;
    gameWindowIntermediate.setLayout(&gameLayoutIntermediate);
    gameWindowIntermediate.setStyleSheet("background-image: url(InterfaceImages/b.png);");

    QPixmap backImageInter("InterfaceImages/luckygreen.png");


    Memory memoryGameIntermediate(24); 
    int pairsFoundIntermediate = 0; 

    // Cargar imágenes para las cartas en modo intermedio
    QVector<QPixmap> imagesIntermediate;
    for (int i = 1; i <= 12; ++i) {  // Ahora necesitas 12 imágenes diferentes para 24 cartas
        QPixmap pixmap(QString("SpaceshipTheme/image%1.jpg").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesIntermediate.push_back(pixmap);
    }   

    // Crear botones y asignar imágenes basadas en la matriz de Memory para modo intermedio
    QVector<QPushButton*> buttonsIntermediate(24);
    QVector<int> flippedIndicesIntermediate; // Almacena los índices de las cartas volteadas en modo intermedio
    int flippedCountIntermediate = 0; // Cuenta las cartas que se han volteado en modo intermedio
    
    
    // Función para reiniciar el juego en modo intermedio
    auto resetGameIntermediate = [&]() {
        memoryGameIntermediate.fillMatrix(); // Reinicia la matriz
        pairsFoundIntermediate = 0;

        for (auto &button : buttonsIntermediate) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageInter));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    for (int i = 0; i < 24; ++i) {
        
        buttonsIntermediate[i] = new QPushButton(&gameWindowIntermediate);
        buttonsIntermediate[i]->setFixedSize(110, 110);
        buttonsIntermediate[i]->setStyleSheet("background-color: white;");
        buttonsIntermediate[i]->setIcon(QIcon(backImageInter)); 
        buttonsIntermediate[i]->setIconSize(QSize(105, 105));
        buttonsIntermediate[i]->setProperty("flipped", false);
        int row = i / 6;  //  matriz de 6x4
        int col = i % 6;  //  matriz de 6x4

        gameLayoutIntermediate.addWidget(buttonsIntermediate[i], row, col);

        QObject::connect(buttonsIntermediate[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountIntermediate < 2 && !buttonsIntermediate[i]->property("flipped").toBool()) {
                long imageIndex = memoryGameIntermediate.get(i);
                buttonsIntermediate[i]->setIcon(QIcon(imagesIntermediate[imageIndex % imagesIntermediate.size()]));
                buttonsIntermediate[i]->setIconSize(QSize(105, 105));
                buttonsIntermediate[i]->setProperty("flipped", true);
                flippedIndicesIntermediate.push_back(i);
                flippedCountIntermediate++;

                if (flippedCountIntermediate == 2) {
                    int firstCardIndex = flippedIndicesIntermediate[0];
                    int secondCardIndex = flippedIndicesIntermediate[1];
                    bool match = memoryGameIntermediate.verify(firstCardIndex, secondCardIndex);


                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsIntermediate[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsIntermediate[firstCardIndex]->setEnabled(false);
                            buttonsIntermediate[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsIntermediate[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsIntermediate[secondCardIndex]->setEnabled(false);
                            buttonsIntermediate[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesIntermediate.clear();
                            flippedCountIntermediate = 0;
                            pairsFoundIntermediate++; // Incrementa el contador de parejas encontradas

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundIntermediate == imagesIntermediate.size()) {
                                // Muestra la ventana de felicitaciones
                                stackedWidget.setCurrentIndex(8);
                                resetGameIntermediate();
                            }
                        });

                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsIntermediate[firstCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsIntermediate[firstCardIndex]->setProperty("flipped", false);
                            buttonsIntermediate[secondCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsIntermediate[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesIntermediate.clear();
                            flippedCountIntermediate = 0;
                        });
                    }
                }
            }

            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountIntermediate == 2) {
                for (auto &button : buttonsIntermediate) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttonsIntermediate) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }
    gameWindowIntermediate.setWindowTitle("Memory Game - Modo Intermedio");
    gameWindowIntermediate.resize(1650, 950);
    
    QObject::connect(&buttonIntermedio, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(6);
    });
    
    //+-------------------------------------------------------------------------------------------------+
    //|                             VENTANA DE MODO DE JUEGO DIFICIL                                    |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowHard;
    QGridLayout gameLayoutHard;
    gameWindowHard.setLayout(&gameLayoutHard);
    gameWindowHard.setStyleSheet("background-image: url(InterfaceImages/blue2.jpg);");

    QPixmap backImageHard("InterfaceImages/luckyblue.png"); 
    Memory memoryGameHard(30); // 30 elementos para una matriz de 5x6
    int pairsFoundHard = 0;

    // Cargar imágenes para las cartas en modo difícil
    QVector<QPixmap> imagesHard;
    for (int i = 1; i <= 15; ++i) {
        QPixmap pixmap(QString("SpaceImages/image%1.png").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesHard.push_back(pixmap);
    }

    // Crear botones y asignar imágenes basadas en la matriz de Memory para modo difícil
    QVector<QPushButton*> buttonsHard(30);
    QVector<int> flippedIndicesHard;
    int flippedCountHard = 0;

    auto resetGameHard = [&]() {
        memoryGameHard.fillMatrix(); // Reinicia la matriz
        pairsFoundHard = 0;

        for (auto &button : buttonsHard) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageHard));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    for (int i = 0; i < 30; ++i) {
        buttonsHard[i] = new QPushButton();
        buttonsHard[i]->setFixedSize(100, 100);
        buttonsHard[i]->setStyleSheet("background-color: white;");
        buttonsHard[i]->setIcon(QIcon(backImageHard)); 
        buttonsHard[i]->setIconSize(QSize(95, 95));
        buttonsHard[i]->setProperty("flipped", false);
        int row = i / 6 + 1;  // +1 para dejar espacio para el título
        int col = i % 6;

        gameLayoutHard.addWidget(buttonsHard[i], row, col);

        QObject::connect(buttonsHard[i], &QPushButton::clicked, [&, i]() {

            if (flippedCountHard < 2 && !buttonsHard[i]->property("flipped").toBool()) {
                long imageIndex = memoryGameHard.get(i);
                buttonsHard[i]->setIcon(QIcon(imagesHard[imageIndex % imagesHard.size()]));
                buttonsHard[i]->setIconSize(QSize(95, 95));
                buttonsHard[i]->setProperty("flipped", true);
                flippedIndicesHard.push_back(i);
                flippedCountHard++;

                if (flippedCountHard == 2) {
                    int firstCardIndex = flippedIndicesHard[0];
                    int secondCardIndex = flippedIndicesHard[1];
                    bool match = memoryGameHard.verify(firstCardIndex, secondCardIndex);


                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsHard[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsHard[firstCardIndex]->setEnabled(false);
                            buttonsHard[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsHard[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsHard[secondCardIndex]->setEnabled(false);
                            buttonsHard[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesHard.clear();
                            flippedCountHard = 0;
                            pairsFoundHard++; // Incrementa el contador de parejas encontradas

                            if (pairsFoundHard == 15) { 
                                // Muestra la ventana de felicitaciones
                                stackedWidget.setCurrentIndex(8);
                                resetGameHard();
                            }
                        });

                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsHard[firstCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsHard[firstCardIndex]->setProperty("flipped", false);
                            buttonsHard[secondCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsHard[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesHard.clear();
                            flippedCountHard = 0;
                        });
                    }
                }
            }

            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountHard == 2) {
                for (auto &button : buttonsHard) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttonsHard) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }


        });
    }
    gameWindowHard.setWindowTitle("Memory Game - Modo Difícil");
    gameWindowHard.resize(1650, 950); // Ajusta el tamaño de la ventana según sea necesario
    gameWindowHard.show();

    stackedWidget.addWidget(&gameWindowHard);
    QObject::connect(&buttonDificil, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(7); 
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                                  VENTANA DE FELICITACIONES                                      |
    //+-------------------------------------------------------------------------------------------------+
    QWidget congratulationsWindow;
    QVBoxLayout *congratulationsLayout = new QVBoxLayout(&congratulationsWindow); // Layout vertical principal para la ventana de felicitación

    // Etiqueta de felicitación
    QLabel *congratulationsLabel = new QLabel("FIN DEL JUEGO");
    congratulationsLabel->setAlignment(Qt::AlignCenter);
    congratulationsLabel->setStyleSheet("background: transparent; font-size: 60px; color: white;");
    congratulationsLayout->addWidget(congratulationsLabel, 0, Qt::AlignCenter); // Alinea la etiqueta al centro

    // Estilo de los botones
    QString congratulationsButtonStyle = "font-size: 26px; background-color: #4CAF50; border-radius: 10px; color: white; padding: 10px;";

    // Layout horizontal para los botones
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch(); // Empuja los botones hacia el centro

    // Botón para volver a jugar
    QPushButton *buttonReplay = new QPushButton("Volver a Jugar");
    buttonReplay->setFixedSize(250, 75);
    buttonReplay->setStyleSheet(congratulationsButtonStyle);
    buttonsLayout->addWidget(buttonReplay, 0, Qt::AlignCenter);

    // Añadir un espaciador entre los botones para aumentar la separación
    buttonsLayout->addSpacing(50); // Ajusta el valor '50' según sea necesario para la separación deseada

    // Botón para salir del juego
    QPushButton *buttonExit = new QPushButton("Salir del Juego");
    buttonExit->setFixedSize(250, 75);
    buttonExit->setStyleSheet(congratulationsButtonStyle);
    buttonsLayout->addWidget(buttonExit, 0, Qt::AlignCenter);

    buttonsLayout->addStretch(); // Empuja los botones hacia el centro

    // Añadir el layout de botones al layout principal
    congratulationsLayout->addLayout(buttonsLayout);

    // Conectar el botón de salir con la acción de cerrar la aplicación
    QObject::connect(buttonExit, &QPushButton::clicked, &QApplication::quit);

    // Conectar el botón de volver a jugar con la acción de mostrar la ventana principal
    QObject::connect(buttonReplay, &QPushButton::clicked, [&]() {
        congratulationsWindow.hide(); // Oculta la ventana de felicitaciones
        stackedWidget.setCurrentIndex(0); // Cambia a la ventana principal en el QStackedWidget
    });

    // Configuración final de la ventana de felicitación
    congratulationsWindow.setWindowTitle("¡Victoria!");
    congratulationsWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);"); // Asegúrate de que la ruta de la imagen sea correcta
    congratulationsWindow.resize(1650, 950); // Establece el mismo tamaño que la ventana de instrucciones

    //+-------------------------------------------------------------------------------------------------+
    //|                 VENTANA DE SELECCIONAR DIFICULTAD PARA MODO MULTIJUGADOR                        |
    //+-------------------------------------------------------------------------------------------------+
    QWidget difficultySelectMultiplayerWindow;
    QVBoxLayout difficultySelectMultiplayerLayout(&difficultySelectMultiplayerWindow); // Layout vertical

    difficultySelectMultiplayerLayout.addSpacing(270);
    difficultySelectMultiplayerLayout.setSpacing(5);

    // Etiqueta
    QLabel difficultySelectMultiplayerLabel("Seleccione la dificultad");
    difficultySelectMultiplayerLabel.setAlignment(Qt::AlignCenter);
    difficultySelectMultiplayerLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    difficultySelectMultiplayerLayout.addWidget(&difficultySelectMultiplayerLabel);

    difficultySelectMultiplayerLayout.addSpacing(20); // Añadir espaciado entre los botones

    // Botones de selección de dificultad para multijugador
    QPushButton buttonFacilMultiplayer("FACIL");
    buttonFacilMultiplayer.setFixedSize(200, 60);
    buttonFacilMultiplayer.setStyleSheet(buttonStyle);
    difficultySelectMultiplayerLayout.addWidget(&buttonFacilMultiplayer, 0, Qt::AlignCenter);

    difficultySelectMultiplayerLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonIntermedioMultiplayer("INTERMEDIO");
    buttonIntermedioMultiplayer.setFixedSize(200, 60);
    buttonIntermedioMultiplayer.setStyleSheet(buttonStyle);
    difficultySelectMultiplayerLayout.addWidget(&buttonIntermedioMultiplayer, 0, Qt::AlignCenter);

    difficultySelectMultiplayerLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDificilMultiplayer("DIFICIL");
    buttonDificilMultiplayer.setFixedSize(200, 60);
    buttonDificilMultiplayer.setStyleSheet(buttonStyle);
    difficultySelectMultiplayerLayout.addWidget(&buttonDificilMultiplayer, 0, Qt::AlignCenter);
    
    difficultySelectMultiplayerLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDifficultyMultiplayerSalir("REGRESAR");
    buttonDifficultyMultiplayerSalir.setFixedSize(200, 60);
    buttonDifficultyMultiplayerSalir.setStyleSheet(buttonStyle);
    difficultySelectMultiplayerLayout.addWidget(&buttonDifficultyMultiplayerSalir, 0, Qt::AlignCenter);

    
    difficultySelectMultiplayerLayout.addStretch();

    difficultySelectMultiplayerWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    difficultySelectMultiplayerWindow.resize(1400, 800);

    QObject::connect(&buttonDifficultyMultiplayerSalir, &QPushButton::clicked, [&](){
        difficultySelectMultiplayerWindow.hide();
        modeSelectWindow.show();
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                       VENTANA DE MODO DE JUEGO FACIL MULTIJUGADOR                               |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowMultiplayer;
    QVBoxLayout mainLayoutMul;
    QGridLayout gameMultiplayerLayout;

    // Ajustar el espaciado vertical entre los elementos del layout
    gameMultiplayerLayout.setVerticalSpacing(75);

    // Ajustar los márgenes del layout (opcional)
    gameMultiplayerLayout.setContentsMargins(10, 10, 10, 10);


    QLabel currentPlayerLabel("TURNO DEL JUGADOR 1");
    currentPlayerLabel.setAlignment(Qt::AlignCenter);
    currentPlayerLabel.setStyleSheet("font-size: 40px; color: white;");
    mainLayoutMul.addWidget(&currentPlayerLabel);

    mainLayoutMul.addLayout(&gameMultiplayerLayout);
    gameWindowMultiplayer.setLayout(&mainLayoutMul);
    gameWindowMultiplayer.setStyleSheet("background-image: url(InterfaceImages/h.png);");


    // Variables adicionales para el juego multijugador
    int currentPlayer = 1;
    int scorePlayer1 = 0, scorePlayer2 = 0;

    // Instancia de la clase Memory
    Memory memoryGameMulEasy(16); 
    int pairsFoundMulEasy = 0; 

    // Cargar imágenes para las cartas
    QVector<QPixmap> imagesMulEasy;
    for (int i = 1; i <= 8; ++i) {

        QPixmap pixmap(QString("PlanetImages/image%1.png").arg(i));
        if (pixmap.isNull()) {

            qDebug() << "Failed to load image:" << i;
        }

        imagesMulEasy.push_back(pixmap);
    }

    // Crear botones y asignar imágenes basadas en la matriz de Memory
    QVector<QPushButton*> buttonsMulEasy(16);
    QVector<int> flippedIndicesMulEasy; 
    int flippedCountMulEasy = 0; 

    // Función para reiniciar el juego
    auto resetGameMulEasy = [&]() {
        memoryGameMulEasy.fillMatrix();
        pairsFoundMulEasy = 0;
        scorePlayer1 = 0;
        scorePlayer2 = 0;

        for (auto &button : buttonsMulEasy) {
            button->setVisible(true);
            button->setIcon(QIcon(backImage));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };
    // SUBVENTANA PARA MOSTRAR GANADORES 
    QWidget resultWindow;
    resultWindow.setStyleSheet("background-image: url(InterfaceImages/h.png);");

    QVBoxLayout resultLayout;
    resultWindow.setLayout(&resultLayout);

    QLabel *resultLabel = new QLabel;
    resultLabel->setAlignment(Qt::AlignCenter);
    resultLabel->setStyleSheet("font-size: 80px; color: white; background-color: transparent;");
    resultLayout.addWidget(resultLabel);

    for (int i = 0; i < 16; ++i) {
        buttonsMulEasy[i] = new QPushButton(&gameWindowMultiplayer); // Asegúrate de crear el botón con 'new'
        buttonsMulEasy[i]->setFixedSize(100, 100);
        buttonsMulEasy[i]->setStyleSheet("background-color: white;");
        buttonsMulEasy[i]->setIcon(QIcon(backImage)); 
        buttonsMulEasy[i]->setIconSize(QSize(96, 96));
        buttonsMulEasy[i]->setProperty("flipped", false); // Inicializa la propiedad 'flipped'
        // Calcula la fila y la columna basada en el índice lineal
        int row = i / 4 + 1; // Ajustamos la fila para dejar espacio para el QLabel
        int col = i % 4;
        gameMultiplayerLayout.addWidget(buttonsMulEasy[i], row, col);   
        // Añade el botón al layout
        //gameMultiplayerLayout.addWidget(buttonsMulEasy[i], row, col);

        // Conectar el evento clicked a una función lambda que maneja la lógica del juego
        QObject::connect(buttonsMulEasy[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountMulEasy < 2 && !buttonsMulEasy[i]->property("flipped").toBool()) {
                // Muestra la imagen
                long imageIndex = memoryGameMulEasy.get(i);
                buttonsMulEasy[i]->setIcon(QIcon(imagesMulEasy[imageIndex % imagesMulEasy.size()]));
                buttonsMulEasy[i]->setIconSize(QSize(96, 96));
                buttonsMulEasy[i]->setProperty("flipped", true);
                flippedIndicesMulEasy.push_back(i);
                flippedCountMulEasy++;

                // Si hay dos cartas volteadas, verifica si hacen match
                if (flippedCountMulEasy == 2) {
                    int firstCardIndex = flippedIndicesMulEasy[0];
                    int secondCardIndex = flippedIndicesMulEasy[1];

                    // Verifica si las dos cartas seleccionadas hacen match
                    bool match = memoryGameMulEasy.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulEasy[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulEasy[firstCardIndex]->setEnabled(false);
                            buttonsMulEasy[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsMulEasy[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulEasy[secondCardIndex]->setEnabled(false);
                            buttonsMulEasy[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesMulEasy.clear();
                            flippedCountMulEasy = 0;
                            pairsFoundMulEasy++; // Incrementa el contador de parejas encontradas
                            
                            if (currentPlayer == 1) scorePlayer1++;
                            else scorePlayer2++;

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundMulEasy == imagesMulEasy.size()) { 

                                QString winnerMessage;
                                if (scorePlayer1 > scorePlayer2) winnerMessage = "¡JUGADOR 1 HA GANADO!";
                                else if (scorePlayer2 > scorePlayer1) winnerMessage = "¡jUGADOR 2 HA CANADO!";
                                else winnerMessage = "¡EMPATE!";

                                resultLabel->setText(winnerMessage);
                                stackedWidget.setCurrentIndex(11); // Cambiar a la ventana de resultados

                                // Cambiar a la ventana de felicitaciones después de unos segundos
                                QTimer::singleShot(1500, [&](){ 
                                    stackedWidget.setCurrentIndex(8); // Cambiar a la ventana de felicitaciones
                                    resetGameMulEasy();
                                });
                            }
                        });
                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulEasy[firstCardIndex]->setIcon(QIcon(backImage));
                            buttonsMulEasy[firstCardIndex]->setProperty("flipped", false);
                            buttonsMulEasy[secondCardIndex]->setIcon(QIcon(backImage));
                            buttonsMulEasy[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesMulEasy.clear();
                            flippedCountMulEasy = 0;
                            // currentPlayer = (currentPlayer == 1) ? 2 : 1;
                            // currentPlayerLabel.setText(QString("TURNO DEL JUGADOR %1").arg(currentPlayer));
                            // Cambia el jugador solo si no encuentran una pareja
                            currentPlayer = (currentPlayer == 1) ? 2 : 1;
                            currentPlayerLabel.setText(QString("TURNO DEL JUGADOR %1").arg(currentPlayer));
                
                        });
                    }
                }
            }
            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountMulEasy == 2) {
                for (auto &button : buttonsMulEasy) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttonsMulEasy) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }
    QObject::connect(&buttonFacilMultiplayer, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(10);
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                       VENTANA DE MODO DE JUEGO INTERMEDIO MULTIJUGADOR                          |
    //+-------------------------------------------------------------------------------------------------+

    QWidget gameWindowMultiplayerIntermediate;
    QVBoxLayout mainLayoutMulIntermediate;
    QGridLayout gameMultiplayerLayoutIntermediate;

    gameMultiplayerLayoutIntermediate.setVerticalSpacing(50);
    gameMultiplayerLayoutIntermediate.setContentsMargins(10, 10, 10, 10);

    QLabel currentPlayerLabelIntermediate("TURNO DEL JUGADOR 1");
    currentPlayerLabelIntermediate.setAlignment(Qt::AlignCenter);
    currentPlayerLabelIntermediate.setStyleSheet("font-size: 40px; color: white;");
    mainLayoutMulIntermediate.addWidget(&currentPlayerLabelIntermediate);

    mainLayoutMulIntermediate.addLayout(&gameMultiplayerLayoutIntermediate);
    gameWindowMultiplayerIntermediate.setLayout(&mainLayoutMulIntermediate);
    gameWindowMultiplayerIntermediate.setStyleSheet("background-image: url(InterfaceImages/b.png);");

    int currentPlayerIntermediate = 1;
    int scorePlayer1Intermediate = 0, scorePlayer2Intermediate = 0;

    Memory memoryGameMulIntermediate(24); // 6x4 matriz
    int pairsFoundMulIntermediate = 0;

    QVector<QPixmap> imagesMulIntermediate;

    for (int i = 1; i <= 12; ++i) {
        
        QPixmap pixmap(QString("SpaceshipTheme/image%1.jpg").arg(i));

        if (pixmap.isNull()) {

            qDebug() << "Failed to load image:" << i;
        }

        imagesMulIntermediate.push_back(pixmap);
    }

    QVector<QPushButton*> buttonsMulIntermediate(24);
    QVector<int> flippedIndicesMulIntermediate;
    int flippedCountMulIntermediate = 0;

    auto resetGameMulIntermediate = [&]() {
        memoryGameMulIntermediate.fillMatrix();
        pairsFoundMulIntermediate = 0;
        scorePlayer1Intermediate = 0;
        scorePlayer2Intermediate = 0;

        for (auto &button : buttonsMulIntermediate) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageInter));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    // SUBVENTANA PARA MOSTRAR GANADORES 
    QWidget resultWindowInterMulti;
    resultWindowInterMulti.setStyleSheet("background-image: url(InterfaceImages/b.png);");

    QVBoxLayout resultInterMulLayout;
    resultWindowInterMulti.setLayout(&resultInterMulLayout);

    QLabel *resulInterMultLabel = new QLabel;
    resulInterMultLabel->setAlignment(Qt::AlignCenter);
    resulInterMultLabel->setStyleSheet("font-size: 80px; color: white; background-color: transparent;");
    resultInterMulLayout.addWidget(resulInterMultLabel);

    for (int i = 0; i < 24; ++i) {
        buttonsMulIntermediate[i] = new QPushButton(&gameWindowMultiplayerIntermediate);
        buttonsMulIntermediate[i]->setFixedSize(110, 110);
        buttonsMulIntermediate[i]->setStyleSheet("background-color: white;");
        buttonsMulIntermediate[i]->setIcon(QIcon(backImageInter)); 
        buttonsMulIntermediate[i]->setIconSize(QSize(105, 105));
        buttonsMulIntermediate[i]->setProperty("flipped", false);
        int row = i / 6 + 1;
        int col = i % 6;
        gameMultiplayerLayoutIntermediate.addWidget(buttonsMulIntermediate[i], row, col);

        QObject::connect(buttonsMulIntermediate[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountMulIntermediate < 2 && !buttonsMulIntermediate[i]->property("flipped").toBool()) {
                // Muestra la imagen
                long imageIndex = memoryGameMulIntermediate.get(i);
                buttonsMulIntermediate[i]->setIcon(QIcon(imagesMulIntermediate[imageIndex % imagesMulIntermediate.size()]));
                buttonsMulIntermediate[i]->setIconSize(QSize(105, 105));
                buttonsMulIntermediate[i]->setProperty("flipped", true);
                flippedIndicesMulIntermediate.push_back(i);
                flippedCountMulIntermediate++;

                // Si hay dos cartas volteadas, verifica si hacen match
                if (flippedCountMulIntermediate == 2) {
                    int firstCardIndex = flippedIndicesMulIntermediate[0];
                    int secondCardIndex = flippedIndicesMulIntermediate[1];

                    bool match = memoryGameMulIntermediate.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulIntermediate[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulIntermediate[firstCardIndex]->setEnabled(false);
                            buttonsMulIntermediate[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsMulIntermediate[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulIntermediate[secondCardIndex]->setEnabled(false);
                            buttonsMulIntermediate[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesMulIntermediate.clear();
                            flippedCountMulIntermediate = 0;
                            pairsFoundMulIntermediate++; // Incrementa el contador de parejas encontradas
                            if (currentPlayerIntermediate == 1) scorePlayer1Intermediate++;
                            else scorePlayer2Intermediate++;

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundMulIntermediate == imagesMulIntermediate.size()) { // Ajuste para 24 cartas
                                QString winnerMessage;
                                if (scorePlayer1Intermediate > scorePlayer2Intermediate) winnerMessage = "¡JUGADOR 1 HA GANADO!";
                                else if (scorePlayer2Intermediate > scorePlayer1Intermediate) winnerMessage = "¡JUGADOR 2 HA GANADO!";
                                else winnerMessage = "¡EMPATE!";

                                resulInterMultLabel->setText(winnerMessage);
                                stackedWidget.setCurrentIndex(13); // Cambiar a la ventana de resultados

                                // Cambiar a la ventana de felicitaciones después de unos segundos
                                QTimer::singleShot(1500, [&](){ 
                                    stackedWidget.setCurrentIndex(8); // Cambiar a la ventana de felicitaciones
                                    resetGameMulIntermediate();
                                });
                            }
                        });
                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulIntermediate[firstCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsMulIntermediate[firstCardIndex]->setProperty("flipped", false);
                            buttonsMulIntermediate[secondCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsMulIntermediate[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesMulIntermediate.clear();
                            flippedCountMulIntermediate = 0;

                            // Cambia el jugador si no encuentran una pareja
                            currentPlayerIntermediate = (currentPlayerIntermediate == 1) ? 2 : 1;
                            currentPlayerLabelIntermediate.setText(QString("TURNO DEL JUGADOR %1").arg(currentPlayerIntermediate));
                        });
                    }
                }
            }

            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountMulIntermediate == 2) {
                for (auto &button : buttonsMulIntermediate) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttonsMulIntermediate) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }


    QObject::connect(&buttonIntermedioMultiplayer, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(12);
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                       VENTANA DE MODO DE JUEGO DIFÍCIL MULTIJUGADOR                             |
    //+-------------------------------------------------------------------------------------------------+

    QWidget gameWindowMultiplayerHard;
    QVBoxLayout mainLayoutMulHard;
    QGridLayout gameMultiplayerLayoutHard;

    gameMultiplayerLayoutHard.setVerticalSpacing(50);
    gameMultiplayerLayoutHard.setContentsMargins(10, 10, 10, 10);

    QLabel currentPlayerLabelHard("TURNO DEL JUGADOR 1");
    currentPlayerLabelHard.setAlignment(Qt::AlignCenter);
    currentPlayerLabelHard.setStyleSheet("font-size: 40px; color: white;");
    mainLayoutMulHard.addWidget(&currentPlayerLabelHard);

    mainLayoutMulHard.addLayout(&gameMultiplayerLayoutHard);
    gameWindowMultiplayerHard.setLayout(&mainLayoutMulHard);
    gameWindowMultiplayerHard.setStyleSheet("background-image: url(InterfaceImages/blue2.jpg);");

    int currentPlayerHard = 1;
    int scorePlayer1Hard = 0, scorePlayer2Hard = 0;

    Memory memoryGameMulHard(30);
    int pairsFoundMulHard = 0;

    QVector<QPixmap> imagesMulHard;

    for (int i = 1; i <= 15; ++i) {
        QPixmap pixmap(QString("SpaceImages/image%1.png").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesMulHard.push_back(pixmap);
    }

    QVector<QPushButton*> buttonsMulHard(30);
    QVector<int> flippedIndicesMulHard;
    int flippedCountMulHard = 0;

    auto resetGameMulHard = [&]() {
        memoryGameMulHard.fillMatrix();
        pairsFoundMulHard = 0;
        scorePlayer1Hard = 0;
        scorePlayer2Hard = 0;

        for (auto &button : buttonsMulHard) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageHard));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    // Subventana para mostrar ganadores
    QWidget resultWindowHardMulti;
    resultWindowHardMulti.setStyleSheet("background-image: url(InterfaceImages/blue2.jpg);");

    QVBoxLayout resultHardMulLayout;
    resultWindowHardMulti.setLayout(&resultHardMulLayout);

    QLabel *resultHardMultLabel = new QLabel;
    resultHardMultLabel->setAlignment(Qt::AlignCenter);
    resultHardMultLabel->setStyleSheet("font-size: 80px; color: white; background-color: transparent;");
    resultHardMulLayout.addWidget(resultHardMultLabel);

    for (int i = 0; i < 30; ++i) {
        buttonsMulHard[i] = new QPushButton(&gameWindowMultiplayerHard);
        buttonsMulHard[i]->setFixedSize(100, 100);
        buttonsMulHard[i]->setStyleSheet("background-color: white;");
        buttonsMulHard[i]->setIcon(QIcon(backImageHard));
        buttonsMulHard[i]->setIconSize(QSize(95, 95));
        buttonsMulHard[i]->setProperty("flipped", false);
        int row = i / 6;
        int col = i % 6;
        gameMultiplayerLayoutHard.addWidget(buttonsMulHard[i], row, col);

        QObject::connect(buttonsMulHard[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountMulHard < 2 && !buttonsMulHard[i]->property("flipped").toBool()) {
                // Muestra la imagen
                long imageIndex = memoryGameMulHard.get(i);
                buttonsMulHard[i]->setIcon(QIcon(imagesMulHard[imageIndex % imagesMulHard.size()]));
                buttonsMulHard[i]->setIconSize(QSize(95, 95));
                buttonsMulHard[i]->setProperty("flipped", true);
                flippedIndicesMulHard.push_back(i);
                flippedCountMulHard++;

                // Si hay dos cartas volteadas, verifica si hacen match
                if (flippedCountMulHard == 2) {
                    int firstCardIndex = flippedIndicesMulHard[0];
                    int secondCardIndex = flippedIndicesMulHard[1];

                    // Verifica si las dos cartas seleccionadas hacen match
                    bool match = memoryGameMulHard.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulHard[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulHard[firstCardIndex]->setEnabled(false);
                            buttonsMulHard[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsMulHard[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsMulHard[secondCardIndex]->setEnabled(false);
                            buttonsMulHard[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesMulHard.clear();
                            flippedCountMulHard = 0;
                            pairsFoundMulHard++; // Incrementa el contador de parejas encontradas

                            // Incrementa el puntaje del jugador actual
                            if (currentPlayerHard == 1) scorePlayer1Hard++;
                            else scorePlayer2Hard++;

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundMulHard == 15) {
                                QString winnerMessage;
                                if (scorePlayer1Hard > scorePlayer2Hard) winnerMessage = "¡JUGADOR 1 HA GANADO!";
                                else if (scorePlayer2Hard > scorePlayer1Hard) winnerMessage = "¡JUGADOR 2 HA GANADO!";
                                else winnerMessage = "¡EMPATE!";

                                resultHardMultLabel->setText(winnerMessage);
                                stackedWidget.setCurrentIndex(15); // Cambiar a la ventana de resultados

                                // Cambiar a la ventana de felicitaciones después de unos segundos
                                QTimer::singleShot(1500, [&](){ 
                                    stackedWidget.setCurrentIndex(8); // Cambiar a la ventana de felicitaciones
                                    resetGameMulHard();
                                });
                            }
                        });
                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(2000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsMulHard[firstCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsMulHard[firstCardIndex]->setProperty("flipped", false);
                            buttonsMulHard[secondCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsMulHard[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesMulHard.clear();
                            flippedCountMulHard = 0;
                            currentPlayerHard = (currentPlayerHard == 1) ? 2 : 1;
                            currentPlayerLabelHard.setText(QString("TURNO DEL JUGADOR %1").arg(currentPlayerHard));
                        });
                    }
                }
            }

            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountMulHard == 2) {
                for (auto &button : buttonsMulHard) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(2000, [&]() {
                    for (auto &button : buttonsMulHard) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }

    QObject::connect(&buttonDificilMultiplayer, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(14); 
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                 VENTANA DE SELECCIONAR DIFICULTAD PARA MODO COMPETITIVO                         |
    //+-------------------------------------------------------------------------------------------------+
    QWidget difficultySelectCompetitiveWindow;
    QVBoxLayout difficultySelectCompetitiveLayout(&difficultySelectCompetitiveWindow); // Layout vertical
   
    difficultySelectCompetitiveLayout.setSpacing(5);
    difficultySelectCompetitiveLayout.addSpacing(270);

    // Etiqueta
    QLabel difficultySelectCompetitiveLabel("Seleccione la dificultad");
    difficultySelectCompetitiveLabel.setAlignment(Qt::AlignCenter);
    difficultySelectCompetitiveLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    difficultySelectCompetitiveLayout.addWidget(&difficultySelectCompetitiveLabel);

    difficultySelectCompetitiveLayout.addSpacing(20); // Añadir espaciado entre los botones

    // Botones de selección de dificultad para competitivo
    QPushButton buttonFacilCompetitive("FACIL");
    buttonFacilCompetitive.setFixedSize(200, 60);
    buttonFacilCompetitive.setStyleSheet(buttonStyle);
    difficultySelectCompetitiveLayout.addWidget(&buttonFacilCompetitive, 0, Qt::AlignCenter);

    difficultySelectCompetitiveLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonIntermedioCompetitive("INTERMEDIO");
    buttonIntermedioCompetitive.setFixedSize(200, 60);
    buttonIntermedioCompetitive.setStyleSheet(buttonStyle);
    difficultySelectCompetitiveLayout.addWidget(&buttonIntermedioCompetitive, 0, Qt::AlignCenter);

    difficultySelectCompetitiveLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDificilCompetitive("DIFICIL");
    buttonDificilCompetitive.setFixedSize(200, 60);
    buttonDificilCompetitive.setStyleSheet(buttonStyle);
    difficultySelectCompetitiveLayout.addWidget(&buttonDificilCompetitive, 0, Qt::AlignCenter);

    difficultySelectCompetitiveLayout.addSpacing(20); // Añadir espaciado entre los botones

    QPushButton buttonDifficultyCompetitiveSalir("REGRESAR");
    buttonDifficultyCompetitiveSalir.setFixedSize(200, 60);
    buttonDifficultyCompetitiveSalir.setStyleSheet(buttonStyle);
    difficultySelectCompetitiveLayout.addWidget(&buttonDifficultyCompetitiveSalir, 0, Qt::AlignCenter);
    difficultySelectCompetitiveLayout.addStretch();

    difficultySelectCompetitiveWindow.setStyleSheet("background-image: url(InterfaceImages/homeDef.jpg);");
    difficultySelectCompetitiveWindow.resize(1400, 800);

    // Conexiones de los botones
    QObject::connect(&buttonDifficultyCompetitiveSalir, &QPushButton::clicked, [&](){
        difficultySelectCompetitiveWindow.hide();
        modeSelectWindow.show(); 
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                            VENTANA DE MODO FACIL COMPETITIVO                                    |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowCompetitive;
    QGridLayout gameLayoutCompetitive(&gameWindowCompetitive);
    gameWindowCompetitive.setStyleSheet("background-image: url(InterfaceImages/h.png);");
    gameLayoutCompetitive.setVerticalSpacing(75);
    gameLayoutCompetitive.setContentsMargins(10, 10, 10, 10);
    const int totalPairs = 8;
    QLabel timerLabelCompetitive("TIME : 50");
    timerLabelCompetitive.setAlignment(Qt::AlignCenter);
    timerLabelCompetitive.setStyleSheet("font-size: 40px; color: white; background-color: transparent;");
    gameLayoutCompetitive.addWidget(&timerLabelCompetitive, 0, 0, 1, 4, Qt::AlignCenter);

    // Subventana para mostrar resultados
    QWidget resultWindowCompetitive;
    resultWindowCompetitive.setStyleSheet("background-image: url(InterfaceImages/h.png);"); // Aplica el mismo fondo
    QVBoxLayout resultLayoutCompetitive(&resultWindowCompetitive);
    QLabel resultLabelCompetitive;
    resultLabelCompetitive.setAlignment(Qt::AlignCenter);
    resultLabelCompetitive.setStyleSheet("font-size: 40px; color: white;");
    resultLayoutCompetitive.addWidget(&resultLabelCompetitive);

    QTimer timerCompetitive;
    timerCompetitive.setInterval(1000);
    int timeLeftCompetitive = 50;
    int pairsFoundCompetitive = 0;
    QVector<QPixmap> imagesEasyComp;

    QVector<QWidget*> spacerWidgets(16);

    for (int i = 1; i <= 8; ++i) {
        QPixmap pixmap(QString("PlanetImages/image%1.png").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesEasyComp.push_back(pixmap);
    }

    QVector<QPushButton*> buttonsCompetitive(16); // Ajusta el número de botones según tu juego
    QVector<int> flippedIndicesCompetitive;
    int flippedCountCompetitive = 0;
    
    auto resetGameCompetitive = [&]() {
        memoryGame.fillMatrix(); 
        timeLeftCompetitive = 50; // Restablece el tiempo
        timerLabelCompetitive.setText("TIME : 50"); // Restablece el texto del cronómetro
        pairsFoundCompetitive = 0; // Restablece el contador de parejas encontradas

        for (auto &button : buttonsCompetitive) {
            button->setVisible(true);
            button->setIcon(QIcon(backImage));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    QObject::connect(&timerCompetitive, &QTimer::timeout, [&]() {
        timeLeftCompetitive--;
        timerLabelCompetitive.setText(QString("TIME : %1").arg(timeLeftCompetitive));

        if (timeLeftCompetitive == 0) {
            timerCompetitive.stop();
            if (pairsFoundCompetitive == totalPairs) {
                resultLabelCompetitive.setText("¡Felicidades, ganaste!");
            } else {
                resultLabelCompetitive.setText(QString("Buen intento, parejas encontradas: %1").arg(pairsFoundCompetitive));
            }

            stackedWidget.setCurrentIndex(18); // Cambia a la ventana de resultados

            QTimer::singleShot(3000, [&](){ 
                resetGameCompetitive();
                stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
            });
        }
    });

    for (int i = 0; i < 16; ++i) {
        buttonsCompetitive[i] = new QPushButton(&gameWindowCompetitive);
        buttonsCompetitive[i]->setFixedSize(100, 100);
        buttonsCompetitive[i]->setStyleSheet("background-color: white;");
        buttonsCompetitive[i]->setIcon(QIcon(backImage)); 
        buttonsCompetitive[i]->setIconSize(QSize(96, 96));
        buttonsCompetitive[i]->setProperty("flipped", false);
        int row = i / 4 + 1;
        int col = i % 4;
        gameLayoutCompetitive.addWidget(buttonsCompetitive[i], row, col);


        QObject::connect(buttonsCompetitive[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountCompetitive < 2 && !buttonsCompetitive[i]->property("flipped").toBool()) {
                long imageIndex = memoryGame.get(i); 
                buttonsCompetitive[i]->setIcon(QIcon(imagesEasyComp[imageIndex % imagesEasyComp.size()]));
                buttonsCompetitive[i]->setIconSize(QSize(96, 96));
                buttonsCompetitive[i]->setProperty("flipped", true);
                flippedIndicesCompetitive.push_back(i);
                flippedCountCompetitive++;

                // Si hay dos cartas volteadas, verifica si hacen match
                if (flippedCountCompetitive == 2) {
                    int firstCardIndex = flippedIndicesCompetitive[0];
                    int secondCardIndex = flippedIndicesCompetitive[1];

                    // Verifica si las dos cartas seleccionadas hacen match
                    bool match = memoryGame.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        // Si hacen match, espera 1 segundo antes de hacerlas desaparecer
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            // Hacer los botones transparentes y desactivarlos
                            buttonsCompetitive[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsCompetitive[firstCardIndex]->setEnabled(false);
                            buttonsCompetitive[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsCompetitive[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsCompetitive[secondCardIndex]->setEnabled(false);
                            buttonsCompetitive[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesCompetitive.clear();
                            flippedCountCompetitive = 0;
                            pairsFoundCompetitive++;
                            
                            if (pairsFoundCompetitive == totalPairs) {
                                timerCompetitive.stop();
                                resultLabelCompetitive.setText("¡Felicidades, ganaste!");
                                stackedWidget.setCurrentIndex(18); // Cambia a la ventana de resultados

                                QTimer::singleShot(3000, [&](){ 
                                    resetGameCompetitive();
                                    stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
                                });
                            }
                        });

                    } else {
                        // Si no hacen match, inicia un temporizador para voltear las cartas boca abajo después de 2 segundos
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsCompetitive[firstCardIndex]->setIcon(QIcon(backImage));
                            buttonsCompetitive[firstCardIndex]->setProperty("flipped", false);
                            buttonsCompetitive[secondCardIndex]->setIcon(QIcon(backImage));
                            buttonsCompetitive[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesCompetitive.clear();
                            flippedCountCompetitive = 0;
                        });
                    }
                }
            }
            // Deshabilita temporalmente todos los botones para evitar que se volteen más de dos cartas
            else if (flippedCountCompetitive == 2) {
                for (auto &button : buttonsCompetitive) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(800, [&]() {
                    for (auto &button : buttonsCompetitive) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }

    QObject::connect(&buttonFacilCompetitive, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(17); 
        timeLeftCompetitive = 50; // Restablece el tiempo cada vez que se inicia el juego
        timerLabelCompetitive.setText("TIME : 50"); // Restablece el texto del cronómetro
        timerCompetitive.start();
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                            VENTANA DE MODO INTERMEDIO COMPETITIVO                               |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowInterCompetitive;
    QGridLayout gameLayoutInterCompetitive(&gameWindowInterCompetitive);
    gameWindowInterCompetitive.setStyleSheet("background-image: url(InterfaceImages/b.png);");
    gameLayoutInterCompetitive.setVerticalSpacing(75);
    gameLayoutInterCompetitive.setContentsMargins(10, 10, 10, 10);
    const int totalPairsInterCompetitive = 12;

    QLabel timerLabelInterCompetitive("TIME : 1:20");
    timerLabelInterCompetitive.setAlignment(Qt::AlignCenter);
    timerLabelInterCompetitive.setStyleSheet("font-size: 40px; color: white; background-color: transparent;");
    gameLayoutInterCompetitive.addWidget(&timerLabelInterCompetitive, 0, 0, 1, 6, Qt::AlignCenter);

    // Subventana para mostrar resultados
    QWidget resultWindowInterCompetitive;
    resultWindowInterCompetitive.setStyleSheet("background-image: url(InterfaceImages/b.png);");
    QVBoxLayout resultLayoutInterCompetitive(&resultWindowInterCompetitive);
    QLabel resultLabelInterCompetitive;
    resultLabelInterCompetitive.setAlignment(Qt::AlignCenter);
    resultLabelInterCompetitive.setStyleSheet("font-size: 40px; color: white;");
    resultLayoutInterCompetitive.addWidget(&resultLabelInterCompetitive);

    QTimer timerInterCompetitive;
    timerInterCompetitive.setInterval(1000);
    int timeLeftInterCompetitive = 80;
    int pairsFoundInterCompetitive = 0;

    // Carga de imágenes
    QVector<QPixmap> imagesInterComp;

    for (int i = 1; i <= 12; ++i) {
        QPixmap pixmap(QString("SpaceshipTheme/image%1.jpg").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesInterComp.push_back(pixmap);
    }

    // Crear botones para el juego
    QVector<QPushButton*> buttonsInterCompetitive(24); 
    QVector<int> flippedIndicesInterCompetitive;
    int flippedCountInterCompetitive = 0;

    auto resetGameInterCompetitive = [&]() {
        memoryGameIntermediate.fillMatrix();
        timeLeftInterCompetitive = 80; // Restablece el tiempo
        timerLabelInterCompetitive.setText("TIME : 1:20"); // Restablece el texto del cronómetro
        pairsFoundInterCompetitive = 0; // Restablece el contador de parejas encontradas

        for (auto &button : buttonsInterCompetitive) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageInter));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;"); // Restablece el estilo del botón
            button->setProperty("matched", false); // Elimina la marca de emparejado
        }
    };

    QObject::connect(&timerInterCompetitive, &QTimer::timeout, [&]() {
        timeLeftInterCompetitive--;
        int minutes = timeLeftInterCompetitive / 60;
        int seconds = timeLeftInterCompetitive % 60;
        timerLabelInterCompetitive.setText(QString("TIME : %1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));

        if (timeLeftInterCompetitive == 0) {
            timerInterCompetitive.stop();
            if (pairsFoundInterCompetitive == totalPairsInterCompetitive) {
                resultLabelInterCompetitive.setText("¡Felicidades, ganaste!");
            } else {
                resultLabelInterCompetitive.setText(QString("Perdiste, parejas encontradas: %1").arg(pairsFoundInterCompetitive));
            }
            stackedWidget.setCurrentIndex(20); // Cambia a la ventana de resultados

            QTimer::singleShot(3000, [&](){ 
                resetGameInterCompetitive();
                stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
            });
        }
    });


    for (int i = 0; i < 24; ++i) {
        buttonsInterCompetitive[i] = new QPushButton(&gameWindowInterCompetitive);
        buttonsInterCompetitive[i]->setFixedSize(110, 110);
        buttonsInterCompetitive[i]->setStyleSheet("background-color: white;");
        buttonsInterCompetitive[i]->setIcon(QIcon(backImageInter)); 
        buttonsInterCompetitive[i]->setIconSize(QSize(105, 105));
        buttonsInterCompetitive[i]->setProperty("flipped", false);
        int row = i / 6;
        int col = i % 6;

        gameLayoutInterCompetitive.addWidget(buttonsInterCompetitive[i], row + 1, col);

        QObject::connect(buttonsInterCompetitive[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountInterCompetitive < 2 && !buttonsInterCompetitive[i]->property("flipped").toBool()) {
                long imageIndex = memoryGameIntermediate.get(i);
                buttonsInterCompetitive[i]->setIcon(QIcon(imagesInterComp[imageIndex % imagesInterComp.size()]));
                buttonsInterCompetitive[i]->setIconSize(QSize(105, 105));
                buttonsInterCompetitive[i]->setProperty("flipped", true);
                flippedIndicesInterCompetitive.push_back(i);
                flippedCountInterCompetitive++;

                if (flippedCountInterCompetitive == 2) {
                    int firstCardIndex = flippedIndicesInterCompetitive[0];
                    int secondCardIndex = flippedIndicesInterCompetitive[1];

                    bool match = memoryGameIntermediate.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsInterCompetitive[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsInterCompetitive[firstCardIndex]->setEnabled(false);
                            buttonsInterCompetitive[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsInterCompetitive[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsInterCompetitive[secondCardIndex]->setEnabled(false);
                            buttonsInterCompetitive[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesInterCompetitive.clear();
                            flippedCountInterCompetitive = 0;
                            pairsFoundInterCompetitive++;

                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundInterCompetitive == totalPairsInterCompetitive) {
                                timerInterCompetitive.stop();
                                resultLabelInterCompetitive.setText("¡Felicidades, ganaste!");
                                stackedWidget.setCurrentIndex(20); // Cambia a la ventana de resultados

                                QTimer::singleShot(3000, [&](){ 
                                    resetGameInterCompetitive();
                                    stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
                                });
                            }
                        });
                    } else {
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsInterCompetitive[firstCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsInterCompetitive[firstCardIndex]->setProperty("flipped", false);
                            buttonsInterCompetitive[secondCardIndex]->setIcon(QIcon(backImageInter));
                            buttonsInterCompetitive[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesInterCompetitive.clear();
                            flippedCountInterCompetitive = 0;
                        });
                    }
                }
            } else if (flippedCountInterCompetitive == 2) {
                for (auto &button : buttonsInterCompetitive) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(800, [&]() {
                    for (auto &button : buttonsInterCompetitive) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }

    QObject::connect(&buttonIntermedioCompetitive, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(19);
        timeLeftInterCompetitive = 80; // Restablece el tiempo
        timerLabelInterCompetitive.setText("TIME : 1:20"); // Restablece el texto del cronómetro
        timerInterCompetitive.start(); 
    });

    //+-------------------------------------------------------------------------------------------------+
    //|                                VENTANA DE MODO DIFÍCIL COMPETITIVO                              |
    //+-------------------------------------------------------------------------------------------------+
    QWidget gameWindowHardCompetitive;
    QGridLayout gameLayoutHardCompetitive(&gameWindowHardCompetitive);
    gameWindowHardCompetitive.setStyleSheet("background-image: url(InterfaceImages/blue2.jpg);");
    gameLayoutHardCompetitive.setVerticalSpacing(50);
    gameLayoutHardCompetitive.setContentsMargins(10, 10, 10, 10);
    const int totalPairsHardCompetitive = 15;

    // Cronómetro
    QLabel timerLabelHardCompetitive("TIME : 1:50");
    timerLabelHardCompetitive.setAlignment(Qt::AlignCenter);
    timerLabelHardCompetitive.setStyleSheet("font-size: 40px; color: white; background-color: transparent;");
    gameLayoutHardCompetitive.addWidget(&timerLabelHardCompetitive, 0, 0, 1, 6, Qt::AlignCenter);

    // Subventana para mostrar resultados
    QWidget resultWindowHardCompetitive;
    resultWindowHardCompetitive.setStyleSheet("background-image: url(InterfaceImages/blue2.jpg);");
    QVBoxLayout resultLayoutHardCompetitive(&resultWindowHardCompetitive);
    QLabel resultLabelHardCompetitive;
    resultLabelHardCompetitive.setAlignment(Qt::AlignCenter);
    resultLabelHardCompetitive.setStyleSheet("font-size: 40px; color: white;");
    resultLayoutHardCompetitive.addWidget(&resultLabelHardCompetitive);

    QTimer timerHardCompetitive;
    timerHardCompetitive.setInterval(1000);
    int timeLeftHardCompetitive = 110;
    int pairsFoundHardCompetitive = 0;

    // Carga de imágenes
    QVector<QPixmap> imagesHardComp;
    for (int i = 1; i <= 15; ++i) { // Necesitas 15 imágenes diferentes para 30 cartas
        QPixmap pixmap(QString("SpaceImages/image%1.png").arg(i));
        if (pixmap.isNull()) {
            qDebug() << "Failed to load image:" << i;
        }
        imagesHardComp.push_back(pixmap);
    }

    // Crear botones para el juego
    QVector<QPushButton*> buttonsHardCompetitive(30);
    QVector<int> flippedIndicesHardCompetitive;
    int flippedCountHardCompetitive = 0;

    auto resetGameHardCompetitive = [&]() {
        memoryGameHard.fillMatrix();
        timeLeftHardCompetitive = 110;
        timerLabelHardCompetitive.setText("TIME : 1:50");
        pairsFoundHardCompetitive = 0;

        for (auto &button : buttonsHardCompetitive) {
            button->setVisible(true);
            button->setIcon(QIcon(backImageHard));
            button->setProperty("flipped", false);
            button->setEnabled(true);
            button->setStyleSheet("background-color: white;");
            button->setProperty("matched", false);
        }
    };

    QObject::connect(&timerHardCompetitive, &QTimer::timeout, [&]() {
        timeLeftHardCompetitive--;
         int minutes = timeLeftHardCompetitive / 60;
        int seconds = timeLeftHardCompetitive % 60;
        timerLabelHardCompetitive.setText(QString("TIME : %1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));

        if (timeLeftHardCompetitive == 0) {
            timerHardCompetitive.stop();
            if (pairsFoundHardCompetitive == totalPairsHardCompetitive) {
                resultLabelHardCompetitive.setText("¡Felicidades, ganaste!");
            } else {
                resultLabelHardCompetitive.setText(QString("Perdiste, parejas encontradas: %1").arg(pairsFoundHardCompetitive));
            }
            stackedWidget.setCurrentIndex(22); // Cambia a la ventana de resultados

            QTimer::singleShot(3000, [&](){ 
                resetGameHardCompetitive();
                stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
            });
        }
    });

    for (int i = 0; i < 30; ++i) {
        buttonsHardCompetitive[i] = new QPushButton(&gameWindowHardCompetitive);
        buttonsHardCompetitive[i]->setFixedSize(100, 100); // Ajusta el tamaño de los botones
        buttonsHardCompetitive[i]->setStyleSheet("background-color: white;");
        buttonsHardCompetitive[i]->setIcon(QIcon(backImageHard)); 
        buttonsHardCompetitive[i]->setIconSize(QSize(95, 95));
        buttonsHardCompetitive[i]->setProperty("flipped", false);
        int row = i / 6 + 1;
        int col = i % 6;
        gameLayoutHardCompetitive.addWidget(buttonsHardCompetitive[i], row + 1, col);

        QObject::connect(buttonsHardCompetitive[i], &QPushButton::clicked, [&, i]() {
            if (flippedCountHardCompetitive < 2 && !buttonsHardCompetitive[i]->property("flipped").toBool()) {
                long imageIndex = memoryGameHard.get(i); // Asegúrate de que memoryGameHard es tu instancia de la clase Memory
                buttonsHardCompetitive[i]->setIcon(QIcon(imagesHardComp[imageIndex % imagesHardComp.size()]));
                buttonsHardCompetitive[i]->setIconSize(QSize(95, 95));
                buttonsHardCompetitive[i]->setProperty("flipped", true);
                flippedIndicesHardCompetitive.push_back(i);
                flippedCountHardCompetitive++;

                if (flippedCountHardCompetitive == 2) {
                    int firstCardIndex = flippedIndicesHardCompetitive[0];
                    int secondCardIndex = flippedIndicesHardCompetitive[1];

                    bool match = memoryGameHard.verify(firstCardIndex, secondCardIndex);

                    if (match) {
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsHardCompetitive[firstCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsHardCompetitive[firstCardIndex]->setEnabled(false);
                            buttonsHardCompetitive[firstCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            buttonsHardCompetitive[secondCardIndex]->setStyleSheet("background-color: transparent; border: none;");
                            buttonsHardCompetitive[secondCardIndex]->setEnabled(false);
                            buttonsHardCompetitive[secondCardIndex]->setProperty("matched", true); // Marca el botón como emparejado

                            flippedIndicesHardCompetitive.clear();
                            flippedCountHardCompetitive = 0;
                            pairsFoundHardCompetitive++;


                            // Verifica si se han encontrado todas las parejas
                            if (pairsFoundHardCompetitive == totalPairsHardCompetitive) {
                                timerHardCompetitive.stop();
                                resultLabelHardCompetitive.setText("¡Felicidades, ganaste!");
                                stackedWidget.setCurrentIndex(22); // Cambia a la ventana de resultados

                                QTimer::singleShot(3000, [&](){ 
                                    resetGameHardCompetitive();
                                    stackedWidget.setCurrentIndex(8); // Cambia a la ventana inicial o de selección de modo
                                });
                            }
                        });
                    } else {
                        QTimer::singleShot(1000, [&, firstCardIndex, secondCardIndex]() {
                            buttonsHardCompetitive[firstCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsHardCompetitive[firstCardIndex]->setProperty("flipped", false);
                            buttonsHardCompetitive[secondCardIndex]->setIcon(QIcon(backImageHard));
                            buttonsHardCompetitive[secondCardIndex]->setProperty("flipped", false);
                            flippedIndicesHardCompetitive.clear();
                            flippedCountHardCompetitive = 0;
                        });
                    }
                }
            } else if (flippedCountHardCompetitive == 2) {
                for (auto &button : buttonsHardCompetitive) {
                    if (!button->property("matched").toBool()) {
                        button->setEnabled(false);
                    }
                }
                QTimer::singleShot(800, [&]() {
                    for (auto &button : buttonsHardCompetitive) {
                        if (!button->property("matched").toBool()) {
                            button->setStyleSheet(""); // Restablece el estilo por defecto
                            button->setEnabled(true);  // Reactiva el botón
                        }
                    }
                });
            }
        });
    }

    QObject::connect(&buttonDificilCompetitive, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(21); 
        timeLeftHardCompetitive = 110; // Restablece el tiempo
        timerLabelHardCompetitive.setText("TIME : 1:50"); // Restablece el texto del cronómetro
        timerHardCompetitive.start();
    });


    //+-------------------------------------------------------------------------------------------------+
    //|                                      VENTANAS DEL STACK                                         |
    //+-------------------------------------------------------------------------------------------------+
    stackedWidget.addWidget(&gameWindow);                           // Indice: 5 
    stackedWidget.addWidget(&gameWindowIntermediate);               // Indice: 6 
    stackedWidget.addWidget(&gameWindowHard);                       // Indice: 7
    stackedWidget.addWidget(&congratulationsWindow);                // Indice: 8
    stackedWidget.addWidget(&difficultySelectMultiplayerWindow);    // Indice: 9
    stackedWidget.addWidget(&gameWindowMultiplayer);                // Indice: 10
    stackedWidget.addWidget(&resultWindow);                         // Indice: 11
    stackedWidget.addWidget(&gameWindowMultiplayerIntermediate);    // Indice: 12
    stackedWidget.addWidget(&resultWindowInterMulti);               // Indice: 13
    stackedWidget.addWidget(&gameWindowMultiplayerHard);            // Indice: 14 
    stackedWidget.addWidget(&resultWindowHardMulti);                // Indice: 15
    stackedWidget.addWidget(&difficultySelectCompetitiveWindow);    // Indice: 16
    stackedWidget.addWidget(&gameWindowCompetitive);                // Indice: 17
    stackedWidget.addWidget(&resultWindowCompetitive);              // Indice: 18
    stackedWidget.addWidget(&gameWindowInterCompetitive);           // Indice: 19
    stackedWidget.addWidget(&resultWindowInterCompetitive);         // Indice: 20
    stackedWidget.addWidget(&gameWindowHardCompetitive);            // Indice: 21
    stackedWidget.addWidget(&resultWindowHardCompetitive);          // Indice: 22

    // FIN DEL PROGRAMA 
    return app.exec();
   
}
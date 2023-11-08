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



/**
 * @brief Función principal del programa.
 *
 * @param argc Número de argumentos de línea de comandos.
 * @param argv Argumentos de línea de comandos.
 * @return Retorna un valor entero, el estado de salida de la aplicación.
 */

int main(int argc, char *argv[]) {

    // Listo 
    QApplication app(argc, argv);

    QTimer *timer = new QTimer();

    // Cargar la fuente PixelFont
    int id = QFontDatabase::addApplicationFont("fonts/PixelFont.ttf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(id);
    if (fontFamilies.isEmpty()) {
        qWarning() << "Font not loaded";
    } else {
        QString fontFamily = fontFamilies.at(0);
        QFont pixelFont(fontFamily);
        app.setFont(pixelFont);
    }




    //CREA COSAS IMPORTANTES
   Game *game; 
   Memory *m; 




    // Crear un QStackedWidget para contener todas las ventanas
    QStackedWidget stackedWidget;
    stackedWidget.resize(1400, 800);





/////////////////////////////////////////////////////
    // Ventana principal LISTA 
    QWidget window; 
    QVBoxLayout mainLayout(&window); // Layout vertical principal para la ventana
    mainLayout.setSpacing(5); // Ajusta el espaciado entre los widgets

    mainLayout.addSpacing(270); // Añade un pequeño espacio antes de los botones

    QLabel label("JUEGO DE MEMORIA");
    label.setAlignment(Qt::AlignCenter);
    label.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    mainLayout.addWidget(&label);

    // Modificamos aquí el color del texto de los botones a blanco y otras caracteristicas
    QString buttonStyle = "font-size: 24px; background-color: white; border-radius: 15px; border: 2px solid #333; color: white;";

    QPushButton buttonJugar("JUGAR");
    buttonJugar.setFixedSize(200, 60);
    buttonJugar.setStyleSheet(buttonStyle);

    QPushButton buttonOpciones("INSTRUCCIONES");
    buttonOpciones.setFixedSize(200, 60);
    buttonOpciones.setStyleSheet(buttonStyle);

    QPushButton buttonCreditos("CREDITOS");
    buttonCreditos.setFixedSize(200, 60);
    buttonCreditos.setStyleSheet(buttonStyle);

    QPushButton buttonSalir("SALIR");
    buttonSalir.setFixedSize(200, 60);
    buttonSalir.setStyleSheet(buttonStyle);







/////////////////////////////////////////////////////

    // Ventana de créditos LISTA 
    QWidget creditWindow;
    QVBoxLayout creditLayout(&creditWindow);

    creditLayout.addSpacing(180);
    QLabel creditLabel("CREDITOS \n\n\n Tatiana Paramo Lopez ig: tatsparamo \n\n Isabella Rodriguez Sanchez ig: isaa_rs_\n\n Andres Murillo Murillo ig: andres_murillo_");
    creditLabel.setAlignment(Qt::AlignCenter);
    creditLabel.setStyleSheet("font-size: 24px; background: transparent; color: white;");
    creditLayout.addWidget(&creditLabel);
    
    creditLayout.addSpacing(50);  // Añade un espacio de 50 píxeles antes del botón "Regresar"

    QPushButton backButton("Regresar");
    backButton.setFixedSize(200, 60);
    backButton.setStyleSheet(buttonStyle);
    creditLayout.addWidget(&backButton, 0, Qt::AlignCenter);
    creditLayout.addStretch();

    creditWindow.setStyleSheet("background-image: url(images/space.jpg);");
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
    window.setStyleSheet("background-image: url(images/space.jpg);");




/////////////////////////////////////////////////////
    // Ventana de instrucciones LISTA 
    QWidget instructionWindow;
    QVBoxLayout instructionLayout(&instructionWindow);

    instructionLayout.addSpacing(180);
    QLabel instructionLabel("INSTRUCCIONES \n\n   Haz clic en una carta para mostrarla \n   Haz clic en otra para encontrar una coincidencia \n Si coinciden, quedan descubiertas. Si no, se ocultan de nuevo \n  Objetivo: Empareja todas las cartas en el menor número de intentos \n   Fin:Ganaste cuando todas las cartas estén emparejadas y visibles.");
    instructionLabel.setAlignment(Qt::AlignCenter);
    instructionLabel.setStyleSheet("font-size: 24px; background: transparent; color: white;");
    instructionLayout.addWidget(&instructionLabel);

    instructionLayout.addSpacing(50);  // Añade un espacio de 50 píxeles antes del botón "Regresar"

    QPushButton instructionBackButton("Regresar");
    instructionBackButton.setFixedSize(200, 60);
    instructionBackButton.setStyleSheet(buttonStyle);
    instructionLayout.addWidget(&instructionBackButton, 0, Qt::AlignCenter);
    instructionLayout.addStretch();

    instructionWindow.setStyleSheet("background-image: url(images/space.jpg);");
    instructionWindow.resize(1400, 800); // Tamaño de la ventana de instrucciones

    QObject::connect(&buttonOpciones, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(2);
    });

    QObject::connect(&instructionBackButton, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(0);
    });





/////////////////////////////////////////////////////
    // Ventana de seleccionar modo de juego LISTO 
    QWidget modeSelectWindow;
    QVBoxLayout modeSelectLayout(&modeSelectWindow); // Layout vertical

    modeSelectLayout.addSpacing(180);
    modeSelectLayout.setSpacing(5);

    // Etiqueta
    QLabel modeSelectLabel("Seleccione modo de juego");
    modeSelectLabel.setAlignment(Qt::AlignCenter);
    modeSelectLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    modeSelectLayout.addWidget(&modeSelectLabel);

    // Botones de selección de modo
    QPushButton buttonPacifico1("Pacifico");
    buttonPacifico1.setFixedSize(200, 60);
    buttonPacifico1.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonPacifico1, 0, Qt::AlignCenter);

    QPushButton buttonMultiplayer("Multijugador");
    buttonMultiplayer.setFixedSize(200, 60);
    buttonMultiplayer.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonMultiplayer, 0, Qt::AlignCenter);

    QPushButton buttonPacifico2("Pacifico");
    buttonPacifico2.setFixedSize(200, 60);
    buttonPacifico2.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonPacifico2, 0, Qt::AlignCenter);

    QPushButton buttonModeSalir("Regresar");
    buttonModeSalir.setFixedSize(200, 60);
    buttonModeSalir.setStyleSheet(buttonStyle);
    modeSelectLayout.addWidget(&buttonModeSalir, 0, Qt::AlignCenter);
    modeSelectLayout.addStretch();

    modeSelectWindow.setStyleSheet("background-image: url(images/space.jpg);");
    modeSelectWindow.resize(1400, 800);

    QObject::connect(&buttonModeSalir, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(0);
    });

    // Supongo que quieres mostrar esta ventana de selección de modo cuando se haga clic en el botón "JUGAR"
    QObject::connect(&buttonJugar, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(3);
    });











//////////////////////////////////////////////////////////
    // Ventana de selección de dificultad LISTO 
    QWidget difficultySelectWindow;
    QVBoxLayout difficultySelectLayout(&difficultySelectWindow); // Layout vertical

    difficultySelectLayout.addSpacing(180);
    difficultySelectLayout.setSpacing(5);

    // Etiqueta
    QLabel difficultySelectLabel("Seleccione la dificultad");
    difficultySelectLabel.setAlignment(Qt::AlignCenter);
    difficultySelectLabel.setStyleSheet("background: transparent; font-size: 45px; color: white;");
    difficultySelectLayout.addWidget(&difficultySelectLabel);

    // Botones de selección de dificultad
    QPushButton buttonFacil("Facil");
    buttonFacil.setFixedSize(200, 60);
    buttonFacil.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonFacil, 0, Qt::AlignCenter);

    QPushButton buttonIntermedio("Intermedio");
    buttonIntermedio.setFixedSize(200, 60);
    buttonIntermedio.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonIntermedio, 0, Qt::AlignCenter);

    QPushButton buttonDificil("Dificil");
    buttonDificil.setFixedSize(200, 60);
    buttonDificil.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonDificil, 0, Qt::AlignCenter);

    QPushButton buttonDifficultySalir("Regresar");
    buttonDifficultySalir.setFixedSize(200, 60);
    buttonDifficultySalir.setStyleSheet(buttonStyle);
    difficultySelectLayout.addWidget(&buttonDifficultySalir, 0, Qt::AlignCenter);
    difficultySelectLayout.addStretch();

    difficultySelectWindow.setStyleSheet("background-image: url(images/space.jpg);");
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
    QObject::connect(&buttonMultiplayer, &QPushButton::clicked, showDifficultyWindow);
    QObject::connect(&buttonPacifico2, &QPushButton::clicked, showDifficultyWindow);
    
    










/////////////////////////////////////////////////////
// ESTO ES RELATIVAMENTE PROVISIONAL
    // Acción al seleccionar dificultad 
    auto showEasyWindow = [&]() {
        stackedWidget.setCurrentIndex(4);
        m= new Memory (16); 
        //game = new Game ();
        //game->Gaming(m,1);  
    };
     auto showMedWindow = [&]() {
        stackedWidget.setCurrentIndex(4);
        m= new Memory (24); 
    };
     auto showDifWindow = [&]() {
        stackedWidget.setCurrentIndex(4);
        m= new Memory (30); 
    };
    

    QObject::connect(&buttonFacil, &QPushButton::clicked, showEasyWindow);
    QObject::connect(&buttonIntermedio, &QPushButton::clicked, showMedWindow);
    QObject::connect(&buttonDificil, &QPushButton::clicked, showDifWindow);



    //  connect(ui.miBoton, SIGNAL(buttonClicked()), this, SLOT(miRanura()));




//////////////////////////////////////////////////////////////////////////////////////////////////////////

// PRUEBAS CON EL TIMER 

    // VENTANA DE TIEMPO TIMER PRUEBAS 
    QWidget timerWindow;
    timerWindow.setStyleSheet("background-color: black; border: 2px solid white; border-radius: 10px; padding: 10px;");

    // Usamos QGridLayout en lugar de QVBoxLayout
    QGridLayout timerLayout(&timerWindow);

    QLabel timerLabel("01:00");  // Iniciamos el temporizador en 1 minuto
    timerLabel.setAlignment(Qt::AlignCenter);
    timerLabel.setStyleSheet("color: white; font-size: 30px;");  // Solo color de texto para timerLabel y ajustamos el tamaño de la fuente

    // Agregamos timerLabel al layout en la primera fila y segunda columna
    // Esto lo coloca en la esquina superior derecha del layout
    timerLayout.addWidget(&timerLabel, 0, 1, Qt::AlignTop | Qt::AlignRight);

    // Configura el espacio en la primera columna para que empuje el timerLabel a la derecha
    timerLayout.setColumnStretch(0, 1);
    timerLayout.setColumnStretch(1, 0);


    // 2. Agregar todas las ventanas al QStackedWidget
    stackedWidget.addWidget(&window);              // Índice 0: Ventana principal
    stackedWidget.addWidget(&creditWindow);        // Índice 1: Ventana de créditos
    stackedWidget.addWidget(&instructionWindow);   // Índice 2: Ventana de instrucciones
    stackedWidget.addWidget(&modeSelectWindow);    // Índice 3: Ventana de seleccionar modo de juego
    stackedWidget.addWidget(&difficultySelectWindow); // Índice 4: Ventana de seleccionar dificultad
    stackedWidget.addWidget(&timerWindow);  // Índice 5: Ventana del temporizador

    stackedWidget.show();

    window.resize(1400, 800);
    window.show();


    // EJEMPLO DE TIMER POR CHAT 
    int remainingTime = 60; // 60 segundos = 1 minuto

    QObject::connect(timer, &QTimer::timeout, [&]() {
        remainingTime--;  // Decrementa el tiempo restante.
        int minutes = remainingTime / 60;
        int seconds = remainingTime % 60;

        timerLabel.setText(QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));
        timerLabel.setStyleSheet("background-color: black; color: white; border: 2px solid white; padding: 35px;"); 


        if(remainingTime <= 0) {
            timer->stop();  // Detiene el temporizador cuando se acabe el tiempo.
            // Aquí puedes agregar acciones adicionales cuando el tiempo se acabe, si lo deseas.
        }
    });

    timer->start(1000);  // Inicia el temporizador para que se ejecute cada segundo (1000 milisegundos)

    QObject::connect(&buttonIntermedio, &QPushButton::clicked, [&](){
        remainingTime = 60;  // Restablece el tiempo a 60 segundos.
        timer->start(1000);  // Reinicia el temporizador.
        stackedWidget.setCurrentIndex(5);  // Muestra la ventana del temporizador.
    });











////////////////////////////////////////////////////////////
// VENTANA DE MATRIZ RANDOM GENERADA EN INTERFAZ SE DEBE CAMBIAR Y LIGAR A LA MATRIZ GENERADA POR ABAJO 
    // Ventana del juego
    QWidget gameWindow;
    QGridLayout gameLayout(&gameWindow);
    gameWindow.setStyleSheet("background-image: url(images/space.jpg);");




    // Cargar imágenes para las cartas
    QVector<QPixmap> images;
    for (int i = 1; i <= 8; i++) {
        images.push_back(QPixmap(QString("path_to_images/image%1.jpg").arg(i)));
    }





    // Mezclar las imágenes
    std::random_device rd;
    std::mt19937 g(rd());
    QVector<QPixmap> shuffledImages = images + images; // Duplica las imágenes para tener pares
    std::shuffle(shuffledImages.begin(), shuffledImages.end(), g);



    // Mostrar la imagen cuando se haga clic en una carta
    QVector<QPushButton*> buttons;
    QVector<QPushButton*> flippedButtons; // Almacena las cartas que se han volteado
    QVector<int> flippedIndices; // Almacena los índices de las imágenes de las cartas volteadas
    int flippedCount = 0; // Cuenta las cartas que se han volteado





    QMap<QPushButton*, int> buttonNumbers;
    int number = 0; // Este número representa el ID único de la imagen

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            QPushButton *button = new QPushButton();
            button->setStyleSheet("background-color: black");
            button->setFixedSize(100, 100); // Tamaño de las cartas
            gameLayout.addWidget(button, i, j);
            buttons.push_back(button);
            buttonNumbers[button] = number++; // Asigna un número único a cada botón

            QObject::connect(button, &QPushButton::clicked, [button, &buttonNumbers, &shuffledImages, &flippedButtons, &flippedIndices, &flippedCount]() {
                if (flippedCount < 2) {
                    int buttonNumber = buttonNumbers[button]; // Obtiene el número asociado al botón
                    button->setIcon(QIcon(shuffledImages[buttonNumber]));
                    button->setIconSize(QSize(90, 90)); // Ajusta el tamaño de la imagen al tamaño del botón
                    flippedButtons.push_back(button);
                    flippedIndices.push_back(buttonNumber);
                    flippedCount++;

                    if (flippedCount == 2) {
                        QTimer::singleShot(1000, [&flippedButtons, &flippedIndices, &flippedCount, &shuffledImages]() {
                            if (shuffledImages[flippedIndices[0]] == shuffledImages[flippedIndices[1]]) {
                                // Las cartas hacen match, las ocultamos
                                for (auto &btn : flippedButtons) {
                                    btn->hide();
                                }
                            } else {
                                // Las cartas no hacen match, las volteamos de nuevo
                                for (auto &btn : flippedButtons) {
                                    btn->setIcon(QIcon()); // Quita la imagen, poniendo la carta boca abajo
                                }
                            }
                            flippedButtons.clear();
                            flippedIndices.clear();
                            flippedCount = 0;
                        });
                    }
                }
            });
        }
    }















    // Conectar el botón "Fácil" para mostrar la ventana del juego
    QObject::connect(&buttonFacil, &QPushButton::clicked, [&](){
        stackedWidget.setCurrentIndex(6); // Asume que el índice 6 es para la ventana del juego
    });

    // Agregar la ventana del juego al QStackedWidget
    stackedWidget.addWidget(&gameWindow); // Añade la ventana del juego al QStackedWidget

    return app.exec();
    //return 0; 
}


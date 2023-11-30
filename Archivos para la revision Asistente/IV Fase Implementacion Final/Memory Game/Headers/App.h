/**
 * Memory Game 
 * Grupo 3 (Fco. Arroyo)
 * Tatiana Paramo 
 *  Isabella Rodriguez
 *  Andres Murillo
**/

#ifndef _APP
#define _APP
#include "../Headers/Memory.h"
class App {

    public:
        App();
        void run();
        void setDificult(int);
        void setMode(int);

    private:
        Memory * m; 
        int dificultad; 
        int mode; 

};
#endif

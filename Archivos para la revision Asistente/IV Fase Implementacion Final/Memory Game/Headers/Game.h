#ifndef _GAME
#define _GAME
#include <iostream>
#include "../Headers/Memory.h"
#include <string> 

class Game{
   
    public:
        void Gaming(Memory*, int);
        void pacifico(Memory*);
        void competitivo(Memory*);
        void multijugador(Memory*);
        int timer(); 
        ~Game ();	
};
#endif
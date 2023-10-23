

#ifndef _GAME
#define _GAME
#include <iostream>
#include "Memory.h"
#include <string>
 class Game{
   
   public:
      void Gaming(Memory*, std::string);
      void pacifico(Memory*);
      void competitivo(Memory*);
      void multijugador(Memory*);
      ~Game ();	
      			// Destroy the memory game matrix, free
 };
 #endif
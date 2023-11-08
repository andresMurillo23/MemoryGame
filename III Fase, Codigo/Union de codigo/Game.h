

#ifndef _GAME
#define _GAME
#include <iostream>
#include "Memory.h"
#include <string> 
 class Game{
   
   public:
      void Gaming(Memory*, int);
      void pacifico(Memory*);
      void competitivo(Memory*);
      void multijugador(Memory*);
      void timer(); 
      ~Game ();	// Destroy t
 };
 #endif
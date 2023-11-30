/**
 *  Tatiana Paramo
 *  Isabella Rodriguez
 *  Andres Murillo
 *  (test for memory class)
 *
**/

#include "../Headers/App.h"
#include <iostream>
#include <string>
using namespace std; 

int main( int cantidad, char ** argumentos ) {
   App * app = new App(); 
   app->run(); 
  return 0; 
}
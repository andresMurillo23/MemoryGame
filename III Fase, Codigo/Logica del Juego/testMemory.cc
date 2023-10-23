/**
 *  Tatiana Paramo
 *  Isabella Rodriguez
 *  Andres Murillo
 *  (test for memory class)
 *
 *   gcc -g -o deb testMemory.cc Memory.cc matrix.s 
**/

#include "Game.h"
#include "Memory.h"
#include <iostream>
#include <string>
using namespace std; 

int main( int cantidad, char ** argumentos ) {
   Memory * m;
   m = new Memory(16);
   Game * game;
   game = new Game();
   int input; 
   cout<<"Escriba el modo de juego"<<endl;
   cout<<"1. Pacifico"<<endl; 
   cout<<"2. Competitivo"<<endl; 
   cout<<"3. Multijugador"<<endl; 
   cout<<"4. Salir"<<endl; 
   try{
    cin>>input;
    }catch (const std::invalid_argument& e) {
    std::cerr << "Error: La entrada no es un número válido." << std::endl;
   } 
   if (input==4){
    cout<<"FIN DEL JUEGO"<<endl; 
   }else{
    game->Gaming(m,input);  
   }

}
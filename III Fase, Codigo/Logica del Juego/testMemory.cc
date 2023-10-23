/**
 *  Tatiana Paramo
 *  Isabella Rodriguez
 *  Andres Murillo
 *  (test for memory class)
 *
**/

#include "Game.h"
#include "Memory.h"
#include <iostream>
#include <string>
using namespace std; 

int main( int cantidad, char ** argumentos ) {
   Memory * m;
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
   int dificultad; 
   cout<<"Indique la dificultad del juego"<<endl;
   cout<<"1. Facil"<<endl; 
   cout<<"2. Intermedio"<<endl; 
   cout<<"3. Dificil"<<endl; 
   cout<<"4. Salir"<<endl; 
   try{
    cin>>dificultad;
    }catch (const std::invalid_argument& e) {
    std::cerr << "Error: La entrada no es un número válido." << std::endl;
   } 
   switch(dificultad){
    case 1: 
    m = new Memory(16); 
    break; 
    case 2:
    m = new Memory(24); 
    break; 
    case 3:
    m = new Memory(30); 
    break; 
    case 4:
    cout<<"Saliendo del juego"<<endl; 
    break; 
   }
   if(input==4){
    cout<<"Saliendo del juego"<<endl;
   }else{
    game->Gaming(m, input); 
   }

}
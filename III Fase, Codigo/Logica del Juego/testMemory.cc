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
   string input; 
   cout<<"Escriba el modo de juego"<<endl;
   try{
    cin>>input;
    }catch (const std::invalid_argument& e) {
    std::cerr << "Error: La entrada no es un número válido." << std::endl;
   } 
   
   game->Gaming(m,input);  



   //m->allSet( 0 );
 
   //  m->set( 1, 1);
   //  m->set( 2, 2);
   // m->set( 3, 3);
   // m->set( 4, 4);
   //  m->set( 5, 5);
   // m->set( 6, 6);
   // m->set( 7, 7);
   //  m->set( 8, 8);
   // m->set( 9, 9);
   // m->set( 10, 10);
   //  m->set( 11,11);
   // m->set( 12, 12);
   // m->set( 13, 13);
   //  m->set( 14, 14);
   // m->set( 15, 15);

  //  m->print();
  //  int x = 0;
  //  int y= 0 ; 
  //  cout<<"ponga x"<<endl;
  //  cin>>x;
  //    cout<<"ponga y"<<endl;
  //  cin>>y;
  // // int w = m->get(x);
  //  int w = m->verify(x,y);
  //  cout<<w<<endl; 
   

}
/**
 *  Tatiana Paramo
 *  Isabella Rodriguez
 *  Andres Murillo
 *  Ejemplo de una clase con interacción de métodos en ensamblador
 *
 *
 *   Compile:  g++ -g testMemory.cc Memory.cc matrix.s Game.cc App.cc -o testMemory.out
 *
**/

#include <iostream>
#include "../Headers/Memory.h"
#include <random>
#include <algorithm>
#include <vector>
using namespace std; 

/**
 *  Interface to assembly routines, inform the linker to search this names in other files
**/
extern "C" long init( int);					// row, col
extern "C" void destroy( long *);				// addr
extern "C" void eleset( long *, int, int );		// addr, posR, posC, value
extern "C" long eleget( long *, int);			// addr, posR, posC
extern "C" long posverify( long, long);         // posx, posy

/**
 * Memory constructor of size elements
 *  
**/
Memory::Memory( int size) {
   this->matrix = (long *) init(size);	
   if ( 0 == this->matrix) {
        exit( 1 );
   }
   this->size = size;
 fillMatrix(); 
//   printf( "vector = 0x%x\n", this->vector);
}


/**
 *
 *  Memory destructor, assembly routine calls free method
 *
**/
Memory::~Memory() {
   printf( "Calling destructor\n" );
   destroy(  this->matrix);
}

/**
 *   Set a specific position to a value
**/
void Memory::set( int pos, long value ) {
   if ( pos >=0 && pos < this->size ) {
      eleset(  this->matrix, pos, value );
   }

}



/**
 *   Get the matrix to init value
**/
long Memory::get( int pos ) {
   long rv = 0; 
      if ( pos >=0 && pos < this->size ) {
      rv = eleget( this->matrix, pos);
   }

   return rv;

}


/**
 *   Print the matrix
**/

void Memory::print() {
    if (this->size == 16) {
        for (int r = 0; r < this->size; r++) {
            if(this->get(r)==20){
                cout<< "[X]";
            }else{
                cout<< "[]";
            }
            //cout << this->get(r) << " ";
            if (r == 3 || r == 7 || r == 11) {
                cout << "\n" << endl;
            }
        }
        cout << endl;
    } else if (this->size == 24) {
        for (int r = 0; r < this->size; r++) {
             if(this->get(r)==20){
                 cout<< "[X]";
            }else{
                cout<< "[]";
            }
            if (r == 5 || r == 11 || r == 17) {
                cout << "\n" << endl;
            }
        }
        cout << endl;
    } else if (this->size == 30) {
        for (int r = 0; r < this->size; r++) {
           if(this->get(r)==20){
                cout<< "[X]";
            }else{
                cout<< "[]";
            }
            if (r == 5 || r == 11 || r == 17 || r == 23) {
                cout << "\n" << endl;
            }
        }
        cout << endl;
    }
}


/**
 *   verifica si las posiciones son iguales 
**/
long Memory::verify(int x,int y){
     long result = 0; 
     if (x<= this->size){
        if(y<= this->size){
            result= posverify(this->get(x),this->get(y)); 
        }
     }
     if (result == 1){
        this->set(x, 20);
        this->set(y, 20);
     }
     return result; 
}
/**
 *   llena la matriz con numeros aleatorios 
**/ 
void Memory::fillMatrix(){
     int aux = this->size/2; 
     int count=0; 
     vector<int> num;
    for (int i = 0; i < aux; i++) {
        num.push_back(i);
    }
    // Mezclar el vector de números de forma aleatoria
    random_device rd;
    mt19937 g(rd());
    shuffle(num.begin(), num.end(), g);
    

 // Llenar la matriz con números aleatorios
    int shuffVec=0; 
    int j= 0;   
    int c= 0; 
    while(count<=this->size){

        if(count< aux){
           
            this->set(count, num[j]); 
            if(j==(aux-1)){
                shuffVec=1;
            }
            j++; 
        
        }else{
             if(shuffVec){
            random_device rd;
            mt19937 g(rd());
            shuffle(num.begin(), num.end(), g);
            shuffVec=0; 
            
            }
           
            this->set(count, num[c]); 
            c++; 
        }
        
        count++; 
    }
}  
/**
 *   Verifica si ya la matriz esta completamente llena por el usuario 
**/
int Memory::completeMatrix(){
    int result =0; 
    for (int i = 0; i < size; i++) {
        if(matrix[i]==20){
            result++;
        }
    }
    if(result == size){
        result =1;
    }
    else{
        result =0;
    }
    return result; 
}

void Memory::resetGame() {
    fillMatrix(); // Llama a fillMatrix para rellenar la matriz con nuevos valores
}
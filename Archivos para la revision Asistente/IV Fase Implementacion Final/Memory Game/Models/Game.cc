#include "../Headers/Game.h"
#include <iostream> 
#include <string>
#include <sstream>
#include <chrono>
#include <thread> 
using namespace std;
using namespace std::this_thread; 
using namespace std::chrono; 

/**
 * Constructor Game
 *@param matrix, es la matriz del juego 
 *@param mode, es el tipo de juego que desea el usuario 
 *  
**/
void Game::Gaming(Memory* matrix, int mode){

    if(mode == 1){

        pacifico(matrix);
        
    } else {

        if(mode == 2){
           // timer(); 
            competitivo(matrix);

        } else {

            if(mode == 3) {
                multijugador(matrix);
            }
        }
    }

}
/**
 * Meetodo logico del juego en modo pacifico 
 *  
**/
void Game::pacifico(Memory * matrix){
    int posx = 0;
    int posy = 0; 
    int res = 2;

    int resultado = matrix->completeMatrix(); 
    while(!resultado){
        cout << "DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if(res){

            cout << "Muy bien, son iguales" << endl;

        }else{

            cout << "Vuelva a intentar" << endl; 

        }
        matrix->print(); 
        resultado = matrix->completeMatrix();
    }

    cout << "Fin partida" << endl; 
}
/**
 * Timer del modo competitivo 
 *  
**/
int Game::timer(){
    int segundo =59; 
    int minuto=0; 
    while(1==1){
    //   system("clear"); 
    //   cout<<"                                                       Timer"<<endl; 
    //     cout<< "                                                         " <<minuto<<":"<<segundo<<endl; 
        sleep_for(seconds(1));   
        segundo--; 
        if(segundo==0){
            minuto--;
            segundo = 59; 
        }
        }
        return segundo; 
}
/**
 * Metodo logico del juego en modo competitivo
 *  
**/
void Game::competitivo(Memory * matrix){
    //aca es con el timer hay que modificar eso
    int posx = 0;
    int posy = 0; 
    int res=2;
    int resultado = matrix->completeMatrix(); 
    
    int segundo =59; 
    int minuto=5; 
    while(!resultado){  
        cout << "DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 
        if(res) {
          
            cout << "Muy bien, son iguales" << endl;
        } else {
         
            cout<<"Vuelva a intentar"<<endl; 

        }  
        matrix->print(); 
        resultado = matrix->completeMatrix(); 
    }

    cout<<"Fin partida"<<endl; 

}
/**
 * Metodo logico del juego en modo multijugador 
 *  
**/
void Game::multijugador(Memory * matrix){

    //variables locales; son puros counters 
    int posx = 0;
    int posy = 0; 
    int res=2;
    int countJ1= 0;
    int countJ2=0;  
    int resultado = matrix->completeMatrix(); 
   
    while(!resultado){
        cout << "JUGADOR 1 DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if(res){

            countJ1++; 
            cout << "Muy bien jugador 1, son iguales" << endl;

        }else{
            cout << "Vuelva a intentar " << endl; 
        }
        matrix->print(); 
        resultado = matrix->completeMatrix();
        cout << "JUGADOR 2 DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 
        
        if (res) {

            countJ2++; 
            cout << "Muy bien jugador 2, son iguales" << endl;

        } else {

            cout << "Vuelva a intentar " << endl; 
        }

        matrix->print(); 
        resultado = matrix->completeMatrix();
    }
    if(countJ1>countJ2) {
        cout << "JUGADOR 1 GANO" << endl;
    }else{
        cout << "JUGADOR 2 GANO" << endl;
    }
    cout << "Fin partida" << endl; 

}
/**
 * Destructor del juego
 *  
**/
Game::~Game (){
    
}	
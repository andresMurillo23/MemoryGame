#include "Game.h"
#include <iostream> 
#include <string>
#include <sstream>
using namespace std;

void Game::Gaming(Memory* matrix, string dificult){

    if(dificult == "Pacifico"){

        pacifico(matrix);
        
    } else {

        if(dificult == "Competitivo"){

            competitivo(matrix);

        } else {

            if(dificult == "Multijugador") {
                multijugador(matrix);
            }
        }
    }

}

void Game::pacifico(Memory * matrix){
    int posx = 0;
    int posy = 0; 
    int res = 2;

    int resultado = matrix->completeMatrix(); 
    cout << resultado << "jaja" <<endl; 

    while(!resultado){

        cout << "DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if(res){

            cout << "EN HORA BUENA SON IGUALEEES!!!" << endl;
            cout << "VAMOSSSS MISAMORES PONGA OTRAS CARTAS PUES" << endl;

        }else{

            cout << "Vuelvalo a intentar mae" << endl; 

        }

        matrix->print(); 
        resultado = matrix->completeMatrix();

    }

    cout << "Ya termino, que bendicion" << endl; 
}

void Game::competitivo(Memory * matrix){
    //aca es con el timer hay que modificar eso
    int posx = 0;
    int posy = 0; 
    int res=2;
    int resultado = matrix->completeMatrix(); 
    cout << resultado << "jaja" << endl; 

    while(!resultado){

        cout << "DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if(res) {

            cout << "EN HORA BUENA SON IGUALEEES!!!" << endl;
            cout << "VAMOSSSS MISAMORES PONGA OTRAS CARTAS PUES" << endl;

        } else {

            cout<<"Vuelvalo a intentar mae"<<endl; 

        }

        matrix->print(); 
        resultado = matrix->completeMatrix();
    }

    cout<<"Ya termino, que bendicion"<<endl; 

}
void Game::multijugador(Memory * matrix){

    //variables locales; son puros counters 
    int posx = 0;
    int posy = 0; 
    int res=2;
    int countJ1= 0;
    int countJ2=0;  
    int resultado = matrix->completeMatrix(); 
    cout << resultado << "jaja" << endl; 

    while(!resultado){

        cout << "JUGADOR 1 DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if(res){

            countJ1++; 
            cout << "EN HORA BUENA SON IGUALEEES!!!" << endl;
            cout << "VAMOSSSS MISAMORES PONGA OTRAS CARTAS PUES" << endl;

        }else{
            cout << "Vuelvalo a intentar mae" << endl; 
        }
        cout << "JUGADOR 2 DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR" << endl;
        cin >> posx;
        cin >> posy;
        res = matrix->verify(posx,posy); 

        if (res) {

            countJ2++; 
            cout << "EN HORA BUENA SON IGUALEEES!!!" << endl;
            cout << "VAMOSSSS MISAMORES PONGA OTRAS CARTAS PUES" << endl;

        } else {

            cout << "Vuelvalo a intentar mae" << endl; 
        }

        matrix->print(); 
        resultado = matrix->completeMatrix();
    }
    if(countJ1>countJ2) {
        cout << "JUGADOR 1 GANO" << endl;
    }else{
        cout << "JUGADOR 2 GANO" << endl;
    }
    cout << "Ya termino, que bendicion" << endl; 

}
Game::~Game (){
    
}	
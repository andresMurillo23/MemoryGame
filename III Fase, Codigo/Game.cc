#include "Game.h"
#include <iostream> 
#include <string>
#include <sstream>
using namespace std;
	
void Game::Gaming(Memory* matrix, string dificult){
if(dificult == "Pacifico"){
    pacifico(matrix);
}else{
    if(dificult == "Competitivo"){
    competitivo(matrix);
}else{
    if(dificult == "Multijugador"){
    multijugador(matrix);
}}
}}
void Game::pacifico(Memory * matrix){
    int posx = 0;
    int posy = 0; 
    int res=2;
    int resultado = matrix->completeMatrix(); 
    cout<<resultado<<"jaja"<<endl; 
    while(!resultado){
        cout<<"DIGITE LAS POSICIONES DE LAS CARTAS QUE DESEA VOLTEAR"<<endl;
        cin>>posx;
        cin>>posy;
        res= matrix->verify(posx,posy); 
        if(res){
            cout<<"EN HORA BUENA SON IGUALEEES!!!"<<endl;
            cout<<"VAMOSSSS MISAMORES PONGA OTRAS CARTAS PUES"<<endl;
        }else{
            cout<<"Vuelvalo a intentar mae"<<endl; 
        }
        matrix->print(); 
        resultado = matrix->completeMatrix();
    }
    cout<<"Ya termino, que bendicion"<<endl; 
}
void Game::competitivo(Memory * matrix){

}
void Game::multijugador(Memory * matrix){

}
Game::~Game (){

}	
#include "../Headers/App.h"
#include "../Headers/Memory.h"
#include "../Headers/Game.h"
using namespace std; 
App::App(){
    this->m =0; 
    this->dificultad=0; 
    this->mode = 0; 
}

void App::setDificult(int dif){
    this->dificultad = dif; 

}
void App:: setMode(int mod){
    this->mode = mod;
}

void App::run(){
    Game * game;
    game = new Game();
    cout<<"Escriba el modo de juego"<<endl;
    cout<<"1. Pacifico"<<endl; 
    cout<<"2. Competitivo"<<endl; 
    cout<<"3. Multijugador"<<endl; 
    cout<<"4. Salir"<<endl; 
    try{
        cin>>this->mode;
        }catch (const std::invalid_argument& e) {
        std::cerr << "Error: La entrada no es un número válido." << std::endl;
    } 

    if(mode==4){
        cout<<"Saliendo del juego"<<endl;
    } else {
        cout<<"Indique la dificultad del juego"<<endl;
        cout<<"1. Facil"<<endl; 
        cout<<"2. Intermedio"<<endl; 
        cout<<"3. Dificil"<<endl; 
        cout<<"4. Salir"<<endl; 
        try{
            cin>>this->dificultad;
        }catch (const std::invalid_argument& e) {
            std::cerr << "Error: La entrada no es un número válido." << std::endl;
        } 
        switch(this->dificultad){
        case 1: 
            this->m = new Memory(16); 
            game->Gaming(m, this->mode); 
        break; 
        case 2:
            this->m = new Memory(24); 
            game->Gaming(m, this->mode); 
        break; 
        case 3:
            this->m = new Memory(30); 
            game->Gaming(m, this->mode); 
        break; 
            case 4:
            cout<<"Saliendo del juego"<<endl; 
        break; 
        }
    }
}
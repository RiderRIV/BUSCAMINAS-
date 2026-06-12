#include<iostream>
#include<cmath>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <iomanip>
using namespace std;

//DECLARACION DE VARIABLES CONSTANTES PARA LOS NIVELES 
const int Nivel_Facil = 1;
const int Nivel_Intermedio = 2;
const int Nivel_Dificil = 3;
 
//PEDIR AL USUARIO ELEGIR EL NIVEL 
int ElegirNivel(){
    int nivel;
    cout<<"NIVEL FACIL (1)"<<endl;
    cout<<"NIVEL INTERMEDIO (2)"<<endl;
    cout<<"NIVEL DIFICIL (3)"<<endl;
    cout<<"Elegir el nivel de dificultad"<<endl;
    cin>>nivel;

    return nivel;
}
//configurar el nivel
void  configurarNivel(int& nivel, int& filas, int& columnas , int& minas){
    if(nivel==Nivel_Facil){
        filas=7;
        columnas=7;
        minas=5;
    }else if (nivel==Nivel_Intermedio){
        filas=10;
        columnas=10;
        minas=7;
    }else if(nivel==Nivel_Dificil){
        filas=15;
        columnas=15;
        minas=12;
    }
}
void iniciarTablero(int tablero[][15],int filas, int columnas){
    for (int i=0;i<filas;i++){
        for(int j=0;j<columnas;j++){
            tablero[i][j]=0;
        }
    }
}
void colocarMinas(int tablero[][15],int filas, int columnas ,int minas){
    int colocadas=0;
    int pos;
    while(colocadas<minas){
        int fila;
        int columna;
        fila=rand()%filas;
        columna=rand()%columnas;
        if(tablero[fila][columna]!=-1){
            tablero[fila][columna]=-1;
            colocadas++;
        }
    }
}
    
void mostrarTablero(int tablero[][15],int filas,int columnas){
    for(int i=0;i<filas;i++){
        for(int j=0;j<columnas;j++){
            cout<<"["<<tablero[i][j]<<"]";
        }
        cout<<endl;
    }
    
}
void calcularNumeros(int tablero[][15],int filas, int columnas){
    int cont;

    for(int i=0; i<filas; i++){
        for(int j=0; j<columnas; j++){
            if(tablero[i][j]==-1){
                continue;
            }
            cont=0;
            for(int f=-1; f<=1; f++){
                for(int c=-1; c<=1; c++){

                    int nf=i+f;
                    int nc=j+c;

                    if(nf>=0 && nf<filas && nc>=0 && nc<columnas && !(f==0 && c==0)){
                        if(tablero[nf][nc]==-1){
                            cont++;
                        }
                    }
                }
            }

            tablero[i][j]=cont;
        }
    }
}

void pedirPos(int tablero[][15],int filas, int columnas,bool jugado[][15],int& fila, int& columna){

    cout<<"ingrese la fila de 0 a "<<filas -1<<"=";
    cin>>fila;
    cout<<"ingrese la columna de 0 a "<<columnas -1<<"=";
    cin>>columna;
    while(fila<0 or fila>=filas or columna<0 or columna>=columnas or jugado[fila][columna]){
        cout<<"POSICION YA JUGADA, INTENTE OTRA "<<endl;
        cout<<"ingrese la fila de 0 a "<<filas -1<<"=";
        cin>>fila;
        cout<<"ingrese la columna de 0 a "<<columnas -1<<"=";
        cin>>columna;
    }
}
void partidaJugada(int tablero[][15],int filas, int columnas,int minas){
    bool jugado[15][15]={false};
    int descubiertas=0;
    int fila;
    int columna;


    while(descubiertas<filas*columnas-minas){
        cout << "    ";
        for(int j=0;j<columnas;j++){
            cout << setw(3) << j;
        }
        cout << endl;
        for(int i=0;i<filas;i++){ //mostrar filas
            cout << setw(3) << i;
            for (int j=0;j<columnas;j++){ //mostrar columnas 
              if(jugado[i][j]){

    if(tablero[i][j]==0){
        cout << setw(4) << "🚩";
    }
    else if(tablero[i][j]==1){
        cout << setw(4) << "①";
    }
    else if(tablero[i][j]==2){
        cout << setw(4) << "②";
    }
    else if(tablero[i][j]==3){
        cout << setw(4) << "❸";
    }
    else if(tablero[i][j]==4){
        cout << setw(4) << "❹";
    }
    else if(tablero[i][j]==5){
        cout << setw(4) << "❺";
    }
    else{
        cout << setw(4) << tablero[i][j];
    }

}
else{
    cout << setw(4) << "🏳️‍🌈";
}
            }
            cout<<endl;
        }
        
        pedirPos(tablero,filas, columnas, jugado, fila, columna);
        jugado [fila][columna]=true;

        if (tablero[fila][columna]==-1){

       cout << endl;
       cout << "⚠ CUIDADO..." << endl;
       this_thread::sleep_for(chrono::milliseconds(400));

       cout << "💣 Detectando mina";
       this_thread::sleep_for(chrono::milliseconds(400));
       cout << ".";

       this_thread::sleep_for(chrono::milliseconds(400));
       cout << ".";

       this_thread::sleep_for(chrono::milliseconds(400));
       cout << "." << endl;

      this_thread::sleep_for(chrono::milliseconds(400));

      cout << "💥💥💥 BOOOOM 💥💥💥" << endl;

      cout << endl;
      cout << "TABLERO FINAL:" << endl;

    for(int i=0;i<filas;i++){
        for(int j=0;j<columnas;j++){
            if(tablero[i][j]==-1){
                cout<<"[💣]";
            }else{
                cout<<"["<<tablero[i][j]<<"]";
            }
        }
        cout<<endl;
    }

    cout << "GAME OVER" << endl;
    return;
}
        descubiertas++;
    }
    cout << "🎉 HAS GANADO 🎉" << endl;
    this_thread::sleep_for(chrono::milliseconds(300));
    cout << "Tablero completado correctamente" << endl;
} 

int main(){
    int nivel;
    int filas, columnas;
    int minas;
    const int  MAX=15;
    int tablero[MAX][MAX];

    int pos;
    srand(time(NULL));
    nivel=ElegirNivel();

    configurarNivel(nivel,filas,columnas,minas);
    iniciarTablero(tablero,filas,columnas);
    colocarMinas(tablero,filas, columnas,minas);
    calcularNumeros(tablero,filas, columnas );
    //mostrarTablero(tablero,filas, columnas );
    cout<<"filas="<<filas<<endl;
    cout<<"columnas"<<columnas<<endl;
    cout<<"minas="<<minas <<endl;
    partidaJugada(tablero,filas,columnas,minas);

    return 0;
}
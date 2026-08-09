#include "ev3dev.h"
#include <iostream>
#include <unistd.h>
using namespace ev3dev;
using namespace std;
int main(){
    large_motor motorA(OUTPUT_A);
    large_motor motorB(OUTPUT_B);
    color_sensor sensor(INPUT_1);
    if (!motorA.connected()){
        cout<< "Daniela conecta motor en el puerto A" << endl;
        return 1;
    }
    if(!motorB.connected()){
        cout << "Daniela conecta motor en el puerto A" << endl;
        return 1;
    }   
    if(!sensor.connected()){
        cout<< "Daniela conecta sensor puerto 1" << endl;
        return 1;
    }
    sensor.set_mode(color_sensor: :mode_col_reflect);

// AUTOCALIBRACION
cout << "calibrando.. colocar sensor sobre linea negra y esperar" << endl;
sleep(3); //tiempo para poner el robot
int negro = sensor.value(0);
cout << "negro leido:" << negro << endl;
cout << "ahora colocar en fondo blanco y esperar" << endl;
sleep(3);
int blanco =sensor.value(0);
cout << "blanco leido" << blanco << endl;
int umbral = (negro + blanco) / 2;
cout<< "umbral calculado;"<< umbral << endl;
cout << "arrancando en 2 segundos..."<< endl;
sleep(2);

//CONTROL PROPORCIONAL
int velocidad_base = 300; //velocidad normal bahhhhh
double ganancia = 4.0; // que tan fuerte reacciona a desviarse de la linea 
int velocidad_max = 700; //limite para no pasarse del  max del motor

    int velocidad = 400;
    int umbral =50;  //ver con pruebas en LEDB jeje
    

     motorA.set_speed_sp(0);
     motorB.set_speed_sp(0);
     motorA.run_forever();
     motorB.run_forever();
    
        while (true){
            int luz = sensor.value(0);
            //error positivo =mas claro q el umbral (blanco)
            // error negativo =mas oscuro que el umbral (negro)
            int error = luz - umbral;

            int ajuste =static_cast<int>(error*ganancia);

            int velA = velocidad_base + ajuste;
            int velB = velocidad_base - ajuste;
            
            // a continuacion limitador de velocidades para no exceder la velMax
            if (velA > velocidad_max) velA = velocidad_max;
            if (velA< velocidad_max) velA = -velocidad_max;
            if (velB > velocidad_max) velB = velocidad_max;
            if (velB < velocidad_max) velB = -velocidad_max;

            motorA.set_speed_sp(velA);
            motorB.set_speed_sp(velB);

           
            }
        
        
        
        
            usleep(10000);// pausa de 10ms entre lecturas
        
        
        }



    return 0;



    }
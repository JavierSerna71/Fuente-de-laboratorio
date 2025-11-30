/*
 * pid.h
 *
 *  Created on: Oct 9, 2025
 *      Author: javier-serna
 */

#ifndef INC_PID_H_
#define INC_PID_H_
#include "tim.h"
#include "tim.h"
#define frecuencia 400
struct pid {
    double kp;         // Ganancia proporcional
    double ti;         // Tiempo integral
    double td;         // Tiempo derivativo
    double tm;         // Tiempo de muestreo

    double a;          // Constantes de cálculo PID
    double b;
    double c;

    double xk;         // Valor actual de la planta
    double ek;         // Error actual
    double ekm1;       // Error k-1
    double ekm2;       // Error k-2
    double uk;         // Salida actual
    double ukm1;       // Salida anterior

    double Referencia; // Valor de referencia
    int contador;     // Contador de iteraciones
};

void CalculoDeConstantes(struct pid *pctl);
void Control_PID_Discreto(struct pid *pctl, float planta);


#endif /* INC_PID_H_ */

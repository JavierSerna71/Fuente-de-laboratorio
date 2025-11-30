/*
 * pid.c
 *
 *  Created on: Oct 9, 2025
 *      Author: javier-serna
 */
#include "pid.h"



void CalculoDeConstantes(struct pid *pctl) {
    pctl->a = -pctl->kp * (1 + (pctl->tm / (2 * pctl->ti)) + (pctl->td / pctl->tm));
    pctl->b = pctl->kp * (1 - (pctl->tm / (2 * pctl->ti)) + (2 * pctl->td / pctl->tm));
    pctl->c = -pctl->kp * (pctl->td / pctl->tm);
}

void Control_PID_Discreto(struct pid *pctl, float planta) {
    pctl->xk = planta;
    pctl->ek = pctl->Referencia - pctl->xk;
    pctl->uk = pctl->ukm1 + (pctl->a * pctl->ek) + (pctl->b * pctl->ekm1) + (pctl->c * pctl->ekm2);

    if (pctl->contador >= 2) {
    	pctl->ekm2 = pctl->ekm1;
    }
    else {
    	pctl->contador++;
    }

    if (pctl->uk > 57) pctl->uk = 57;
    if (pctl->uk < 1) pctl->uk = 1;

    pctl->ukm1 = pctl->uk;
    pctl->ekm1 = pctl->ek;


	htim3.Instance->PSC=(int)(((pctl->uk/(6*frecuencia*60))*9000000)/(2))-1;
}

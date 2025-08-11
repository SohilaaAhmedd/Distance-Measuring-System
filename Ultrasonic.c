/*
 * Ultrasonic.c
 *
 *  Created on: Oct 20, 2023
 *      Author: Sohaila Ahmed
 */

#include"Ultrasonic.h"
#include "icu.h"
#include "gpio.h"
#include "std_types.h"
#include <util/delay.h>


uint8 g_counter = 0;
uint16 g_timePulse = 0;


/* this function clears the timer register after the first rising edge
 * then it detects the falling edge
 * then it calculates the pulse time
 * and so on again
 */
void Ultrasonic_edgeProcessing(void)
{
	g_counter++;
	if(g_counter == 1)
	{
		ICU_clearTimerValue();
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_counter == 2)
	{
		g_timePulse = ICU_getInputCaptureValue();
		g_counter = 0;
		ICU_setEdgeDetectionType(RAISING);
	}

}


void Ultrasonic_init(void)
{
	ICU_ConfigType ICU_Configurations = {F_CPU_8,RAISING};  /*icu configurations*/
	ICU_init(&ICU_Configurations);  /*initialize icu*/
	ICU_setCallBack(Ultrasonic_edgeProcessing);  /*the call back function sets ISR code*/
	/*configure trigger pin as an output pin*/
	GPIO_setupPinDirection(TRIGGER_PORT,TRIGGER_PIN,PIN_OUTPUT);
}


void Ultrasonic_Trigger(void)
{
	/*send a 10 us trigger pulse to the trig pin*/
	GPIO_writePin(TRIGGER_PORT,TRIGGER_PIN,LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(TRIGGER_PORT,TRIGGER_PIN,LOGIC_LOW);
}


uint16 Ultrasonic_readDistance(void)
{
	uint16 distance = 0;
	Ultrasonic_Trigger(); /*transmit trigger pulse*/
	Ultrasonic_edgeProcessing(); /*send the sound waves to the echo pin*/
	distance = (float)g_timePulse / (58.8); /*receive the distance*/
	return distance;
}

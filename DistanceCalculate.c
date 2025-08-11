/*
 * DistanceCalculate.c
 *
 *  Created on: Oct 21, 2023
 *      Author: Sohaila Ahmed
 */

#include "LCD.h"
#include "icu.h"
#include <avr/io.h>
#include"Ultrasonic.h"



int main(void)
{
	SREG |= (1<<7);  /*Enable global interrupts by setting the I-Bit.*/
	uint16 calculated_Distance; /*a variable to receive the distance from the sensor*/
	LCD_init(); /*initialize the lcd*/
	Ultrasonic_init(); /*initialize the ultrasonic sensor*/
	LCD_displayString("Distance =    cm");
	while(1)
	{
		LCD_moveCursor(0,11);
		calculated_Distance = Ultrasonic_readDistance();

		/*display on the lcd*/
		if(calculated_Distance >= 100)
		{
			LCD_integerToString(calculated_Distance);
		}
		else
		{
			LCD_integerToString(calculated_Distance);
			LCD_displayCharacter(' ');
		}
	}
}

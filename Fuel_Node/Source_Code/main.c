#include<lpc21xx.h>
#include "ADC.h"
#include "ADC_defines.h"
#include "CAN.h"
int main()
{
	struct CAN_Frame TXF;
	// Structure variable to hold CAN frame

	int fuel_percentage;
	// Variable to store fuel percentage

	float Adcval;
	// Variable to store ADC digital value

	float eAR;
	// Variable to store equivalent analog reading

	Init_ADC();
	// Initialize ADC peripheral

	Init_CAN1();
	// Initialize CAN1 peripheral

	TXF.ID=0x03;
	// Set CAN message ID

	TXF.bfv.DLC=8;
	// Set Data Length Code to 8 bytes

	TXF.bfv.RTR=0;
	// Configure frame as Data Frame (RTR = 0)

	while(1)
	// Infinite loop
	{
		read_fuel(CH0,&Adcval,&eAR);
		// Read fuel sensor value from ADC Channel 0

		fuel_percentage=(Adcval*100)/1023;
		// Convert ADC value into fuel percentage

		if(fuel_percentage < 0)
		// Check if percentage is below 0
		{
			fuel_percentage=0;
			// Limit minimum value to 0%
		}

		if(fuel_percentage >100)
		// Check if percentage exceeds 100
		{
			fuel_percentage=100;
			// Limit maximum value to 100%
		}

		TXF.Data1=fuel_percentage;
		// Store fuel percentage in first CAN data byte

		CAN1_Tx(TXF);
		// Transmit CAN frame
	}
}

#include "ADC_defines.h"
// ADC register definitions and macros

#include "delay.h"
// Delay function declarations

#include<lpc21xx.h>
// LPC21xx microcontroller header file

void Init_ADC(void)
// Function to initialize ADC
{
	//cfg p0.27 as AIN0
	PINSEL1|=AIN0;
	// Configure P0.27 as ADC Channel 0 (AIN0)

	//set clkdiv and power on adc
	ADCR|=PDN;
	// Power ON ADC module

	ADCR|=CLKDIV_VAL;
	// Set ADC clock divider value
}

void read_fuel(int channelno,float *adcval,float *ear)
// Function to read fuel sensor value using ADC
{
	//clear channel selection bits first
	ADCR=(ADCR &~(255<<0));
	// Clear previously selected ADC channels

	//cfg channel
	ADCR|=channelno|START_CONVERSION;
	// Select ADC channel and start conversion

	//wait for conversion
	delay_ms(5);
	// Wait for ADC conversion time

	//check for Done status
	while(((ADDR>>DONE_BIT)&1)==0);
	// Wait until ADC conversion is complete

	//stop conversion
	ADCR=(ADCR &~(START_CONVERSION));
	// Stop ADC conversion

	//extract data
	*adcval=((ADDR>>RESULT)&1023);
	// Extract 10-bit ADC result

	*ear=(3.3/1023)*(*adcval);
	// Convert ADC value to equivalent analog voltage
}

#include "interrupt_defines.h"
// Interrupt-related macro definitions

#include<lpc21xx.h>
// LPC21xx microcontroller header file

int flag0=0,flag1=0;
// Flags used to indicate left and right indicator status

void delay_ms(int dly)
// Function to generate delay in milliseconds
{
	int i;
	// Loop counter

	for(i=0;i<dly*12000;i++);
	// Software delay loop
}

void Left_indicator()
// Function to blink left-side indicators
{
	IOCLR0=1<<12;
	// Turn ON LED connected to P0.12 (Active Low)

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<12;
	// Turn OFF LED connected to P0.12

	IOCLR0=1<<13;
	// Turn ON LED connected to P0.13

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<13;
	// Turn OFF LED connected to P0.13

	IOCLR0=1<<14;
	// Turn ON LED connected to P0.14

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<14;
	// Turn OFF LED connected to P0.14

	IOCLR0=1<<15;
	// Turn ON LED connected to P0.15

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<15;
	// Turn OFF LED connected to P0.15
}

void Right_indicator()
// Function to blink right-side indicators
{
	IOCLR0=1<<11;
	// Turn ON LED connected to P0.11

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<11;
	// Turn OFF LED connected to P0.11

	IOCLR0=1<<10;
	// Turn ON LED connected to P0.10

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<10;
	// Turn OFF LED connected to P0.10

	IOCLR0=1<<9;
	// Turn ON LED connected to P0.9

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<9;
	// Turn OFF LED connected to P0.9

	IOCLR0=1<<8;
	// Turn ON LED connected to P0.8

	delay_ms(15);
	// Wait for 15 ms

	IOSET0=1<<8;
	// Turn OFF LED connected to P0.8
}	

void off()
// Function to turn OFF all indicator LEDs
{
	IOSET0=255<<8;
	// Turn OFF LEDs connected from P0.8 to P0.15
}

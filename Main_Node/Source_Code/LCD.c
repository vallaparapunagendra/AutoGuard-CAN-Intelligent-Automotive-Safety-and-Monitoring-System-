#include "delay.h"
#include "LCD_defines.h"
#include <lpc21xx.h>
// Function to write data/command to LCD
void write_lcd(int data)
{
	// Select Write operation (RW = 0)
	IOCLR0=1<<RW;

	// Clear previous data and place new 8-bit data on LCD data pins
	IOPIN0=(IOPIN0 &~(255<<LCD))|(data<<LCD);

	// Generate Enable pulse
	IOSET0=1<<EN;

	// Small delay for LCD timing
	delay_ms(1);

	// Complete Enable pulse
	IOCLR0=1<<EN;
}

// Function to send command to LCD
void cmnd_lcd(int data)
{
	// Select Command Register (RS = 0)
	IOCLR0=1<<RS;

	// Send command to LCD
	write_lcd(data);
}

// Function to initialize LCD
void Init_LCD(void)
{
	// Configure RS, EN, RW and LCD data pins as output
	IODIR0|=(1<<RS)|(1<<EN)|(1<<RW)|(255<<LCD);

	// Wait for LCD power-up
	delay_ms(15);

	// LCD initialization sequence
	cmnd_lcd(0x30);
	delay_ms(15);

	cmnd_lcd(0x30);
	delay_ms(100);

	cmnd_lcd(0x30);
	delay_ms(10);

	// Set LCD to 8-bit, 2-line mode
	cmnd_lcd(0x38);
	delay_ms(10);

	// Clear LCD display
	cmnd_lcd(0x01);
	delay_ms(10);

	// Set cursor increment mode
	cmnd_lcd(0x06);
	delay_ms(10);

	// Display ON, Cursor OFF
	cmnd_lcd(0x0C);
}

// Function to display a single character on LCD
void display_char_lcd(int data)
{
	// Select Data Register (RS = 1)
	IOSET0=1<<RS;

	// Send character to LCD
	write_lcd(data);
}

// Function to display a string on LCD
void display_str_lcd(char *data)
{
	// Temporary array to store characters
	char arr[16];

	// Loop variable
	int i=0;

	// Select Data Register (RS = 1)
	IOSET0=1<<RS;

	// Continue until null character is reached
	for(i=0;(*data)!='\0';i++)
	{
		// Copy current character
		arr[i]=*data;

		// Display character on LCD
		write_lcd(arr[i]);

		// Move to next character
		data++;
	}
}

// Function to display an integer on LCD
void display_int_lcd(int data)
{
	// Array to store individual digits
	int num[10],i=0;

	// Special case for zero
	if(data==0)
	{
		display_char_lcd('0');
	}
	else
	{
		// Extract digits in reverse order
		while(data!=0)
		{
			num[i++]=data%10;
			data=data/10;
		}

		// Display digits in correct order
		while(--i>=0)
		{
			write_lcd(num[i]+48);
		}
	}
}

// Function to display floating-point number on LCD
void display_float_lcd(float f,char nDP)
{
	// Variables for integer part and loop counter
	int n,i;

	// Check if number is negative
	if(f<0)
	{
		// Display negative sign
		display_char_lcd('-');

		// Convert to positive
		f=-f;
	}

	// Extract integer part
	n=f;

	// Display integer part
	display_int_lcd(n);

	// Display decimal point
	display_char_lcd('.');

	// Display fractional part up to nDP decimal places
	for(i=0;i<nDP;i++)
	{
		// Shift next decimal digit
		f=(f-n)*10;

		// Extract digit
		n=f;

		// Display decimal digit
		display_char_lcd(n+'0');
	}
}

#include "delay.h"
#include "lcd.h"
// Define PINSEL0 bits for configuring I2C SCL and SDA pins
#define SCA 0x00000010

// Configure P0.2 (SCL) and P0.3 (SDA) for I2C function
#define SCA_SDA 0x00000050

// Crystal Oscillator Frequency
#define FOSC 12000000

// CPU Clock = 5 × Oscillator Frequency
#define CCLK (FOSC*5)

// Peripheral Clock = CPU Clock / 4
#define PCLK (CCLK/4)

// Required I2C communication speed
#define I2C_SPEED 100000

// Load value for SCL High and Low time registers
#define LOAD_VAL ((PCLK/I2C_SPEED)/2)


// ----------- I2C Control Set Register Bit Positions -----------

// Assert Acknowledge bit
#define AA_BIT 2

// Serial Interrupt Flag bit
#define SI_BIT 3

// Stop Condition bit
#define STO_BIT 4

// Start Condition bit
#define STA_BIT 5

// I2C Enable bit
#define I2_EN 6


// ----------- I2C Control Clear Register Bit Positions -----------

// Clear Acknowledge bit
#define AAC_BIT 2

// Clear Serial Interrupt Flag bit
#define SIC_BIT 3


// ----------- Accelerometer Register Definitions -----------

// 7-bit I2C Address of MMA Accelerometer
#define MMA_ADDR 0x4C

// X-axis data register
#define X_DATA_REG 0x00

// Y-axis data register
#define Y_DATA_REG 0x01

// Z-axis data register
#define Z_DATA_REG 0x02

// Mode Control Register
#define MODE_REG 0x07

// Standby mode value
#define STANDBY_MODE 0x00

// Active mode value
#define ACTIVE_MODE 0x01


#include<lpc21xx.h>

// Variables to store X, Y and Z axis values
unsigned char x,y,z;


// Function to initialize I2C peripheral
void Init_I2C()
{
	// Configure SCL and SDA pins
	PINSEL0|=SCA_SDA;

	// Set SCL Low time
	I2SCLL=LOAD_VAL;

	// Set SCL High time
	I2SCLH=LOAD_VAL;

	// Enable I2C peripheral
	I2CONSET=1<<I2_EN;
}


// Function to generate I2C START condition
void I2C_start()
{
	// Generate START condition
	I2CONSET=(1<<STA_BIT);

	//I2CONCLR=1<<SIC_BIT;

	// Wait until START is transmitted
	while(((I2CONSET >> SI_BIT)&1)==0);

	// Clear START bit
	I2CONCLR=(1<<STA_BIT);
}


// Function to generate I2C REPEATED START condition
void I2C_restart()
{
	// Generate Repeated START
	I2CONSET=(1<<STA_BIT);

	// Clear Interrupt Flag
	I2CONCLR=1<<SIC_BIT;

	// Wait until START is transmitted
	while(((I2CONSET >> SI_BIT)&1)==0);

	// Clear START bit
	I2CONCLR=(1<<STA_BIT);
}


// Function to transmit one byte over I2C
void I2C_write(char data)
{
	// Load data into I2C Data Register
	I2DAT=data;

	// Clear SI flag
	I2CONCLR=1<<SIC_BIT;

	// Wait until transmission completes
	while(((I2CONSET >> SI_BIT)&1)==0);
}


// Function to generate STOP condition
void I2C_stop()
{
	// Generate STOP condition
	I2CONSET=(1<<STO_BIT);

	// Clear SI flag
	I2CONCLR=(1<<SIC_BIT);
}


// Function to read one byte without ACK
char read_nack()
{
	// Disable ACK
	I2CONCLR=(1<<AA_BIT);

	// Clear SI flag
	I2CONCLR=1<<SIC_BIT;

	// Wait until data is received
	while(((I2CONSET >> SI_BIT)&1)==0);

	// Return received data
	return I2DAT;
}


// Function to read one byte with ACK
char read_mack()
{
	// Clear SI flag
	I2CONCLR=1<<SIC_BIT;

	// Enable ACK
	I2CONSET=1<<AAC_BIT;

	// Wait until data is received
	while(((I2CONSET >>SI_BIT)&1)==0);

	// Return received data
	return I2DAT;
}


// Function to write data into MMA Accelerometer register
void MMA_write(char wbufferAddr,char data)
{
	// Generate START condition
	I2C_start();

	// Send Slave Address with Write bit
	I2C_write((MMA_ADDR<<1)|0);

	//I2C_write(wbufferAddr>>8);

	// Send Register Address
	I2C_write(wbufferAddr);

	// Send Data
	I2C_write(data);

	// Generate STOP condition
	I2C_stop();
}


// Function to read data from MMA Accelerometer register
char MMA_read(char rbufferAddr)
{
	// Variable to store received data
	char data;

	// Generate START condition
	I2C_start();

	// Send Slave Address with Write bit
	I2C_write((MMA_ADDR<<1)|0);

	// Send higher byte of register address (not used here)
	I2C_write(rbufferAddr>>8);

	// Send Register Address
	I2C_write(rbufferAddr);

	// Generate Repeated START
	I2C_restart();

	// Send Slave Address with Read bit
	I2C_write((MMA_ADDR<<1)|1);

	// Read data without ACK
	data=read_nack();

	// Generate STOP condition
	I2C_stop();

	// Return received data
	return data;
}


// Function to initialize Accelerometer
void Init_accelerometer()
{
	// Put accelerometer into Standby mode
	MMA_write(MODE_REG,STANDBY_MODE);

	// Wait for mode change
	delay_ms(10);

	// Put accelerometer into Active mode
	MMA_write(MODE_REG,ACTIVE_MODE);

	// Wait for mode change
	delay_ms(10);
}


// Function to convert 6-bit signed data into 8-bit signed value
char convert_6_bit(char val)
{
	// Mask upper two bits
	val&=0x03F;

	// Check sign bit
	if(val &0x20)
	{
		// Sign extend negative number
		val|=0xc0;
	}

	// Return converted value
	return (char)val;
}


// Function to read accelerometer values and detect collision
void read_accelerometer()
{
	// Read X-axis value
	x=convert_6_bit(MMA_read(X_DATA_REG));

	// Read Y-axis value
	y=convert_6_bit(MMA_read(Y_DATA_REG));

	// Read Z-axis value
	z=convert_6_bit(MMA_read(Z_DATA_REG));

	// Collision Condition 1
	if(x>15 && y>0 && z>240)
	{
		// Clear LCD
		cmnd_lcd(0x01);

		delay_ms(5);

		// Move cursor to first row
		cmnd_lcd(0x80);

		// Display deployment message
		display_str_lcd("Air bags deployed1");

		// Display X value
		display_char_lcd(' ');
		display_int_lcd(x);

		// Display Y value
		display_char_lcd(' ');
		display_int_lcd(y);

		// Display Z value
		display_char_lcd(' ');
		display_int_lcd(z);

		display_char_lcd(' ');

		// Stop execution after deployment
		while(1);
	}

	// Collision Condition 2
	else if(x>235 && y>240 && z>235)
	{
		cmnd_lcd(0x01);
		delay_ms(5);
		cmnd_lcd(0x80);
		display_str_lcd("Air bags deployed2");

		display_char_lcd(' ');
		display_int_lcd(x);

		display_char_lcd(' ');
		display_int_lcd(y);

		display_char_lcd(' ');
		display_int_lcd(z);

		display_char_lcd(' ');

		while(1);
	}

	// Collision Condition 3
	else if(x>4 && y>240 && z>240)
	{
		cmnd_lcd(0x01);
		delay_ms(5);
		cmnd_lcd(0x80);
		display_str_lcd("Air bags deployed3");

		display_char_lcd(' ');
		display_int_lcd(x);

		display_char_lcd(' ');
		display_int_lcd(y);

		display_char_lcd(' ');
		display_int_lcd(z);

		display_char_lcd(' ');

		while(1);
	}

	// Collision Condition 4
	else if(x>2 && y>10 && z>240)
	{
		cmnd_lcd(0x01);
		delay_ms(5);
		cmnd_lcd(0x80);
		display_str_lcd("Air bags deployed4");

		display_char_lcd(' ');
		display_int_lcd(x);

		display_char_lcd(' ');
		display_int_lcd(y);

		display_char_lcd(' ');
		display_int_lcd(z);

		display_char_lcd(' ');

		while(1);
	}

	// No collision detected
	else
	{
		// Display Safe Condition message
		cmnd_lcd(0xD4);
		display_str_lcd("Safe condition");
	}
}

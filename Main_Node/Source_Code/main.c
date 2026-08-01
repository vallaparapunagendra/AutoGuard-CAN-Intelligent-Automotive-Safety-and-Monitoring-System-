#include "LCD.h"
#include "can.h"
#include "I2C.h"
#include "interrupt.h"
#include "delay.h"
extern int flag_eint0,flag_eint2;
void Init_I2C(void); 							
int main()                    // Main function starts
{
	int i;                  // Loop variable

	// Variables used to detect whether Node 2 and Node 3 are communicating
	int node_2=0,node_3=0;

	// CAN transmit and receive frame structures
	struct CAN_Frame TXF,RXF;

	// Assign CAN ID for this node
	TXF.ID=0x02;

	// Data Length Code = 4 bytes
	TXF.bfv.DLC=4;

	// Configure as Data Frame (not Remote Frame)
	TXF.bfv.RTR=0;

	// Enable External Interrupt 0 (Left Indicator)
	enable_eint0();

	// Enable External Interrupt 2 (Right Indicator)
	enable_eint2();

	// Initialize LCD
	Init_LCD();

	// Initialize I2C Interface
	Init_I2C();

	// Initialize CAN Controller
	Init_CAN1();

	// Initialize Accelerometer
	Init_accelerometer();

	// Infinite loop
	while(1)
	{
		// Increment timeout counters for Node 2 and Node 3
		node_2++;
		node_3++;

		// Position cursor on LCD
		cmnd_lcd(0x80);
		cmnd_lcd(0x82);

		// Display project name
		display_str_lcd("--CAN PROJECT--");

		// Small delay
		delay_ms(10);

		// Read accelerometer values
		read_accelerometer();

		// Check if Left Indicator switch is pressed
		if(flag_eint0==1)
		{
			// Send Left Indicator message through CAN
			TXF.Data1='L';
			CAN1_Tx(TXF);

			// Clear previous right indicator display
			cmnd_lcd(0xD0);
			display_str_lcd("    ");

			// Clear previous message
			cmnd_lcd(0xc4);
			display_str_lcd("            ");

			// Repeat animation twice
			for(i=0;i<2;i++)
			{
				cmnd_lcd(0xc0);
				display_str_lcd("   <");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("  <<");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd(" <<<");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("<<<<");
				delay_ms(5);

				cmnd_lcd(0xc0);
				display_str_lcd("    ");
				delay_ms(5);
			}
		}

		// Check if Right Indicator switch is pressed
		if(flag_eint2==1)
		{
			// Send Right Indicator message through CAN
			TXF.Data1='R';
			CAN1_Tx(TXF);

			// Clear Left Indicator display
			cmnd_lcd(0xc0);
			display_str_lcd("    ");

			// Clear previous message
			cmnd_lcd(0xc4);
			display_str_lcd("            ");

			// Repeat animation twice
			for(i=0;i<2;i++)
			{
				cmnd_lcd(0xD0);
				display_str_lcd(">   ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd(">>  ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd(">>> ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd("    ");
				delay_ms(5);

				cmnd_lcd(0xD0);
				display_str_lcd(">>>>");
				delay_ms(5);
			}
		}

		// If no indicator is active
		if(flag_eint0==0 && flag_eint2==0)
		{
			// Send OFF status through CAN
			TXF.Data1='O';
			CAN1_Tx(TXF);

			// Clear both indicator displays
			cmnd_lcd(0xD0);
			display_str_lcd("    ");

			cmnd_lcd(0xc0);
			display_str_lcd("    ");

			cmnd_lcd(0xc0);
			cmnd_lcd(0xc4);

			// Display Indicator OFF message
			display_str_lcd("Indicator off");
		}

		// Receive CAN message
		CAN1_Rx(&RXF);

		// Message received from Node 2
		if(RXF.ID==0x04)
		{
			node_2=0;
		}

		// Message received from Node 3
		if(RXF.ID==0x03)
		{
			node_3=0;

			cmnd_lcd(0x94);
			display_str_lcd("                    ");

			cmnd_lcd(0x94);
			display_str_lcd("FUEL:");
			display_int_lcd(RXF.Data1);
			display_char_lcd('%');

			delay_ms(20);
		}

		// If Node 3 doesn't respond within timeout
		if(node_3>20)
		{
			cmnd_lcd(0x94);
			display_str_lcd("                    ");

			cmnd_lcd(0x94);
			display_str_lcd("Node3 Disconnected");
		}
	}
}

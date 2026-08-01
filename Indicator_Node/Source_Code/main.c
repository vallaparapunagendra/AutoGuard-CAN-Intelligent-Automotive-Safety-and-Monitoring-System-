#include "Interrupt.h"
#include "CAN.h"
#include<lpc21xx.h>
int main()
// Main function starts
{
	struct CAN_Frame TXF,RXF;
	// TXF for CAN transmission, RXF for CAN reception

	Init_CAN1();
	// Initialize CAN1 peripheral

	IODIR0|=255<<8;
	// Configure P0.8 to P0.15 as output pins

	IOSET0=255<<8;
	// Turn OFF all LEDs initially (Active Low)

	TXF.ID=0x04;
	// Set CAN transmit message ID

	TXF.bfv.RTR=0;
	// Configure CAN frame as Data Frame

	TXF.bfv.DLC=4;
	// Set Data Length Code to 4 bytes

	while(1)
	// Infinite loop
	{
		 CAN1_Rx(&RXF);
		 // Receive CAN frame and store in RXF

		 if(RXF.ID==0x02)
		 // Check if received message ID is 0x02
		 {
		 	if(RXF.Data1=='L')
			// Check if left indicator command is received
			{
				Left_indicator();
				// Blink left-side indicators
			}
			else if(RXF.Data1=='R')
			// Check if right indicator command is received
			{
				Right_indicator();
				// Blink right-side indicators
			}
			else if(RXF.Data1=='O')
			// Check if OFF command is received
			{
				off();
				// Turn OFF all indicators
			}
		}

		 CAN1_Tx(TXF);
		 // Transmit CAN frame
	}
}

#include "interrupt_defines.h"
#include "interrupt.h"
#include "delay.h"
#include<lpc21xx.h>
 int flag_eint0=0,flag_eint2=0;
void eint0_isr(void)__irq
{
	flag_eint0=!flag_eint0;  
	flag_eint2=0;
	//clear EXTINT flag
	EXTINT=1<<0;
	//write dummy address
	VICVectAddr=0;
}
void eint2_isr(void)__irq
{
	flag_eint2=!flag_eint2;
	flag_eint0=0;
	//clear EXTINT flag
	EXTINT=1<<2;
	//write dummy address
	VICVectAddr=0;
}
void enable_eint0(void)
{
	//cfg p0.1 as EINT0
	PINSEL0|=0x0000000C;
	//select the type of interrupt fiq (or) irq
	VICIntSelect=0<<EINT0_CHNO;  //selected as irq
	//assign ISR address
	VICVectAddr0=(unsigned int )eint0_isr;
	//enable EINT0
	VICIntEnable=1<<EINT0_CHNO;
	//select slot
	VICVectCntl0=(1<<5)|EINT0_CHNO;
	//select edge triggering
	EXTMODE=1<<0;
	//falling Edge
	EXTPOLAR=0<<0;                                                  
}
void enable_eint2(void)
{
	//cfg p0.7 as EINT1
	PINSEL0|=0x0000C000;
	//select the  typr of interrupt fiq (or) irq
	VICIntSelect=0<<EINT2_CHN2;
	//assign ISR address
	VICVectAddr2=(unsigned int)eint2_isr;
	//enable EINT1
	VICIntEnable=1<<EINT2_CHN2;
	//select slot
	VICVectCntl2=(1<<5)|EINT2_CHN2;
	//select edge triggering
	EXTMODE=1<<2;
	//select falling edge
	EXTPOLAR=0<<2;
}

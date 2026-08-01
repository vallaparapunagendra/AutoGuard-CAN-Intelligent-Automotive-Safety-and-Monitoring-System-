void delay_us(int dly)
{
	int i;
	for(i=0;i<dly*12;i++);
}
void delay_ms(int dly)
{
	int i;
	for(i=0;i<dly*12000;i++);
}
void delay_s(int dly)
{
	int i;
	for(i=0;i<dly*12000000;i++);
}

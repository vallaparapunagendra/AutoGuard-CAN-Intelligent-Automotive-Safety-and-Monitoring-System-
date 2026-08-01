#define CH0 1<<0
#define CH1 1<<1
#define CH2 1<<2
#define CH3 1<<3


#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define ADCLK 3000000
#define CLKDIV ((PCLK/ADCLK)-1)
#define CLKDIV_VAL (CLKDIV<<8)


#define PDN 1<<21;
#define START_CONVERSION 1<<24


#define DONE_BIT 31
#define RESULT 6

#define AIN0 0x00400000


#define MIN_ADC 180
#define MAX_ADC 875

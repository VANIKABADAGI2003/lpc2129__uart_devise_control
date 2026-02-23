#include<lpc21xx.h>

void uart0_init(unsigned int baud)
{
int pclk, result=0;
int a[]={15,60,30,0,15};
pclk=a[VPBDIV]*1000000;
result=pclk/(16*baud);
PINSEL0=0x5;
U0LCR=0x83;
U0DLL=result&0xff;
U0DLM=result>>8&0xff;
U0LCR=0x03;
}

#define THRE (U0LSR>>5&1)

void uart0_tx(unsigned char data)
{
U0THR=data;
while(THRE==0);
}

#define RDR (U0LSR&1)

unsigned char uart0_rx(void)
{
while(RDR==0);
return U0RBR;
}

void uart0_string(char *ptr)
{
while(*ptr!=0)
{
uart0_tx(*ptr);
ptr++;
}
}

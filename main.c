#include<lpc21xx.h>

#define LED1 (1<<17)
#define LED2 (1<<18)

int main()
{
IODIR0= LED1 | LED2;
IOSET0= LED1 | LED2;

uart0_init(9600);

while(1)
{
uart0_string("\r\n enter the menu based options:");
uart0_string("\r\n a. Turn ON LED1");
uart0_string("\r\n b. Turn OFF LED1");
uart0_string("\r\n c. Turn ON LED2");
uart0_string("\r\n d. Turn OFF LED2\r\n");

unsigned char temp;
temp=uart0_rx();
uart0_tx(temp);

while(uart0_rx()!=13);
switch(temp)
{
case 'a': IOCLR0 = LED1;
break;

case 'b': IOSET0 = LED1;
break;

case 'c': IOCLR0 = LED2;
break;

case 'd': IOSET0 = LED2;
break;

default: uart0_string("\r\n Invalid options");
}
}
}
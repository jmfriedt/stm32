#include "display.h"
#include "uart.h"

void my_long(unsigned long cl)
{my_short(cl>>16);
 my_short(cl&0xffff);
}

void my_short(unsigned short cs)
{my_char(cs>>8);
 my_char(cs&0xff);
}
 
void my_char(unsigned char cc)
{char c;
 c=(cc>>4);
 if (c<10) my_putchar(c+'0'); else my_putchar(c-10+'A');
 c=(cc&0xf);
 if (c<10) my_putchar(c+'0'); else my_putchar(c-10+'A');
}

void my_puts(char *buf)
{
	int i=0; // nbre de caractère initialisé à 0
	char tmp=0; // caractere actuels
	do
	{
		tmp=buf[i];
		i++;
		my_putchar(tmp);
	}
	while(tmp !='\0'); // on boucle tant qu'on n'est pas arrivé à l'\0
}

void delay(unsigned int delay)
{
	volatile unsigned int i;
	for(i=0;i<delay;i++)
		__asm__("nop");
}

#define usart1
#include "uart.h"

void disp8(char v,char *c)
{c[0]=(v>>4)+'0';
 if (c[0]>'9') c[0]=c[0]-'0'+'A';
 c[1]=(v&0x0f)+'0';
 if (c[1]>'9') c[1]=c[1]-'0'+'A';
}

void disp16(short v,char *c)
{disp8(v&0xff,&c[2]);
 disp8(v>>8,c);
}

void disp32(long v,char *c)
{disp16(v&0xffff,&c[4]);
 disp16(v>>16,c);
}

int main()
{volatile int oi,i=2;
 volatile float of,f=2.;
 volatile int t1,t2,t3;
 
 clock_setup();
 init_gpio();
 usart_setup();
 gettick_init();
 while(1)
  {t1=gettick();
   // oi=i*i; // 30 cycles
    oi=(i*1000000);
    oi=oi/1000000;  // 27 cycles
   //oi=i*2+i*4;
   t2=gettick();
   // of=f*f; // 78 cycles
    oi=(i<<20);
    oi=oi>>20; // 32 cycles
   //of=f*1.1+f*2.2;
   t3=gettick();
   my_putchar('+'); my_long(t2-t1); my_putchar('\r');my_putchar('\n');
   my_putchar('x'); my_long(t3-t2); my_putchar('\r');my_putchar('\n');
   for (int k=0;k<0xff;k++) delay(0xffff);
  }
 return 0;
}

 #include<lpc21xx.h>
 #define lcd 0xff<<0
 #define rs 1<<8
 #define e 1<<9
 void delay(unsigned int ms)
 {
 T0PR=15000-1;
 T0TCR=0X01;
 while(T0TC<ms);
 T0TCR=0X03;
 T0TCR=0X00;

 }
 void init(void);
 void cmd(unsigned char);
 void data(unsigned char);
 void string(unsigned char*);
 void integer(int);

 void init(void)
 {
 IODIR0|=lcd|rs|e;
 cmd(0x01);
 cmd(0x02);
 cmd(0x0c);
 cmd(0x38);
 cmd(0x80);
 }
 void cmd(unsigned char c)
 {
 IOCLR0=lcd;
 IOSET0=c;
 IOCLR0=rs;
 IOSET0=e;
 delay(2);
 IOCLR0=e;
 }
 void data(unsigned char d)
 {
 IOCLR0=lcd;
 IOSET0=d;
 IOSET0=rs;
 IOSET0=e;
 delay(2);
 IOCLR0=e;
 }
 void string(unsigned char *p)
 {
 while(*p)
 data(*p++);
 }
 void integer(int n)
 {
 unsigned char a[10];
 signed int i=0;
 if(n==0)
 data('0');
 else
 {
 if(n<0)
 {
 data('-');
 n=-n;
 }
 while(n>0)
 {
 a[i++]=n%10;
 n=n/10;
 }
 for(i=i-1;i>=0;i--)
 data(a[i]+48);
 }
 }

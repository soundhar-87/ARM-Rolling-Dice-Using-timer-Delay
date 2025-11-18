#include<lpc21xx.h>
#include "headerall.h"
unsigned int dice_number;
unsigned int count=0;
void count_dice(void) __irq
{
EXTINT=0X01;
T0PR=6-1;
T0TCR=0X01;
dice_number=T0PC;
if(dice_number==0)
dice_number=6;
VICVectAddr=0;
}
int main()
{
init();
PINSEL1|=0X01;
VICIntSelect=0;
VICVectCntl0=(0x20)|14;
VICVectAddr0=(unsigned long)count_dice;
EXTMODE=0X01;
EXTPOLAR=0X00;
VICIntEnable=1<<14;
while(1)
{
cmd(0x80);
string("digitial dice:");
integer(dice_number);
cmd(0xc0);
string("count:");
integer(count);
if((IOPIN0&1<<16)==0)
{
delay(200);
count++;
}
}
}

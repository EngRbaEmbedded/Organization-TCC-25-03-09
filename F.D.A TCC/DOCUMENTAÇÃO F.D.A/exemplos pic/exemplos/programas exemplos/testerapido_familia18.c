#include <18f4431.h>
#device ADC=10
#use delay (clock=4000000)
#define use_portb_lcd true
#include <lcd.c>
void main()
  {
  int aux;
  lcd_init();
  lcd_putc("\fCUSCOPIC\n18F4431-06/2005");
  while(1)
    {
    output_c(0x00);
    output_d(0x00);
    output_e(0x00);
    aux = 0;
    do {
       aux = (aux >> 1) + 128;
       delay_ms(20);
       output_d(aux);
       } while(aux != 0xff);
    aux = 0;
    do {
       aux = (aux >> 1) + 128;
       delay_ms(20);
       output_c(aux);
       } while(aux != 0xff);
    delay_ms(150);
    output_high(pin_e1);
    delay_ms(150);
    output_high(pin_e0);
    delay_ms(150);
    output_high(pin_e2);
    delay_ms(100);
    }
  }

#include <c:\picc\examples\16f877.h>
#device ADC=10
#use delay (clock=4000000)
#define use_portb_lcd true
#include <lcd.c>
#include <cusco.c>


long pegasenha()
  {
  int cont;
  int tecla;
  long retorno = 0;
//  lcd_putc("\n");
  for (cont = 0; cont < 5; cont ++)
    {
    while(!kbd_pressed());
    output_high(PIN_E1);
    output_low(PIN_E2);
    tecla = kbd_getch(CLICK);
    if (tecla == 0x11) return(retorno);
    if ((tecla >= 0) && (tecla <=9))
       {
       retorno = (retorno * 10) + tecla;
//       printf(lcd_putc,"%i", tecla);
       lcd_putc("*");
       while(kbd_pressed());
       }
    }
  return(retorno);
  }


void main()
  {
  int cont;
  int tentativas;
  long senha;
  long gravada = 43756;
  long luz;
  int pisca;
  lcd_init();
  while(1)
    {
    tentativas=0;
    do {
       if (tentativas >= 3)
          {
          for (cont = 0; cont < 250; cont ++)
            {
            lcd_putc("\fTENTATIVA DE\nVIOLACAO");
            output_high(PIN_E2);
            delay_ms(200);
            output_low(PIN_E2);
            delay_ms(800);
            lcd_putc("\fACESSO BLOQUEADO");
            output_high(PIN_E2);
            delay_ms(200);
            output_low(PIN_E2);
            delay_ms(800);
            }
          tentativas = 0;
          }
       lcd_putc("\fSENHA : ");
       delay_ms(500);
       luz = 300;
       while(!kbd_pressed())
         {
         if (luz > 0)
            {
            luz --;
            pisca ++;
            if (pisca % 10==0)
               output_high(PIN_C7);
            else
               output_low(PIN_C7);
//            printf(lcd_putc,"\f==> %li", luz);
            }
         else
            {
            pisca ++;
            output_low(PIN_E1);
            if (pisca % 20==0) 
               {
               output_high(PIN_C7);
               pisca=0;
               }
            else
               output_low(PIN_C7);
            }
         delay_ms(10);
         }
       senha=pegasenha();
       tentativas ++;
       if (senha != gravada)
          {
          printf(lcd_putc,"\fERRO !!!");
          output_high(PIN_E2);
          delay_ms(500);
          output_low(PIN_E2);
          delay_ms(1000);
          }
       } while(senha != gravada);
    output_high(PIN_E0);
    lcd_putc("\fAcesso permitido\n****************");
    delay_ms(2000);
    output_low(PIN_E0);
    delay_ms(5000);
    }
  }

#include <16f877.h>
#device ADC=10
#use delay (clock=4000000)
#include <lcd.c>
#include <cusco.c>

long AD()
  {
  enable_interrupts(GLOBAL);    //Estas linhas configuram o leitor AD
  setup_adc_ports(RA0_ANALOG);  //Configuração do conversor AD para pino RA0
  setup_adc(ADC_CLOCK_INTERNAL);//Configuração do clock do conversor AD
  set_adc_channel(0);           //Congiguração do canal do conversor AD
  return(read_adc());
  }

void main()
  {
  short inverte=1, barra=1, vai=1;
  int x=0, SAIDA;
  TRISD=0xff;
  TRISC=0x00;
  PORTC=0x0f;
  while(!PORTD)
   {
   x ++;
   if (x > 230) beep(LIGA);
   else         beep(DESLIGA);
   if (x == 0)  PORTC = ~PORTC;
   delay_ms(2);
   }
  PORTC=1;
  while(1)
   {
   x ++;
   switch(x)
     {
     case  0: rele_1(LIGA);
              barra ++;
              break;
     case 20: rele_2(LIGA);
              break;
     case 40: rele_1(DESLIGA);
              break;
     case 50: rele_2(DESLIGA);
              break;
     case 70: rele_1(LIGA);
              break;
     case 80: rele_1(DESLIGA);
              rele_2(LIGA);
              break;
     case 200:
              beep(LIGA);
              delay_ms(10);
              beep(DESLIGA);
              break;
     case 240:barra=!barra;
              break;
     case 100:if (barra==inverte)
                 inverte = !inverte;
              break;
     default: if (PORTC == 0)   PORTC = 1;
              if (inverte)
                 SAIDA = ~PORTC;
              else
                 SAIDA = PORTC;
              if (SAIDA >= 128) vai = 0;
              if (SAIDA <= 1)   vai = 1;
              if (vai)
                 {
                 SAIDA = SAIDA << 1;
                 if (barra) SAIDA++;
                 }
              else
                 {
                 SAIDA = SAIDA >> 1;
                 }
              if (inverte) PORTC=~SAIDA;
              else         PORTC= SAIDA;
              delay_ms(AD()/4);
     }
   }
  }

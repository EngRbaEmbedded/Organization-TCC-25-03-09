/*
O OBJETIVO DESTE PROGRAMA É TESTAR O BUZZER DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - Buzzer

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz

void teste_buzzer()
 {
 int i,f;
 for(i=0;i<3;i++)           // repete o que tem abaixo 3 vezes
   {
   output_high(PIN_E2);     // ativa o buzzer
   delay_ms(100);           // tempo em milesimos de segundo
   output_low(PIN_E2);      // desativa o buzzer
   delay_ms(300);
   }
 for (i=0; i<10; i++)       // repete 10 vezes
   {
   for (f=0;f<255;f++)      // laco para produzir frequencia decrescente
     {
     output_high(PIN_E2);
     delay_us(100);
     output_low(PIN_E2);
     delay_us(f);
     }
   for (f=255;f>0;f--)      // laco para produzir frequencia crescente
     {
     output_high(PIN_E2);
     delay_us(100);
     output_low(PIN_E2);
     delay_us(f);
     }
   }
 }

void main()
  {
  int CONT = 0;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  output_e(0); // ZERA TODO O PORTE (incluindo os reles)
  while(1)
    {
    teste_buzzer();
    delay_ms(1000);
    }
  }  

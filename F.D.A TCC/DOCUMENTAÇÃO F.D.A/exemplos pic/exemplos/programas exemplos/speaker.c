/*
O OBJETIVO DESTE PROGRAMA É TESTAR O SPEAKER COMO ALTERNATIVA PARA GERAR AUDIO NA ESTAÇÃO CUSCOPIC.
UM SPEAKER (NÃO OSCILADOR) NÃO IRÁ GERAR AUDIO SOZINHO COMO O PIEZOELETRIC BUZZER.
PARA GERAR AUDIO, IREMOS OSCILAR O PINO E2, LIGANDO-O E DESLIGANDO-O POR UM PERÍODO DE TEMPO
E ASSIM GERANDO O ÁUDIO ESPERADO.

SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - SPEAKER

DANIEL CORTELETTI, SETEMBRO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
#define SPEAKER PIN_E2        // aqui você determina onde esta conectado o speaker


/*
Funcao SOM ...
parametros :
comprimento de onda

numero de ciclos

A função precisa ainda de uns ajustes, mas o efeito é interessante.
*/
void som(long int compr, long int ciclos)
 {
 compr = compr / 2;
 if (compr < 1) compr = 1;
 while(1)
    {
    output_high(SPEAKER);
    delay_us(compr);
    output_low(SPEAKER);
    delay_us(compr);
    if (ciclos > compr)
       ciclos -= compr;
    else
       break;
    }
 }


/*
Funcao BEEP ...
só para emitir um alerta sonoro (funciona em speaker e em piezo buzzer)
*/
void beep()
 {
 int cont = 200;
 while(cont > 0)
   {
   output_high(SPEAKER);
   delay_us(100);
   output_low(SPEAKER);
   delay_us(200);
   cont --;
   }
 cont = 200;
 while(cont > 0)
   {
   output_high(SPEAKER);
   delay_us(50);
   output_low(SPEAKER);
   delay_us(100);
   cont --;
   }
 }



void main()
  {
  long CONT = 100;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  output_e(0); // ZERA TODO O PORTE (incluindo os reles)
  while(1)
    {
    cont += 1;
    if (cont > 300) cont = 100;
    som( cont, 500);
    if (input(PIN_D0))
       {
       while(1)
         {
         beep();
         delay_ms(1000);
         if (input(PIN_D1)) break;
         }
       }
    }
  }

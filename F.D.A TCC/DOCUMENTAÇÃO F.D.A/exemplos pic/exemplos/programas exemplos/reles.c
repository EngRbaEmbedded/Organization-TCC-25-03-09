/*
O OBJETIVO DESTE PROGRAMA É TESTAR OS RELES DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - Relés

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz

void main()
  {
  int CONT = 0;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  while(1)
    {
    output_high(PIN_E0); // LIGA O RELE 1
    output_high(PIN_E1); // LIGA O RELE 2
    delay_ms(5000);      // espera cinco segundos.
    output_low(PIN_E0); // DESLIGA O RELE 1
    delay_ms(2000);      // espera dois segundos.
    output_low(PIN_E0); // DESLIGA O RELE 2
    delay_ms(2000);      // espera dois segundos.
    for (cont = 0; cont < 10; cont ++)  // por 10 vezes, ele fará as instruções entre as chaves abaixo
      {
      OUTPUT_HIGH(PIN_E0);    // liga RELE1
      OUTPUT_LOW(PIN_E1);     // desliga RELE2
      delay_ms(500);          // TEMPO
      OUTPUT_HIGH(PIN_E1);    // liga RELE2
      OUTPUT_LOW(PIN_E0);     // desliga RELE1 
      delay_ms(500);          // TEMPO
      }
    }
  }  

/*
O OBJETIVO DESTE PROGRAMA É TESTAR A PRIMEIRA ENTRADA AD DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - Potenciômetro (etrada analógica)
   - Leds das entradas
   - Leds das saídas
   
DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#device ADC=10                // define que o AD utilizado será de 10 bits
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
#BYTE PORTC = 0x07            // define que PORTC é o file register no endereço 07H
#BYTE PORTD = 0x08            // idem para o PORTD no endereço 08H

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
  long LIDO;
  set_tris_c(0);    // define o port C como saída
  set_tris_d(0);    // define o port D como saída 
  while(1)
     {
     LIDO = AD();   // busca o valor do AD, que vai de 0 a 1023. Usa uma função (subrotina) descrita anteriormente.
     PORTC = 0;
     while(LIDO > 110)  // vai extraindo 110 unidades de LIDO enquando ele for maior que 110.
        {
        PORTC = PORTC << 1;   // desloca os bits do PORTC para a esquerda.
        PORTC = PORTC + 1;    // soma um ao PORTC, acionando o bit menos significativo.
        LIDO  = LIDO - 110;
        }
     PORTD=~PORTC; // o PORTD vai exibir o complemento do PORTC - todos os bits negados.
     }
  }  

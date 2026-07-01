/*
O OBJETIVO DESTE PROGRAMA É DEMONSTRAR O USO DA EEPROM, REGISTRANDO VALORES LIDOS POR UMA ENTRADA AD EM 60 MINUTOS, MINUTO A MINUTO.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - AD
   - DISPLAY LCD
   - ENTRADA DIGITAL (chave D0 para listar dados)

DANIEL CORTELETTI, SETEMBRO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#device ADC=8
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
#include <lcd.c>


int AD()
  {
  enable_interrupts(GLOBAL);    //Estas linhas configuram o leitor AD
  setup_adc_ports(RA0_ANALOG);  //Configuração do conversor AD para pino RA0
  setup_adc(ADC_CLOCK_INTERNAL);//Configuração do clock do conversor AD
  set_adc_channel(0);           //Congiguração do canal do conversor AD
  return(read_adc());           //Retorna um valor de 8 bits (int)
  }

void lista_valores()
  {
  int aux, qtde, tot;
  qtde = read_eeprom(0);
  aux = 1;
  tot = read_eeprom(0);
  while(aux < qtde + 1)
    {
    printf(lcd_putc,"\fValor %u/%u\n==> %u", aux, tot, read_eeprom(aux));
    delay_ms(2000);
    aux ++;
    }
  lcd_putc("\fFim...");
  delay_ms(2000);
  }

void armazena_valor()
  {
  int aux;
  aux = read_eeprom(0) + 1;  // resgata o indice e o incrementa
  if (aux == 0) aux = 1;
  write_eeprom(aux, AD());   // salva o dado na proxima posicao livre
  write_eeprom(0, aux);      // salva o indice
  }


void reseta_dados()  // zera dados da posição zero da EEPROM, onde será armazenado o índice de leitura
  {
  write_eeprom(0, 0); // reinicia o indice, salvando-o na eeprom.
  }


void main()
  {
  int conta_tempo=60;
  lcd_init();
  while(1)
    {
    if (input(PIN_D1))
       {
       reseta_dados();
       lcd_putc ("\fDados reiniciados.");
       delay_ms(1000);
       }
    if (input(PIN_D0))
       lista_valores();
    conta_tempo --;       
    printf(lcd_putc,"\fQtde %u AD %u\nProx: %u seg.", read_eeprom(0), AD(), conta_tempo);
    if (conta_tempo == 0)
       {
       lcd_putc("\fArmazenando ...");
       armazena_valor();
       conta_tempo = 60;
       }
    delay_ms(1000);
    }
  }

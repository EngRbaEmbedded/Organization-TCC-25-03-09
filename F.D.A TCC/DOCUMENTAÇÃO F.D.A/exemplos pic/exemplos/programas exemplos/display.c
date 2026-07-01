/*
O OBJETIVO DESTE PROGRAMA É TESTAR O DISPLAY LCD DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - LCD

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
#define use_portb_lcd true
#include <lcd.c>              // agora teremos que usar as funções de LCD.

int strlen(char s[])
  {
  int cont = 0;
  while(s[cont]>0)
    {
    cont ++;
    }
  return(cont);
  }


void corremensagem2()
  {
  signed int aux, i = -16, cont;
  char msg2[] = "Primeiro semestre de 2004 by Daniel Corteletti";
  while(i < strlen(msg2))
    {
    if (i%5<2) lcd_putc("\f---{CUSCOPiC}---");
    else       lcd_putc("\f");
    lcd_gotoxy(1,2);
    aux = i;
    while(aux < 0)
      {
      lcd_putc(" ");
      aux ++;
      }
    cont = 0;
    while(cont < 16)
      {
      if (aux < strlen(msg2))
         lcd_putc(msg2[aux++]);
      else
         lcd_putc(" ");
      cont ++;
      }
    i ++;
    delay_ms(200);
    }
  }

void corremensagem3()
  {
  signed int aux, i = -16, cont;
  char msg3[] = "www.cuscopic.webhop.org - cuscopic@yahoogrupos.com.br ";
  while(i < strlen(msg3))
    {
    if (i%2) lcd_putc("\f---{CUSCOPiC}---");
    else     lcd_putc("\f");
    lcd_gotoxy(1,2);
    aux = i;
    while(aux < 0)
      {
      lcd_putc(" ");
      aux ++;
      }
    cont = 0;
    while(cont < 16)
      {
      if (aux < strlen(msg3))
         lcd_putc(msg3[aux++]);
      else
         lcd_putc(" ");
      cont ++;
      }
    lcd_putc(" ");
    i ++;
    delay_ms(200);
    }
  }

void teste_lcd()
 {
 corremensagem2();
 corremensagem3();
 delay_ms(1000);
 }


void main()
  {
  int CONT = 0;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  output_e(0); // ZERA TODO O PORTE (incluindo os reles)
  lcd_init(); // IMPORTANTE.. para usar o LCD é preciso inicializa-lo. Esta funcao faz isso.
  while(1)
    {
    teste_lcd();
    delay_ms(1000);
    }
  }

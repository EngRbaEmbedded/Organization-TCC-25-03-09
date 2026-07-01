/*
*************
IMPORTANTE : PARA ESTE PROGRAMA FUNCIONAR, É NECESSÁRIO POSSUIR A BIBLIOTECA MODIFICADA LCD.C NA MESMA
             PASTA ONDE ESTÁ GRAVADO ESTE PROGRAMA.

*************

O OBJETIVO DESTE PROGRAMA É TESTAR O DISPLAY LCD DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - LCD

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
//#define use_portb_lcd true  // para a biblioteca lcd.c modificada, somente será usado o PORTB, dispensando esta linha
#include "lcd.c"              // agora teremos que usar as funções de LCD. Será utilizado o LCD.C modificado, contendo
                              // instruções de rolagem e usando somente o PORTB.

void main()
  {
  int i;
  lcd_init(); // IMPORTANTE.. para usar o LCD é preciso inicializa-lo. Esta funcao faz isso.
  while(1)
    {
    lcd_putc("\fTESTE"); // o \f é para limpar o display
    delay_ms(1000);

    lcd_putc("\fCURSOR LIGADO"); 
    lcd_cursor_on();  // esta instrução liga o cursor
    delay_ms(5000);

    lcd_putc("\fCURSOR PISCA");
    lcd_cursor_blink(); // esta ativa o cursor piscante
    delay_ms(5000);

    lcd_putc("\fCURSOR DESLIGADO");
    lcd_cursor_off(); // esta instrução desliga o cursor
    delay_ms(5000);

    lcd_putc("\fROLA PARA ESQUERDA");
    delay_ms(3000);
    for (i=0; i < 16; i ++)
        {
        lcd_shift_left();  // esta instrução desloca (rola) o texto do display para a esquerda
        delay_ms(500);
        }

    lcd_putc("\fROLA PARA DIREITA");
    delay_ms(3000);
    for (i=0; i < 16; i ++)
        {
        lcd_shift_right(); // esta instrução rola o texto do lcd para a direita
        delay_ms(500);
        }

    }
  }

/*
O OBJETIVO DESTE PROGRAMA É TESTAR O TECLADO MATRICIAL DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - LCD
   - TECLADO

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz
#include <lcd.c>              // agora teremos que usar as funções de LCD. 




/*

*********************************************************************************
FUNCOES DE TECLADO


esta função retorna o código da tecla pressionada, conforme a seguinte tabela :

00h - TECLA 0 PRESSIONADA
01h - TECLA 1 PRESSIONADA
02h - TECLA 1 PRESSIONADA
03h - TECLA 1 PRESSIONADA
04h - TECLA 1 PRESSIONADA
05h - TECLA 1 PRESSIONADA
06h - TECLA 1 PRESSIONADA
07h - TECLA 1 PRESSIONADA
08h - TECLA 1 PRESSIONADA
09h - TECLA 1 PRESSIONADA
10h - TECLA 1 PRESSIONADA
11h - TECLA 1 PRESSIONADA
FFh - NENHUMA TECLA PRESSIONADA
*/
#byte TRIS_KBD = 0x86 // define o endereço do TRISB
#byte PORT_KBD = 0x06 // define o endereço do PORTB, onde supostamente está o teclado
int le_kb() 
  { 
  unsigned int salvatris, salvaporto;
  salvatris = TRIS_KBD;
  salvaporto = PORT_KBD;

  // verificar se a tecla 1 está pressionada.
  output_b(0x00);
  output_high(PIN_B6);
  if (input(PIN_B7))
     {
     output_b(0xFE);
     output_low(PIN_B7);
     if (!input(PIN_B6))
        return(0x01);
     }

  // verificar se a tecla 2 está pressionada.
  output_b(0x00);
  output_high(PIN_B4);
  if (input(PIN_B7))
     {
     output_b(0xFE);
     output_low(PIN_B7);
     if (!input(PIN_B4))
        return(0x02);
     }

  // verificar se a tecla 3 está pressionada.
  output_b(0x00);
  output_high(PIN_B1);
  if (input(PIN_B7))
     {
     output_b(0xFE);
     output_low(PIN_B7);
     if (!input(PIN_B1))
        return(0x03);
     }

  // verificar se a tecla 4 está pressionada.
  output_b(0x00);
  output_high(PIN_B5);
  if (input(PIN_B6))
     {
     output_b(0xFE);
     output_low(PIN_B6);
     if (!input(PIN_B5))
        return(0x04);
     }

  // verificar se a tecla 5 está pressionada.
  output_b(0x00);
  output_high(PIN_B4);
  if (input(PIN_B5))
     {
     output_b(0xFE);
     output_low(PIN_B5);
     if (!input(PIN_B4))
        return(0x05);
     }

  // verificar se a tecla 6 está pressionada.
  output_b(0x00);
  output_high(PIN_B1);
  if (input(PIN_B5))
     {
     output_b(0xFE);
     output_low(PIN_B5);
     if (!input(PIN_B1))
        return(0x06);
     }

  // verificar se a tecla 7 está pressionada.
  output_b(0x00);
  output_high(PIN_B6);
  if (input(PIN_B3))
     {
     output_b(0xFE);
     output_low(PIN_B3);
     if (!input(PIN_B6))
        return(0x07);
     }

  // verificar se a tecla 8 está pressionada.
  output_b(0x00);
  output_high(PIN_B4);
  if (input(PIN_B3))
     {
     output_b(0xFE);
     output_low(PIN_B3);
     if (!input(PIN_B4))
        return(0x08);
     }

  // verificar se a tecla 9 está pressionada.
  output_b(0x00);
  output_high(PIN_B1);
  if (input(PIN_B3))
     {
     output_b(0xFE);
     output_low(PIN_B3);
     if (!input(PIN_B1))
        return(0x09);
     }

  // verificar se a tecla 0 está pressionada.
  output_b(0x00);
  output_high(PIN_B4);
  if (input(PIN_B2))
     {
     output_b(0xFE);
     output_low(PIN_B2);
     if (!input(PIN_B4))
        return(0x00);
     }

  // verificar se a tecla * está pressionada.
  output_b(0x00);
  output_high(PIN_B2);
  if (input(PIN_B6))
     {
     output_b(0xFE);
     output_low(PIN_B6);
     if (!input(PIN_B2))
        return(0x10);
     }

  // verificar se a tecla # está pressionada.
  output_b(0x00);
  output_high(PIN_B1);
  if (input(PIN_B2))
     {
     output_b(0xFE);
     output_low(PIN_B2);
     if (!input(PIN_B1))
        return(0x11);
     }

  return(0xff);
  }  

// fim da função de teclado LE_KB()
// ****************************************************************************************

/*
funcao inteiro_kb()
retorna um valor do tipo INT32 (até 4 digitos) lidos via teclado, escrevendo ou nao o valor
no display, na posicao onde estiver o cursor.

uso: 

INT32 x;

x = inteiro_kb(0);  <--- mostra o valor digitado.

ou 

x = inteiro_kb(1);  <--- mostra asteriscos no lugar do valor digitado

ou

x = inteiro_kb(2); <--- nao mostra nada mas busca valor do teclado

o valor deverá ser inserido usando o teclado numerico matricial.
o valor finaliza com um enter (ou #)
a funcao retornará o valor digitado ou -1 se for cancelado com um (*)
*/


signed long inteiro_kb(int echo)
 {
 int cont=0;
 int32 lido=0;
 int tecla;
 while(1)
   {
   tecla = le_kb();
   if (tecla == 0xff) 
      continue;
   if (tecla == 0x11)
      return(lido);
   if (tecla == 0x10)
      return(-1);
   delay_ms(10);
   if (cont < 4)
      {
      cont ++;
      lido = lido * 10;
      lido = lido + tecla;
      if(echo == 0) printf(lcd_putc,"%i",tecla);
      if(echo == 1) lcd_putc("*");
      output_high(pin_e2);
      delay_ms(10);
      output_low(pin_e2);
      }
   else
      {
      output_high(pin_e2);
      delay_ms(100);
      output_low(pin_e2);
      }
   while(tecla == le_kb());
   } 
 }
// FIM DAS ROTINAS DE TECLADO PARA CUSCOPIC
//*******************************************************************************


void testa_valor()
  {
  signed long X;
  lcd_putc("\fTESTAR AQUISICAO\nNUMERICA.");
  delay_ms(2000);
  lcd_putc("\fDIGITE UM NRO:\n");
  X = inteiro_kb(0);
  if (X >= 0)
     printf(lcd_putc, "\fVoce digitou\n==> %li", X);
  else
     lcd_putc("\fVoce cancelou.");
  delay_ms(5000);

  lcd_putc("\fDIGITE UMA SENHA\n");
  X = inteiro_kb(1);
  if (X >= 0)
     printf(lcd_putc, "\fVoce digitou\n==> %li", X);
  else
     lcd_putc("\fVoce cancelou.");
  delay_ms(5000);

  lcd_putc("\fNRO OCULTO\n");
  X = inteiro_kb(2);
  if (X >= 0)
     printf(lcd_putc, "\fVoce digitou\n==> %li", X);
  else
     lcd_putc("\fVoce cancelou.");
  delay_ms(5000);
  }


void main()
  {
  int lido;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  output_e(0); // ZERA TODO O PORTE (incluindo os reles)
  lcd_init(); // IMPORTANTE.. para usar o LCD é preciso inicializa-lo. Esta funcao faz isso.
  while(1)
    {
    do {
       lido = le_kb();
       if (lido == 0xff)
          {
          lcd_putc("\fPRESS. UMA TECLA\nOU PRESS. D0");
          delay_ms(50);
          if (input(PIN_D0))
             testa_valor();
          }
       } while(lido == 0xff);
    output_high(PIN_E2);
    delay_ms(10);
    output_low(PIN_E2);
    lcd_putc("\fPress.: ");    
    if (lido < 10) printf(lcd_putc, "%i", lido);
    else 
       {
       if (lido == 0x10)     lcd_putc ("*");
       else       
          if (lido == 0x11)  lcd_putc ("#");
       }
    delay_ms(100);
    while(le_kb() == lido);
    }
  }  

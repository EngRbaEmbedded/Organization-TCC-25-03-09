#include <c:\picc\examples\16f877.h>
#device ADC=10
#use delay (clock=4000000)
#define use_portb_lcd true
#include <lcd.c>

/*
*********************************************************************************
FUNCOES DE TECLADO
Baseada no layout da CUSCO IHM

B7----[ ]---[ ]---[ ]
       |     |     |
B5----[ ]---[ ]---[ ]
       |     |     |
B3----[ ]---[ ]---[ ]
       |     |     |
B2----[ ]---[ ]---[ ]
       |     |     |
       |     |     |
       B6    B4   B1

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

int le_kb()
  {
  output_b(0x7E); //01111110
  if (!input(PIN_B6)) return(0x01);
  if (!input(PIN_B4)) return(0x02);
  if (!input(PIN_B1)) return(0x03);
  output_b(0xDE); //11011110
  if (!input(PIN_B6)) return(0x04);
  if (!input(PIN_B4)) return(0x05);
  if (!input(PIN_B1)) return(0x06);
  output_b(0xF6); //11110110
  if (!input(PIN_B6)) return(0x07);
  if (!input(PIN_B4)) return(0x08);
  if (!input(PIN_B1)) return(0x09);
  output_b(0xFA); //11111010
  if (!input(PIN_B6)) return(0x10);
  if (!input(PIN_B4)) return(0x00);
  if (!input(PIN_B1)) return(0x11);
  return(0xFF); // caso nada tenha sido pressionado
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

short kbd_pressed()
  {
  return(le_kb() != 0xff);
  }
// FIM DAS ROTINAS DE TECLADO PARA CUSCOPIC IHM
//*******************************************************************************

long pegasenha()
  {
  int cont;
  int tecla;
  long retorno = 0, aux;
//  lcd_putc("\n");
  for (cont = 0; cont < 5; cont ++)
    {
    aux = 10000;
    while(!kbd_pressed())
      {
      aux --;
      delay_ms(1);
      if (!aux) return(0);
      }
    output_high(PIN_E1);
    output_low(PIN_E2);
    tecla = le_kb();
    output_high(pin_e2);
    delay_ms(50);
    output_low(pin_e2);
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
  long gravada = 1234;
  long luz=0;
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
            output_high(PIN_E1);
            pisca ++;
            if (pisca > 30)
               output_high(PIN_C0);
            if (pisca > 60)
               {
               output_low(PIN_C0);
               pisca = 0;
               }
//            printf(lcd_putc,"\f==> %li", luz);
            }
         else
            {
            pisca ++;
            output_low(PIN_E1);
            if (pisca > 50)
               {
               output_high(PIN_C0);
               pisca=0;
               }
            else
               output_low(PIN_C0);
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

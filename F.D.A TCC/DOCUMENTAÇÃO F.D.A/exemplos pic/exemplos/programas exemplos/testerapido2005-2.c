#include <16f877.h>
#device ADC=10
#use delay (clock=10000000)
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


void teste_portc()
  {
#byte PORTC=0x07
  int s=1, cont=80;
  set_tris_c(0);
  lcd_putc("\fTESTANDO PORTC");
  set_tris_c(0);
  PORTC=0;
  while(cont > 0)
    {
    PORTC = PORTC ^ s;
    s = s << 1;
    if (!s) s = 1;
    delay_ms(50);
    cont --;
    }
  }

void teste_portd()
  {
#byte PORTD=0x08
  int s=1, cont=80;
  set_tris_d(0);
  lcd_putc("\fTESTANDO PORTD");
  set_tris_c(0);
  PORTD=0;
  while(cont > 0)
    {
    PORTD = PORTD ^ s;
    s = s << 1;
    if (!s) s = 1;
    delay_ms(50);
    cont --;
    }
  }

void teste_portd_entrada()
  {
  long cont=800;
  int STATUS = 0, LIDO = 0, LIDOANT = 0;
  lcd_putc("\fTESTANDO PORTD\nPRESS. CHAVES");
  while(cont > 0)
    {
    cont --;
    set_tris_d(0xff);
    delay_ms(1);
    LIDO = input_d();
    set_tris_d(0x00);
    output_d(STATUS);
    if (!LIDO) LIDOANT = 0;
    if (LIDO != LIDOANT)
       {
       STATUS = STATUS ^ LIDO;
       LIDOANT = LIDO;
       }
    delay_ms(10);
    }
  }

void teste_lcd()
  {
  int i;
  lcd_putc("\fTESTANDO O LCD");
  delay_ms(2000);
  lcd_putc("\f");
  for (i = 0; i < 32; i ++)
    {
    if (i == 16) lcd_putc("\n");
    lcd_putc("X");
    delay_ms(10);
    }
  delay_ms(3000);
  lcd_putc("\fCUSCOPIC V.4\n================");
  }

int espera(int x)
  {
  long cont = 2000;
  while(cont > 0)
    {
    if (le_kb() == x)
       {
       lcd_putc("^");
       return(1);
       }
    delay_ms(1);
    cont --;
    }
  lcd_putc("?");
  return(0);
  }


void teste_teclado()
  {
  int cont = 0;
  lcd_putc("\fTESTANDO O \nTECLADO");
  delay_ms(2000);
  lcd_putc("\f=> 0123456789*#\n=> ");
  cont += espera(0x00);
  cont += espera(0x01);
  cont += espera(0x02);
  cont += espera(0x03);
  cont += espera(0x04);
  cont += espera(0x05);
  cont += espera(0x06);
  cont += espera(0x07);
  cont += espera(0x08);
  cont += espera(0x09);
  cont += espera(0x10);
  cont += espera(0x11);
  delay_ms(500);
  printf(lcd_putc,"\fTestadas %i\nteclas OK",cont);
  delay_ms(2500);
  }

void teste_AD()
  {
  long tempo=500, X;
  int AUX;
  set_tris_c(0);
  enable_interrupts( GLOBAL );
  setup_adc(  ADC_CLOCK_INTERNAL  );
  setup_adc_ports( RA0_ANALOG );
  set_adc_channel(1);
  delay_ms(2000);
  while(tempo>0)
    {
    X = read_adc();
    delay_ms(20);
    printf(lcd_putc,"\fTeste AD\nValor ==> %li", X);
    AUX=1;
    while(X > 127)
      {
      AUX = (AUX << 1) + 1;
      X -= 127;
      }
    tempo--;
    output_c(AUX);
    }
  }

void teste_reles()
  {
  int aux;
  lcd_putc("\fRELE1");
  delay_ms(1000);
  for(aux=0; aux < 5; aux ++)
    {
    output_high(PIN_E0);
    delay_ms(500);
    output_low(PIN_E0);
    delay_ms(500);
    }
  lcd_putc("\fRELE2");
  delay_ms(1000);
  for(aux=0; aux < 5; aux ++)
    {
    output_high(PIN_E1);
    delay_ms(500);
    output_low(PIN_E1);
    delay_ms(500);
    }
  }

void teste_buzzer()
 {
 int i,f;
 lcd_putc("\fTestando buzzer");
 for(i=0;i<3;i++)
   {
   output_high(PIN_E2);
   delay_ms(100);
   output_low(PIN_E2);
   delay_ms(300);
   }
 for (i=0; i<10; i++)
   {
   for (f=0;f<255;f++)
     {
     output_high(PIN_E2);
     delay_us(100);
     output_low(PIN_E2);
     delay_us(f);
     }
   for (f=255;f>0;f--)
     {
     output_high(PIN_E2);
     delay_us(100);
     output_low(PIN_E2);
     delay_us(f);
     }
   }
 }

void teste_pwm()
 {
 long duty;
 int x;
 int P1, P2;
 setup_ccp1(CCP_PWM);
 setup_ccp2(CCP_PWM);
 setup_timer_2(T2_DIV_BY_1, 127, 1);
 lcd_putc("\fPWM...");
 for (x=0;x<2;x++)
  {
  for(duty=0;duty<1023;duty++)
    {
    P2=duty/10;
    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }
 for(duty=1023;duty>0;duty--)
    {
    P2=duty/10;
    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }
  }
 setup_ccp1(CCP_OFF);
 setup_ccp2(CCP_OFF);
 }
/*
void teste_serial()
  {
  #use  RS232(baud=9600, parity=E, bits=8, xmit=PIN_C6,rcv=PIN_C7)
  int i;
  lcd_putc("\fTESTANDO RS232");
  printf("\n\rMENSAGEM ENVIADA PELA CUSCOPIC VIA RS232");
  printf("\n\rCONTANDO ATÉ 100");
  for (i = 0; i <= 100; i ++)
      {
      printf("\n\r%u", i);
      delay_ms(100);
      }
  printf("\n\rFIM DA MENSAGEM");
  }

*/
void teste_geral()
  {
  while(1)
    {
    teste_portc();
    teste_portd();
    teste_portd_entrada();
    teste_lcd();
    teste_teclado();
    teste_reles();
    teste_pwm();
    teste_buzzer();
    teste_ad();
//    teste_serial();
    }
  }


void main()
  {
  int aux;
  int msg = 0;
  lcd_init();
  lcd_putc("\f-= CUSCOPIC - www.cuscopic.webhop.org =-");
  lcd_putc("\n========================================");
  while(1)
    {
    lcd_shift_left();
    output_c(0x00);
    output_d(0x00);
    output_e(0x00);
    delay_ms(1);
    if (input(PIN_D0))
       teste_geral();
    aux = 0;
    do {
       aux = (aux >> 1) + 128;
       delay_ms(20);
       output_d(aux);
       } while(aux != 0xff);
    aux = 0;
    do {
       aux = (aux >> 1) + 128;
       delay_ms(20);
       output_c(aux);
       } while(aux != 0xff);
    delay_ms(150);
    output_high(pin_e1);
    delay_ms(150);
    output_high(pin_e0);
    delay_ms(150);
    output_high(pin_e2);
    delay_ms(100);
    }
  }

#include <16f877.h>
#device ADC=10
#use delay (clock=4000000)
#include <cusco.c>
#include <lcd.c>

void teste_saidas()
  {
  boolean vai=1, padrao1=0;
  int i, tempo=110;
  TRISC=0;
  PORTC=1;
  for(i = 0;i < 12; )
    {
    delay_ms(tempo);
    if (vai) PORTC=(PORTC<<1) + padrao1;
    else     PORTC=PORTC>>1;
    if (PORTC>=128)
       {
       vai=0;
       i++;
       }
    if (PORTC<=1)
       {
       vai=1;
       padrao1 = !padrao1;
       tempo-=5;
       }
    }
  for (i=0; i<5; i++)
    {
    PORTC=0xff;
    delay_ms(100);
    PORTC=0x00;
    delay_ms(100);
    }
  }

void teste_portd()
  {
  boolean vai=1, padrao1=0;
  int i, tempo=110;
  TRISD=0;
  PORTD=1;
  for(i = 0;i < 12; )
    {
    delay_ms(tempo);
    if (vai) PORTD=(PORTD<<1) + padrao1;
    else     PORTD=PORTD>>1;
    if (PORTD>=128)
       {
       vai=0;
       i++;
       }
    if (PORTD<=1)
       {
       vai=1;
       padrao1 = !padrao1;
       tempo-=5;
       }
    }
  for (i=0; i<5; i++)
    {
    PORTD=0xff;
    delay_ms(100);
    PORTD=0x00;
    delay_ms(100);
    }
  }

void mensagem(char * s)
  {
  lcd_putc(s);
  }


void teste_entradas()
  {
  int aux;
  TRISD=0xFF;
  TRISC=0;
  PORTC=0;
  PORTD=0;
  aux = PORTD;
  while(PORTC != 0xFF)
    {
    delay_ms(10);
    if (aux != PORTD)
       {
       PORTC = PORTC ^ PORTD;
       aux = PORTD;
/*       beep(1);
       delay_ms(10);
       beep(0);
       delay_ms(10);*/
       }

    }
  mensagem("\fEntradas testadas.");
  delay_ms(5000);
  }

void teste_teclado()
  {
  delay_ms(2000);
  lcd_putc("\f=> 0123456789*#\n=> ");
  while(kbd_getch(CLICK) != 0x00);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x01);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x02);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x03);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x04);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x05);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x06);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x07);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x08);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x09);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x10);  lcd_putc("!");
  while(kbd_getch(CLICK) != 0x11);  lcd_putc("!");
  delay_ms(2000);
  lcd_putc("\fTeclado OK.");
  }

void teste_AD()
  {
  long tempo=500, X;
  int AUX;
  TRISC=0;
  delay_ms(2000);
  while(tempo>0)
    {
    X = AD0();
    delay_ms(20);
    printf(lcd_putc,"\fTeste AD\nValor ==> %li", X);
    AUX=1;
    while(X > 127)
      {
      AUX = (AUX << 1) + 1;
      X -= 127;
      }
    tempo--;
    PORTC=AUX;
    }
  }

void teste_reles()
  {
  int aux;
  mensagem("\fRELE1");
  delay_ms(1000);
  for(aux=0; aux < 5; aux ++)
    {
    RELE_1(LIGA);
    delay_ms(500);
    RELE_1(DESLIGA);
    delay_ms(500);
    }
  mensagem("\fRELE2");
  delay_ms(1000);
  for(aux=0; aux < 5; aux ++)
    {
    RELE_2(LIGA);
    delay_ms(500);
    RELE_2(DESLIGA);
    delay_ms(500);
    }
  }

void teste_buzzer()
 {
 int i,f;
 mensagem("\fTestando buzzer");
 for(i=0;i<3;i++)
   {
   beep(LIGA);
   delay_ms(100);
   beep(DESLIGA);
   delay_ms(300);
   }
 for (i=0; i<10; i++)
   {
   for (f=0;f<255;f++)
     {
     beep(LIGA);
     delay_us(100);
     beep(DESLIGA);
     delay_us(f);
     }
   for (f=255;f>0;f--)
     {
     beep(LIGA);
     delay_us(100);
     beep(DESLIGA);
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
 for (x=0;x<2;x++)
  {
  for(duty=0;duty<1023;duty++)
    {
//    P2=duty/10;
//    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }
 /* for(duty=1023;duty>0;duty--)
    {
//    P2=duty/10;
//    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }*/
  }
 }

void main()
  {
  TRISA=0;
  TRISB=0xFF;
  TRISD=0x0F;
  TRISE=0x0;
  PORTC=1;
  lcd_init();
  while(1)
    {
    mensagem("\fSAIDAS DIGITAIS");
    teste_saidas();
    mensagem("\fTESTANDO PORTD\nCOMO SAIDA");
    teste_portd();
    mensagem("\fENTRADAS\nAcione-as todas");
    teste_entradas();
    mensagem("\fTEST.TECLADO");
    teste_teclado();
    mensagem("\fTESTE AD");
    teste_AD();
    mensagem("\fTESTE RELES");
    teste_reles();
    mensagem("\fTESTE BUZZER");
    teste_buzzer();
    mensagem("\fTESTE PWM");
    teste_pwm();
    }
  }

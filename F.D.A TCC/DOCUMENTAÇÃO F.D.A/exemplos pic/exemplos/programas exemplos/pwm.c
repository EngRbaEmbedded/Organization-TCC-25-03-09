/*
O OBJETIVO DESTE PROGRAMA É TESTAR O PWM DA ESTAÇÃO CUSCOPIC.
SERÃO NECESSÁRIOS OS SEGUINTES RECURSOS, ALÉM DOS RECURSOS BÁSICOS
   - Saídas

DANIEL CORTELETTI, AGOSTO DE 2004
*/

#include <16f877.h>           // porque vamos usar um PIC16F877 ou PIC16F877A
#use delay (clock=4000000)    // usado nos delays, define o CLOCK usado. No caso, 4MHz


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
//    P2=duty/10;                             // remova o comentário dessas linhas para exibir no LCD
//    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }
  for(duty=1023;duty>0;duty--)
    {
//    P2=duty/10;
//    P1=(1023-duty)/10;
//    printf(lcd_putc,"\fPWM1: %u%%\nPWM2: %u%%", P1, P2);
    set_pwm1_duty(1023-duty);
    set_pwm2_duty(duty);
    delay_ms(1);
    }
  }
 setup_ccp1(CCP_OFF);
 setup_ccp2(CCP_OFF);
 }


void main()
  {
  int CONT = 0;
  output_c(0); // ZERA TODO O PORTC
  output_d(0); // ZERA TODO O PORTD
  output_e(0); // ZERA TODO O PORTE (incluindo os reles)
  while(1)
    {
    teste_PWM();
    delay_ms(1000);
    }
  }  

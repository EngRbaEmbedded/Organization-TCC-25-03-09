#if defined(__PCM__)
#include <16F877A.h>
#device adc = 10
#use delay(clock=4000000)
#fuses XT,NOWDT,NOPROTECT,NOLVP,DEBUG,PUT,NOBROWNOUT,NOCPD,NOWRT
#define button pin_B0  
#define ig1 pin_B1 
#define ig2 pin_B2
#include <lcd.c>

//-------------------------------------------------------------------------------------------------------------------

unsigned long  tempoalta , tempobaixa , periodo , borda_de_descida , borda_de_subida;
float frequencia , etanolpor , tempC, temp, old_etanolpor, temp1, temp2;
unsigned int i, state_main, old_state_main, count;
int16 time;

void etanometro();
void galtemp();
void igtipo();
void readbutton();

//-------------------------------------------------------------------------------------------------------------------

#int_ccp2                         //INTERRUPCAO PARA ETANOMETRO
void isr()
{
   set_timer1(36);                //CORREÇÃO DO TEMPO INICIAL
   borda_de_subida = CCP_1;
   borda_de_descida = periodo = CCP_2;
}

//------------------------------------------------------------------------------------------------------------------

#int_ext                          //INTERRUPCAO PARA PUSHBUTTON
void ext_isr(void)
{  
         disable_interrupts(GLOBAL);
         time = 0;
         while(!(input(button)))
         {
         time = time + 1;
         }
         
         if(time > 150)           //DEBONCE PARA FILTRAGEM DO BOTAO
               {
                state_main = state_main + 1;
               }
                time = 0;
}   

//----------------------------------------------------------------------------------------------------------------------

//PROGRAMA PRINCIPAL---------------------------------------------------------------------------------------------

void main(void)
{
//SETUPS--------------------------------------------------------------------------------------------------------
   
   lcd_init();
   
   setup_adc_ports(RA0_ANALOG);   //SETUP PARA PORTA A0 COM ENTRADA ANALOGICA
   setup_adc(ADC_CLOCK_INTERNAL); //SETUP PARA USO DO CLOCK INTERNO NO ADC
   set_adc_channel(0);            //SETUP PARA ADC NO CANAL 0
   
   setup_timer_1(T1_INTERNAL);    // LIGA TIMER 1
   setup_ccp1(CCP_CAPTURE_RE);    // CAPTURA A CADA BORDA DE SUBIDA
   setup_ccp2(CCP_CAPTURE_FE);    // CAPTURA A CADA BORDA DE DESCIDA
   enable_interrupts(INT_CCP2);   // INTERROMPE NA BORDA DE DESCIDA
   
   setup_timer_0(RTCC_INTERNAL);  //LIGA O TIMER 0 INTERNO
   enable_interrupts(INT_EXT);    //USO DA INTERRUPCAO PELO PUSHBUTTON
   ext_int_edge(0, H_TO_L);       //INTERRUPCAO DO TIMER 0 PELO BOTAO NA BORDA DE DESCIDA
   
   
   enable_interrupts(GLOBAL);     //HABILITA A INTERRUPCAO GLOBAL
   
//---------------------------------------------------------------------------------------------------------------------   
   
//ROTINA DE INTRODUCAO NO DISPLAY------------------------------------------------------------------------------
   
   lcd_putc("\f > ");
   delay_ms(500);
   lcd_putc("\f >> ");
   delay_ms(500);
   lcd_putc("\f >>> ");
   delay_ms(500);
   lcd_putc("\f  >>> ");
   delay_ms(500);
   lcd_putc("\f H >>> ");
   delay_ms(500);
   lcd_putc("\f SH >>> ");
   delay_ms(500);
   lcd_putc("\f OSCH >>> ");
   delay_ms(500);
   lcd_putc("\f BOSCH >>> ");
   delay_ms(500);
   lcd_putc("\f  BOSCH >>> ");
   delay_ms(500);
   lcd_putc("\f < BOSCH >>> ");
   delay_ms(500);
   lcd_putc("\f << BOSCH >>> ");
   delay_ms(500);
   lcd_putc("\f <<< BOSCH >>> ");
   delay_ms(2000);
   lcd_putc("\f");
   delay_ms(500);
   lcd_putc("\f <<< BOSCH >>> ");
   lcd_putc("\n<<RBLA - CaP1>> ");
   delay_ms(1000);
   lcd_putc("\f  <<< BOSCH >>> ");
   lcd_putc("\n <<RBLA - CaP1>> ");
   delay_ms(1000);
   lcd_putc("\f <<< BOSCH >>> ");
   lcd_putc("\n<<RBLA - CaP1>> ");
   delay_ms(1000);
   lcd_putc("\f  <<< BOSCH >>> ");
   lcd_putc("\n <<RBLA - CaP1>> ");
   delay_ms(1000);
   lcd_putc("\fEtanometro V2.0 \n  GS/EAP22-LA ");
   delay_ms(2000);
   lcd_putc("\f       BY \n  Rodrigo B.A.");
   delay_ms(2000);

   lcd_putc("\f       OK     \n  Press. Butt. ");
   
//----------------------------------------------------------------------------------------------------------------------   

   state_main=0;             //ZERA ESTA VARIAVEL AQUI
   old_state_main=0;         //ZERA ESTA VARIAVEL AQUI

   while(true)               //LOOP DE VAREDURA DAS FUNCOES
   { 
      switch(state_main)
                           {
                           case 1 : etanometro();
                           break;
                           case 2 : galtemp();
                           break;
                           case 3 : igtipo();
                           break;
                           case 4 : state_main = 1;
                           break;
                           }   
   }   
}

//----------------------------------------------------------------------------------------------------------------------

//FUNÇOES----------------------------------------------------------------------------------------------------------

void etanometro()
{
      if (!(old_state_main == 1))
   {
      delay_ms(100);
      lcd_putc("\fTemp.: | Ethan.:");
   }

      tempoalta = (borda_de_descida - borda_de_subida);
      tempobaixa = periodo - tempoalta;
      frequencia = ((float)(1/(periodo*0.000001)));
      old_etanolpor = etanolpor;
      etanolpor = frequencia - 59.5;                       //AJUSTE CONFORME ETANOMETRO ANTERIOR NO DINAMOMETRO
      tempC = ((float)((tempobaixa*0.1) - 198)/2.4);
      
      if ( (frequencia >= 59.4) && (frequencia < 159.6) )  // Teste de presença de sinal
      {
         delay_ms(100);
         printf(lcd_putc,"\n%3.1fßC | %3.1f%\%  ", tempC , etanolpor);
      }
      else
      {
         delay_ms(100);
         printf(lcd_putc,"\n  {No  Signal}   ");
      }
      old_state_main = 1;
      return;
}

//---------------------------------------------------------------------------------------------------------------

void igtipo()
{  
    
   int16 i = 0;

   if (!(old_state_main == 2))
   {  
      delay_ms(100);
      lcd_putc("\f Ignition Type:");
   }

   while(i<10000)
   {
     if ((input(ig1) + input(ig2)) == 0)
     {
        delay_ms(100);
        lcd_putc("\n     Double     ");
        break;
     }
     if ((input(ig1) + input(ig2)) == 1)
     {
        delay_ms(100);
        lcd_putc("\n   Sequencial   ");
        break;
     }
     i = i+1;
   }
   if (i == 10000) lcd_putc("\n {No  Ignition} ");

   old_state_main = 2;
    
   return;
}

//-------------------------------------------------------------------------------------------------------------------------

void galtemp()
{
   
   temp = temp1;
   count = 0;
   if (!(old_state_main == 3))
   {
      delay_ms(100);
      lcd_putc("\f Temp. Galeria: ");
   }
      while(count<100)                       //MEDIA PARA A LEITURA
      {
      count = count + 1;
      temp = ((float)read_adc()/2.046);
      temp1 = temp1 + temp;
      }
      temp2 = ((float)((temp1/100)-0.7));    //CALIBRACAO CONFORME APARELHO EXTERNO
   
         if (temp2 < 0.99)
         {
         delay_ms(100);
         lcd_putc("\n{Termopar: fail}");
         }
   else
   {
      delay_ms(1000);
      printf(lcd_putc,"\n     %2.1fßC      ",temp2);        
   }

   temp1 = 0;
   old_state_main=3;
   
   return;
}

//----------------------------------------------------------------------------------------------------------------


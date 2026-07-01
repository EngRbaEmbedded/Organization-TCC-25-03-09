#include <16f872.h>
#use delay (clock=4000000)
#use RS232(baud=19200, parity=E, bits=8, xmit=PIN_C6,rcv=PIN_C7)
#include "lcd.c"

#define NRO_MAQUINA 99
#define NRO_PC 01
  
short busca_rs232(char * byte_lido)
  {
  long cont = 0;
  while(!kbhit() && (++cont<50000)) delay_us(10);
  if (kbhit()) 
     {
     *byte_lido = getc();
     return(1);
     }
  return(0);
  }

/*
regra para pacote

 BYTE 0 : ABERTURA = 0xAA (quando é ACK muda para 0xAC)
 BYTE 1 : MAQUINA_ORIGEM = 00 a FF
 BYTE 2 : MAQUINA_DESTINO = 00 a FF
 BYTE 3 : NRO PACOTE (sequencial.)
 BYTE 4 : DADO
 BYTE 5 : CHECKSUM
 BYTE 6 : FECHAMENTO = 0xAB
*/

void envia_pacote_ack(char *dado, char *sequencia, char *DESTINO)
  {
  int i;
  char stream[8];
  printf(lcd_putc, "\f%2X %2X %2X %2X", NRO_MAQUINA, *DESTINO, *sequencia, *dado);
  stream[0] = 0xAC;
  stream[1] = NRO_MAQUINA;
  stream[2] = *DESTINO;
  stream[3] = *sequencia;
  stream[4] = *dado;
  stream[5] = stream[1] ^ stream[2] ^ stream[3] ^ stream[4];
  stream[6] = 0xAB;
  while(1)
  for (i = 0; i < 7; i ++) putc(stream[i]);
  }


short pega_pacote(char * byte1, char * byte2, char * m)
  {
  char stream[7];
  * byte1 = 0;
  * byte2 = 0;
  if (!busca_rs232(&stream[0])) return(0);
  if (!busca_rs232(&stream[1])) return(0);
  if (!busca_rs232(&stream[2])) return(0);
  if (!busca_rs232(&stream[3])) return(0);
  if (!busca_rs232(&stream[4])) return(0);
  if (!busca_rs232(&stream[5])) return(0);
  if (!busca_rs232(&stream[6])) return(0);
  if (stream[0] != 0xAA) return(0); // inicio do pacote
  if (stream[5] != (stream[1] ^ stream[2] ^ stream[3] ^ stream[4])) return(0);
  if (stream[6] != 0xAB) return(0);
  if (stream[2] != NRO_MAQUINA) return(0);
  *byte1 = stream[2];
  *byte2 = stream[3];
  *m = stream[1];
  return(1);
  }

short recebe_rs232(char * b1, char * b2, char * maquina)
  {
  if (!pega_pacote(b1,b2, maquina)) return(0);
  envia_pacote_ack(b1,b2, maquina);
  }


void main()
  {
  int i;
  int aux;
  char b1, b2, maquina;
  lcd_init();
  printf(lcd_putc,"\fEscrevendo dados\nrecebidos");
  printf("\n\rPROGRAMA PARA TESTAR COMUNIACAO SERIAL. DIGITE ALGO ...");
  delay_ms(1000);
  lcd_putc("\f");
  i = 0;
  while(1)
    {
/*    aux = getc();
    printf("%c",aux);
    if (i == 16) lcd_putc("\n");
    if (i >= 32)
       {
       lcd_putc("\f");
       i = 0;
       }
    lcd_putc(aux);
    i ++;*/
    if(recebe_rs232(&b1, &b2, &maquina))
      {
      printf(LCD_PUTC,"\fMaquina %i\n ( %02X %02X )",maquina,b1,b2);
      }
    }
  }

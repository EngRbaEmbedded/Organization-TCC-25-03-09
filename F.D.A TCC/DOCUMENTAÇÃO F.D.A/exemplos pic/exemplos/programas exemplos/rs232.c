#include <16f872.h>
#use delay (clock=4000000)
#use RS232(baud=9600, parity=E, bits=8, xmit=PIN_C6,rcv=PIN_C7)
#include <string.h>



void comando_set()
  {
  char comando, aux;
  int endereco=0x05;
  int tris_end=0x85;
  printf("Ativando ");
  comando = getc();
  if (comando >= 'A' && comando <= 'E')
     {
     putc(comando);
     endereco += comando - 'A';
     tris_end = endereco + 0x80;
     do {
        comando = getc();
        } while(comando < '0' || comando > '7');
     putc(comando);
     aux = 1 << (comando - '0');
     *tris_end = *tris_end & ~aux;
     *endereco = *endereco | aux;
     }
  else
     printf("! invalido");
  }

void comando_reset()
  {
  char comando, aux;
  int endereco=0x05;
  int tris_end=0x85;
  printf("Desativando ");
  comando = getc();
  if (comando >= 'A' && comando <= 'E')
     {
     putc(comando);
     endereco += comando - 'A';
     tris_end = endereco + 0x80;
     do {
        comando = getc();
        } while(comando < '0' || comando > '7');
     putc(comando);
     aux = 1 << (comando - '0');
     *tris_end = *tris_end & ~aux;
     *endereco = *endereco & ~aux;
     }
  else
     printf("! invalido");
  }

void comando_ler()
  {
  char comando, aux;
  int endereco=0x05;
  int tris_end=0x85;
  printf("Lendo ");
  comando = getc();
  if (comando >= 'A' && comando <= 'E')
     {
     putc(comando);
     endereco += comando - 'A';
     tris_end = endereco + 0x80;
     do {
        comando = getc();
        } while(comando < '0' || comando > '7');
     putc(comando);
     aux = 1 << (comando - '0');
     *tris_end = *tris_end | aux;
     aux = *endereco & aux;
     if (aux > 0)
        printf("-1-");
     else
        printf("-0-");
     }
  else
     printf("! invalido");


  }

void comando_tempo()
  {
  printf("Temporizando ");
  }




void le_comando()
  {
  char comando;
  printf("\n\rCOS => ");
  comando = getc();
  switch(comando)
     {
     case 'L' : comando_set();
                break;
     case 'D' : comando_reset();
                break;
     case 'E' : comando_ler();
                break;
     case 'T' : comando_tempo();
                break;
     case '\r': break;
     default  : printf("\rComando invalido.");
     }
  }


void main()
  {
  printf("\rTESTANDO ... ");
  while(1)
    {
    le_comando();
    }
  }

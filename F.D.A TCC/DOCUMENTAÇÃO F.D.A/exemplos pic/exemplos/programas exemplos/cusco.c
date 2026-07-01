#byte PORTA = 0x05
#byte PORTB = 0x06
#byte PORTC = 0x07
#byte PORTD = 0x08
#byte PORTE = 0x09
#byte TRISA = 0x85
#byte TRISB = 0x86
#byte TRISC = 0x87
#byte TRISD = 0x88
#byte TRISE = 0x89

#bit E1 = 0x08.0
#bit E2 = 0x08.1
#bit E3 = 0x08.2
#bit E4 = 0x08.3
#bit E5 = 0x08.4
#bit E6 = 0x08.5
#bit E7 = 0x08.6
#bit E8 = 0x08.7

#bit S1 = 0x07.0
#bit S2 = 0x07.1
#bit S3 = 0x07.2
#bit S4 = 0x07.3
#bit S5 = 0x07.4
#bit S6 = 0x07.5
#bit S7 = 0x07.6
#bit S8 = 0x07.7

#bit RELE1 = 0x09.0
#bit RELE2 = 0x09.1
#bit BUZZER = 0x09.2
#bit TRISRELE1 = 0x89.0
#bit TRISRELE2 = 0x89.1
#bit TRISBUZZER = 0x89.2
#define LIGA 1
#define DESLIGA 0
#define CLICK 1
#define NOCLICK 0


void rele_1(boolean s)
  {
  TRISRELE1 = 0;
  RELE1=s;
  }

void rele_2(boolean s)
  {
  TRISRELE2 = 0;
  RELE2=s;
  }

void beep(boolean s)
  {
  TRISBUZZER = 0;
  BUZZER=s;
  }

struct kbd_port {
                boolean B0;
                boolean B1;
                boolean B2;
                boolean B3;
                boolean B4;
                boolean B5;
                boolean B6;
                boolean B7;
                } PORT_KBD, TRIS_KBD;

#byte PORT_KBD = 0x06
#byte TRIS_KBD = 0x86
#bit KBD_CLICK = 0x09.2
#bit KBD_TRISCLICK = 0x09.2

int kbd_clickulttecla=0xff;

void kbd_manda_valor(int pino, boolean valor)
  {
  switch(pino)
    {
    case 0 : PORT_KBD.B0 = valor;             break;
    case 1 : PORT_KBD.B1 = valor;             break;
    case 2 : PORT_KBD.B2 = valor;             break;
    case 3 : PORT_KBD.B3 = valor;             break;
    case 4 : PORT_KBD.B4 = valor;             break;
    case 5 : PORT_KBD.B5 = valor;             break;
    case 6 : PORT_KBD.B6 = valor;             break;
    case 7 : PORT_KBD.B7 = valor;             break;
    }
  }

void kbd_settris(int pino, boolean valor)
  {
  switch(pino)
    {
    case 0 : TRIS_KBD.B0 = valor;             break;
    case 1 : TRIS_KBD.B1 = valor;             break;
    case 2 : TRIS_KBD.B2 = valor;             break;
    case 3 : TRIS_KBD.B3 = valor;             break;
    case 4 : TRIS_KBD.B4 = valor;             break;
    case 5 : TRIS_KBD.B5 = valor;             break;
    case 6 : TRIS_KBD.B6 = valor;             break;
    case 7 : TRIS_KBD.B7 = valor;             break;
    }
  }

boolean kbd_le_pino(int pino)
  {
  switch(pino)
    {
    case 0 : return(PORT_KBD.B0);
    case 1 : return(PORT_KBD.B1);
    case 2 : return(PORT_KBD.B2);
    case 3 : return(PORT_KBD.B3);
    case 4 : return(PORT_KBD.B4);
    case 5 : return(PORT_KBD.B5);
    case 6 : return(PORT_KBD.B6);
    case 7 : return(PORT_KBD.B7);
    }
  }

boolean kbd_cruzado (int pino1, int pino2)
  {
  unsigned int salvatris, salvaporto;
  boolean retorno=1;
  salvatris = TRIS_KBD;
  salvaporto = PORT_KBD;
  kbd_settris(pino1,1);
  kbd_settris(pino2,0);
  kbd_manda_valor(pino1,1);
  kbd_manda_valor(pino2,0);
  delay_ms(2);
  if (kbd_le_pino(pino1)) retorno=0;
  kbd_settris(pino1,1);
  kbd_settris(pino2,0);
  kbd_manda_valor(pino1,0);
  kbd_manda_valor(pino2,1);
  delay_ms(2);
  if (!kbd_le_pino(pino1)) retorno=0;
  TRIS_KBD = salvatris;
  PORT_KBD = salvaporto;
  return(retorno);
  }

// retorna verdadeiro se alguma tecla está sendo pressionada
boolean kbd_pressed()
  {
  int i,j;
  for (i=1; i<8; i++)
     for (j=i+1; j<8; j++)
         if (kbd_cruzado(i,j))
             return(1);
  kbd_clickulttecla=0xff;
  return(0);
  }

int kbd_idtecla(int i, int j)
  {
  int aux;
  if (i > j)
     {
     aux = i;
     i = j;
     j = aux;
     }
  if ((i == 6) && (j == 7)) return(0x01);
  if ((i == 4) && (j == 7)) return(0x02);
  if ((i == 1) && (j == 7)) return(0x03);
  if ((i == 5) && (j == 6)) return(0x04);
  if ((i == 4) && (j == 5)) return(0x05);
  if ((i == 1) && (j == 5)) return(0x06);
  if ((i == 3) && (j == 6)) return(0x07);
  if ((i == 3) && (j == 4)) return(0x08);
  if ((i == 1) && (j == 3)) return(0x09);
  if ((i == 2) && (j == 6)) return(0x10);
  if ((i == 2) && (j == 4)) return(0x00);
  if ((i == 1) && (j == 2)) return(0x11);
  return(0x1f);
  }

int kbd_getch(boolean click)
  {
  int i,j,r=0;
  for (i=1; i<8; i++)
     for (j=i+1; j<8; j++)
         if (kbd_cruzado(i,j))
             {
             r = kbd_idtecla(i,j);
             if (click && r != kbd_clickulttecla)
                {
                KBD_TRISCLICK=0;
                KBD_CLICK = 1;
                delay_ms(3);
                KBD_CLICK = 0;
                kbd_clickulttecla = r;
                }
             return(kbd_idtecla(i,j));
             }
  return(0xFF);
  }


long AD0()
  {
  enable_interrupts(GLOBAL);    //Estas linhas configuram o leitor AD
  setup_adc_ports(RA0_ANALOG);  //Configuração do conversor AD para pino RA0
  setup_adc(ADC_CLOCK_INTERNAL);//Configuração do clock do conversor AD
  set_adc_channel(0);           //Congiguração do canal do conversor AD
  delay_us(10); 		//Espera estabilizar
  return(read_adc());
  }

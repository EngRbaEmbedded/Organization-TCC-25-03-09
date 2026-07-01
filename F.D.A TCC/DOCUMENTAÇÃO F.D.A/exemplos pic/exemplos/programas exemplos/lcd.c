
// Esta biblioteca foi modificada a partir da biblioteca original CCS, com o
// intuito de manter o padrão de programação atendendo as necessidades do LCD
// para a estação didática CUSCOPIC. A definição dos pinos é :
// PINOS PIC  PINOS LCD
//        B0  enable
//        B1  rs
//        B2  rw
//        B4  D4
//        B5  D5
//        B6  D6
//        B7  D7
//
//   Os pinos D0 a D3 do LCD não são usados.

struct lcd_pin_map {                 // This structure is overlayed
           BOOLEAN enable;           // on to an I/O port to gain
           BOOLEAN rs;               // access to the LCD pins.
           BOOLEAN rw;               // The bits are allocated from
           BOOLEAN unused;           // low order up.  ENABLE will
           int     data : 4;         // be pin B0.
        } lcd;


#byte lcd = 6
#define set_tris_lcd(x) set_tris_b(x)
#define lcd_type 2           // 0=5x7, 1=5x10, 2=2 lines
#define lcd_line_two 0x40    // LCD RAM address for the second line


BYTE const LCD_INIT_STRING[4] = {0x20 | (lcd_type << 2), 0xc, 1, 6};
                             // These bytes need to be sent to the LCD
                             // to start it up.


                             // The following are used for setting
                             // the I/O port direction register.

struct lcd_pin_map const LCD_WRITE = {0,0,0,0,0}; // For write mode all pins are out
struct lcd_pin_map const LCD_READ = {0,0,0,0,15}; // For read mode data pins are in

BYTE lcd_read_byte()
      {
      BYTE low,high;
      set_tris_lcd(LCD_READ);
      lcd.rw = 1;
      delay_cycles(1);
      lcd.enable = 1;
      delay_cycles(1);
      high = lcd.data;
      lcd.enable = 0;
      delay_cycles(1);
      lcd.enable = 1;
      delay_us(1);
      low = lcd.data;
      lcd.enable = 0;
      set_tris_lcd(LCD_WRITE);
      return( (high<<4) | low);
      }

void lcd_send_nibble( BYTE n )
      {
      lcd.data = n;
      delay_cycles(1);
      lcd.enable = 1;
      delay_us(2);
      lcd.enable = 0;
      }


// funcao abaixo modificada para evitar que o LCD trave o programa no caso de nao responder.

void lcd_send_byte( BYTE address, BYTE n )
      {
      int cont = 200;
      lcd.rs = 0;
      while ( bit_test(lcd_read_byte(),7) )
        {
        delay_us(50);
        cont --;
        if (!cont) break;
        }
      lcd.rs = address;
      delay_cycles(1);
      lcd.rw = 0;
      delay_cycles(1);
      lcd.enable = 0;
      lcd_send_nibble(n >> 4);
      lcd_send_nibble(n & 0xf);
      }

void lcd_init()
    {
    BYTE i;
    set_tris_lcd(LCD_WRITE);
    lcd.rs = 0;
    lcd.rw = 0;
    lcd.enable = 0;
    delay_ms(15);
    for(i=1;i<=3;++i)
       {
       lcd_send_nibble(3);
       delay_ms(5);
       }
    lcd_send_nibble(2);
    for(i=0;i<=3;++i)
       lcd_send_byte(0,LCD_INIT_STRING[i]);
    }


void lcd_gotoxy( BYTE x, BYTE y)
   {
   BYTE address;
   if(y!=1)
     address=lcd_line_two;
   else
     address=0;
   address+=x-1;
   lcd_send_byte(0,0x80|address);
   }

void lcd_putc( char c)
   {
   switch (c)
     {
     case '\f'   : lcd_send_byte(0,1);
                   delay_ms(2);
                                           break;
     case '\n'   : lcd_gotoxy(1,2);        break;
     case '\b'   : lcd_send_byte(0,0x10);  break;
     default     : lcd_send_byte(1,c);     break;
     }
   }

char lcd_getc( BYTE x, BYTE y)
    {
    char value;
    lcd_gotoxy(x,y);
    while ( bit_test(lcd_read_byte(),7) ); // wait until busy flag is low
    lcd.rs=1;
    value = lcd_read_byte();
    lcd.rs=0;
    return(value);
    }

// funcoes adicionadas por Daniel Corteletti

void lcd_cursor_on()
    {
    lcd_send_byte(0,0x0E);
    }
    
void lcd_cursor_blink()
    {
    lcd_send_byte(0,0x0F);
    }
    
void lcd_cursor_off()
    {
    lcd_send_byte(0,0x0C);
    }
    
void lcd_shift_left()
    {
    lcd_send_byte(0,0x18);
    }

void lcd_shift_right()
    {
    lcd_send_byte(0,0x1C);
    }
    

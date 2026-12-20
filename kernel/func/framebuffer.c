#define VGA_ADDR (unsigned short *)0xB8000 // vga vram başlangıç adresi
volatile unsigned short* screen = VGA_ADDR;
int cursor_pos = 0;

// volatile: sistem düzeltme yapmasın diye olduğu gibi yap demek
void print_string(char* value)
{
    for(int i=0; i < 128; i++)
    {
        if(value[i] == '\n')
        {
            int row = cursor_pos / 80;
            cursor_pos = (row+1) * 80;
            continue;
        }
        
        if(value[i] == '\0')
            break;
        
        unsigned short chr = (0x0F << 8) | value[i];
        screen[cursor_pos] = chr;
        cursor_pos++;
    }
}

void print_char(char value)
{
    unsigned short chr = (0x0F << 8) | value;
    screen[cursor_pos] = chr;
    cursor_pos++;
}



void clean_screen()
{
    unsigned short *vga = VGA_ADDR;
    for (int i = 0; i < 2000; i++)
    {
        // 16 bit yer ayırıp
        // 2 farklı 8 bit veriyi birleştirerek ekrana yazıyoruz
        // 0x07 siyah ve 0x20 boşluk
        vga[i] = 0x0720; 
    }
}


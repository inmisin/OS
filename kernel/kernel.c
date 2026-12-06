#define VGA_ADDR (char *)0xB8000 // vga vram başlangıç adresi

void print(char* value, char* screen)
{
    for(int i=0; i <= 128; i+=2)
    {
        if(value[i/2] == '\0')
            break;
        
        screen[i] = value[i/2];
        screen[i+1] = 0x0F;
    }
}


void main()
{
    char *vga = VGA_ADDR;
    print("OMER", vga);

    while(1);
}





#include "func/framebuffer.h"
#include "func/idt.h"


void main()
{ 
    idt_init();
    clean_screen();
    print_string("HELLO\n");
    print_string("OS\n");
    
    while (1);
}

#include "func/framebuffer.h"
#include "func/idt.h"
#include "func/mmu.h"


void main()
{ 
    mmu_init();
    idt_init();
    
    clean_screen();
    print_string("HELLO\n");
    print_string("OS\n");
    
    while (1);
}

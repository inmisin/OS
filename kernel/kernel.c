#include "func/framebuffer.h"
#include "func/idt.h"
#include "func/mmu.h"
#include "func/heap.h"

void main()
{
    mmu_init();
    heap_init();
    idt_init();

    clean_screen();
    print_string("Boot Basarili\n");
    print_string("KMALLOC\n");

    char* metin = (char*)kmalloc(20);

    if (metin != 0)
    {
        metin[0] = 'H';
        metin[1] = 'E';
        metin[2] = 'A';
        metin[3] = 'P';
        metin[4] = ' ';
        metin[5] = 'C';
        metin[6] = 'A';
        metin[7] = 'L';
        metin[8] = 'I';
        metin[9] = 'S';
        metin[10] = 'T';
        metin[11] = 'I';
        metin[12] = '\n';
        metin[13] = '\0';
        
        print_string(metin);
        
        kfree(metin);
        print_string("KFREE");
    }
    else
    {
        print_string("GG");
    }

    


    while (1);
}

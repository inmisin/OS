#include "mmu.h"


struct heap
{
    int size;
    int is_free;
    struct heap* next;
}__attribute__((packed));



struct heap* heap_start;

void heap_init()
{
    int empty_page = pmm_find_first_free();
    if(empty_page == -1) return;

    pmm_alloc_page(empty_page);
    unsigned int page_adress = empty_page * 4096;

    // page_adress'i bir pointer'a çevirdiğimiz için ortaya çıkan
    // tam sayının adresi biizm oluşturduğumuz heap pointer'ına atanıyor
    heap_start = (struct heap*)page_adress;

    heap_start->size = 4096 - sizeof(struct heap);
    heap_start->is_free = 1;
    heap_start->next = 0;
}

// aldığım notlar GG
void* kmalloc(unsigned int size)
{
    struct heap* current = heap_start;

    while(current != 0)
    {
        if (current->is_free && current->size >= size)
        {
            if(current->size >= size + sizeof(struct heap) + 1)
            {
                unsigned int current_addr = (unsigned int)current;
                unsigned int next_addr = current_addr + sizeof(struct heap) + size;


                struct heap* next_block = (struct heap*)next_addr;


                next_block->size = current->size - size - sizeof(struct heap);
                next_block->is_free = 1;
                next_block->next = current->next;
                
                
                current->size = size;
                current->next = next_block;
            }


            current->is_free = 0;
            return (void*)(current + 1);
        }
        current = current->next;
    }
    return 0;
}

void kfree(void* ptr)
{
    if (ptr == 0) return;
    
    struct heap* node = (struct heap*)ptr-1;
    node->is_free = 1;

    if (node->next != 0 && node->next->is_free)
    {
        node->size += sizeof(struct heap) + node->next->size;

        node->next = node->next->next;
    }
}




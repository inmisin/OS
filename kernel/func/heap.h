struct heap
{
    int size;
    int is_free;
    struct heap* next;
}__attribute__((packed));


void heap_init();

void* kmalloc(unsigned int size);

void kfree(void* ptr);


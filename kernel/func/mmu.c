#define TOTAL_PAGES 1024
#define BITMAP_SIZE (TOTAL_PAGES / 8)

unsigned char memory_bitmap[BITMAP_SIZE];
extern char end;

unsigned int page_directory[1024] __attribute__((aligned(4096)));
unsigned int first_page_table[1024] __attribute__((aligned(4096)));

void load_page_directory(unsigned int* directory) {
    // doğrudan asm yazmak yerine bu daha basit
    asm volatile("mov %0, %%cr3" : : "r"(directory) : "memory");
}

void enable_paging() {
    unsigned int cr0;
    // CR0'ın mevcut değerini okuma
    asm volatile("mov %%cr0, %0" : "=r"(cr0));
    // 31. biti 1 yapıyoruz
    cr0 |= 0x80000000;
    // Güncellenmiş değeri tekrar CR0'a yazma
    asm volatile("mov %0, %%cr0" : : "r"(cr0));
}





void pmm_alloc_page(unsigned int index)
{
    // hangi byte içinde olduğunu buluyoruz
    unsigned int byte_id = index / 8;
    // ardından o byte içinde kaçıncı bit olduğunu buluyoruz
    unsigned int bit_id = index % 8;
    // burada biti değiştiriyoruz
    memory_bitmap[byte_id] |= (1 << bit_id);
}


int pmm_find_first_free()
{
    // Tüm bitmap baytlarını gez
    for (unsigned int i = 0; i < BITMAP_SIZE; i++)
    {
        // Eğer bu bayttaki tüm bitler 1 değilse içinde boşluk var demektir
        if (memory_bitmap[i] != 0xFF) 
        {
            // O baytın içindeki 8 biti tek tek kontrol et
            for (unsigned int j = 0; j < 8; j++)
            {
                if (!(memory_bitmap[i] & (1 << j)))
                {
                    // page indexlerini döndür
                    return (i * 8) + j; 
                }
            }
        }
    }
    // Bellek tamamen dolu
    return -1; 
}



void mmu_init()
{
    for (int i = 0; i < BITMAP_SIZE; i++) {
        memory_bitmap[i] = 0;
    }

    // kernelin bittiği sayfayı bulup oraya kadar olanları dolu olarak işaretliyoruz
    unsigned int kernel_last_page = (unsigned int)&end / 4096;
    for (unsigned int p = 0; p <= kernel_last_page; p++) {
        pmm_alloc_page(p);
    }


    for (unsigned int i = 0; i < 1024; i++) {
        first_page_table[i] = (i * 0x1000) | 3;
    }
    
    page_directory[0] = ((unsigned int)first_page_table) | 3;

    for (unsigned int i = 1; i < 1024; i++) {
        page_directory[i] = 0x00000002; // Present değil Read/Write
    }

    load_page_directory(page_directory);
    
    enable_paging();
}



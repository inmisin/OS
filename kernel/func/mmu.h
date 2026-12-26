void mmu_init();

void load_page_directory(unsigned int* directory);

void enable_paging();

void pmm_alloc_page(unsigned int index);

int pmm_find_first_free();
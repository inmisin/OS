struct idt_entry {
    unsigned short base_low;
    unsigned short sel;   
    unsigned char  zero;       
    unsigned char  flags;   // default 0x8E diyeceğiz bunlara  
    unsigned short base_high;  
} __attribute__((packed));

struct idt_entry idt[256];

// hangi slota ne girecek onu belirlediğimiz fonksiyon
void set_idt_gate(int n, unsigned int handler_address)
{
    // adresi 2 16 bit parçaya ayırıyoruz
    idt[n].base_low = handler_address & 0xFFFF;
    idt[n].sel = 0x08; // kernel kodu olduğunu söylüyoruz
    idt[n].zero = 0;
    idt[n].flags = 0x8E; // bir interrupt olduğunu söylüyor
    idt[n].base_high = handler_address >> 16;
}

struct idt_register
{
    unsigned short limit;   // boyut
    unsigned int base;  // başlangıç adresi
} __attribute__((packed));


struct idt_register idtr;


// asm fonksiyonu diye böyle çağırmamız gerekiyor
extern void load_idt(void* idtr_ptr);
extern void keyboard_handler(void);


// PIC donanımdaki klavye mouse vs vs için hazırlanmış olan girdilerin mucizevi hali(donanıma gömülü)
// ve biz klavyemizi kullabilmemiz için bu aptal koda ihtiyacımız var
void pic_init() {
    // PIC'leri başlatma moduna (ICW1) sokuyoruz
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x11), "Nd"((unsigned short)0x20));
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x11), "Nd"((unsigned short)0xA0));

    // Kesme vektör offsetlerini belirliyoruz (IRQ 0-7 -> 32-39, IRQ 8-15 -> 40-47)
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x20), "Nd"((unsigned short)0x21));
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x28), "Nd"((unsigned short)0xA1));

    // Master ve Slave PIC bağlantı ayarları
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x04), "Nd"((unsigned short)0x21));
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x02), "Nd"((unsigned short)0xA1));

    // 8086/88 (MCS-80/85) modu
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x01), "Nd"((unsigned short)0x21));
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0x01), "Nd"((unsigned short)0xA1));

    // Maskeleri temizliyoruz (Tüm IRQ'ları dinlemeye açıyoruz)
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0xFD), "Nd"((unsigned short)0x21));
    __asm__ __volatile__("outb %0, %1" : : "a"((unsigned char)0xFF), "Nd"((unsigned short)0xA1));
}






void idt_init()
{
    // idt'den önce olmalı
    pic_init();

    idtr.limit = sizeof(idt)-1;
    idtr.base = (unsigned int)&idt;
    set_idt_gate(33, (unsigned int)keyboard_handler);

    load_idt(&idtr);
    __asm__ __volatile__("sti");
}


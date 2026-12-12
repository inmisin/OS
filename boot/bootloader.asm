org 0x7c00
bits 16

start:
    jmp boot

boot:
    cli                     ; Segmentleri ayarlarken kesmeleri durdur
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00          ; Stack kurulumu

    sti                     ; ⚠️ BIOS disk okuması (IRQ6) için kesmeleri tekrar AÇ!

    ; C Çekirdeğini diskten 0x500 adresine oku
    mov bx, 0x500
    mov ah, 0x02
    mov al, 2               ; 2 sektör oku
    mov ch, 0
    mov cl, 2
    mov dh, 0
    int 0x13
    jc disk_error

    cli                     ; ⚠️ Korumalı Moda geçmeden önce kesmeleri KAPAT!

    ; GDT Yükleme ve 32-Bit Moda Geçiş
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 0x1             ; CR0'ın PE bitini 1 yap
    mov cr0, eax

    jmp 0x08:init_32bit     ; Uzak Zıplama (Far Jump)

disk_error:
    cli
    hlt

; --- GDT TABLOSU ---
gdt_start:
    gdt_null:
        dd 0x0, 0x0
    gdt_code:
        dw 0xFFFF, 0x0000, 0x9A00, 0x00CF   ; 32-Bit Code Segment (0x08)
    gdt_data:
        dw 0xFFFF, 0x0000, 0x9200, 0x00CF   ; 32-Bit Data Segment (0x10)
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

[bits 32]
init_32bit:
    mov ax, 0x10            ; Veri segmenti selector'ı
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov esp, 0x90000        ; 32-Bit Stack

    jmp 0x500               ; 32-Bit C Çekirdeğine zıpla!

times 510 - ($-$$) db 0
dw 0xAA55
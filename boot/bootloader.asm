org 0x7c00
bits 16


start: jmp boot

boot:
    cli ; işlemlerin bölünmemesi için
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti

    ; disk okuma

    mov bx, 0x500
    mov ah, 0x02
    mov al, 2
    mov ch, 0
    mov cl, 2
    mov dh, 0
    int 0x13
    jc disk_error

    jmp 0x0000:0x0500


disk_error:
    cli
    hlt ; sistemi durdurur



; bootloader 512 olmak zorunda o yüzden geriye kalan bütün byteları 0 ile dolduruyoruz.

times 510 - ($-$$) db 0

dw 0xAA55 ; boot imzası
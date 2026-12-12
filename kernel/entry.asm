bits 32
section .text
global _start
extern main

_start:
    call dword main ; C'den geri dönüş bekliyor

.hang:
    hlt
    jmp .hang   ; main dönerse burada bekle emri
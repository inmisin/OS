global keyboard_handler
global load_idt

extern keyboard_inputs


keyboard_handler:
    pushad
    
    xor eax, eax
    in al, 0x60
    
    push eax
    call keyboard_inputs
    add esp, 4
    
    mov al, 0x20
    out 0x20, al
    
    popad
    iretd

; burada idt listesi işlemciye yükleniyor
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret
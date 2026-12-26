ENTRY(_start);
SECTIONS
{
    . = 0x500; 
    .text : { build/entry.o(.text) *(.text) *(.rodata*) }
    .data : { *(.data) }
    .bss  : { *(.bss) }

    end = .;
}
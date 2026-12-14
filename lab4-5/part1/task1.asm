default rel

section .data
input_byte  db 0b11110000

section .bss
output_byte resb 1

section .text
global main

main:
    mov al, [input_byte]
    xor edx, edx
    mov ecx, 8
.next_bit:
    shr al, 1
    rcl dl, 1
    loop .next_bit
    mov [output_byte], dl
    xor eax, eax
    ret

%ifidn __OUTPUT_FORMAT__, elf64
section .note.GNU-stack noalloc noexec nowrite progbits
%endif

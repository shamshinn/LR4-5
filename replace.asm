section .text
global replace_values

replace_values:
%ifidn __OUTPUT_FORMAT__, win64
    mov r10d, r8d
    mov r11d, r9d
    mov r8, rcx
    mov r9, rdx
%else
    mov r8, rdi
    mov r9, rsi
    mov r10d, edx
    mov r11d, ecx
%endif
    xor eax, eax
    test r9, r9
    jz .done
.next:
    cmp [r8], r10d
    jne .skip
    mov [r8], r11d
    inc rax
.skip:
    add r8, 4
    dec r9
    jnz .next
.done:
    ret

%ifidn __OUTPUT_FORMAT__, elf64
section .note.GNU-stack noalloc noexec nowrite progbits
%endif

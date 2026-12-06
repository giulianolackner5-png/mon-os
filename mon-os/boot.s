section .multiboot
align 4
    dd 0x1BADB002              ; Nombre magique Multiboot
    dd 0x00                    ; Flags
    dd -(0x1BADB002 + 0x00)    ; Checksum

section .text
global _start
extern kernel_main

_start:
    cli                        ; Désactive les interruptions
    mov esp, stack_top         ; Initialise la pile (stack)
    call kernel_main           ; Appelle le code C
    hlt                        ; Arrête le CPU si le C se termine

section .bss
align 16
stack_bottom:
    resb 16384                 ; 16 Ko pour la pile
stack_top:

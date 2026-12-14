BITS 32

; ===================================================
;	Multiboot2 Header
; ===================================================

header_start:
	dd 0xE85250D6                   ; magic
	dd 0                            ; architecture: i386
	dd header_end - header_start    ; header length
	dd -(0xE85250D6 + 0 + (header_end - header_start)) ; checksum

	align 8
	dw 0, 0                         ; end tag
	dd 8
header_end:

; ===================================================
;	Stack
; ===================================================

section .bss
align 16
stack_bottom: resb 16384
stack_top:

; ===================================================
;	Entry
; ===================================================

section .text
global _start
extern kernel_main
_start:
    mov esp, stack_top
    push ebx                        ; Multiboot2 info pointer
    push eax                        ; magic (0x36D76289)
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang

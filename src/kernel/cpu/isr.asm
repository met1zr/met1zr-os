BITS 32

section .text

extern isr_handler

; ------------------------------------------------------------
;  ISR stubs: isr0 ... isr255
; ------------------------------------------------------------
%assign i 0
%rep 256
global isr%[i]
isr%[i]:
%if !(i == 8 || (i >= 10 && i <= 14) || i == 17 || i == 21 || i == 29 || i == 30)
	push dword 0
%endif
	push dword i
	jmp  isr_common
%assign i i+1
%endrep

; ------------------------------------------------------------
;  Shared part
; ------------------------------------------------------------
isr_common:
	pusha
	cld

	push esp
	call isr_handler
	add  esp, 4

	popa
	add  esp, 8
	iret

; ------------------------------------------------------------
;  Table of stub addresses
; ------------------------------------------------------------
section .data

global isr_table
isr_table:
%assign i 0
%rep 256
	dd isr%[i]
%assign i i+1
%endrep

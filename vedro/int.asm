[BITS 32]


[GLOBAL int__lidt]
;; int__lidt(addr)
int__lidt:
	mov eax, dword [esp + 4]
	lidt [eax]
	ret

[EXTERN int__universal_handler]
[GLOBAL int__collect_context]
int__collect_context:
	push ds
	push es
	push fs
	push gs
	pusha

	; normalize environment
	cld
	mov eax, 8
	mov DS, eax
	mov ES, eax
	mov FS, eax
	mov GS, eax

	; save tip of stack (context address) to ebx, (un)align stack
	mov ebx, esp
	and esp, -16
	sub esp, 12

	; context parameter for the universal_handler (c function)
	push ebx
	; (stack is aligned to 16 now)
	call int__universal_handler

	;pop esp
	mov esp, ebx
	popa
	pop gs
	pop fs
	pop es
	pop ds
	
	; pop eax 		; interrupt vector
	; pop eax			; error code
	add esp, 8

	iret
	
	

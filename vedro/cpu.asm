[BITS 32]

[GLOBAL cpu_hlt]
cpu_hlt:
	hlt
	
[GLOBAL cpu_ouroboros]
cpu_ouroboros:
	jmp $

[GLOBAL cpu_cli]
cpu_cli:
	cli
	ret
	
[GLOBAL cpu_sti]
cpu_sti:
	sti
	ret
	

[GLOBAL cpu_in] 		; byte cpu_in(word port)
cpu_in:
	mov dx, word [esp + 4]
	in  al, dx
	ret

[GLOBAL cpu_out] 		; void cpu_out(word port, byte data)
cpu_out:
	mov dx, word [esp + 4]
	mov al, byte [esp + 8]
	out dx, al
	ret
	
[GLOBAL cpu_wait]
cpu_wait:
	mov ecx, 10000
.wait:
	out 0x80, al
	; push 67
	; pop eax
	loop .wait
	ret
	
[GLOBAL cpu_fun_int]
cpu_fun_int:
	int 0x67
	ret

[GLOBAL cpu_fun_registers]
cpu_fun_registers:
	mov eax, 0
	mov ebx, 1
	mov ecx, 2
	mov edx, 3
	
	; mov esp, 4
	mov ebp, 5
	mov esi, 6
	mov edi, 7
	ret
	
[GLOBAL cpu_fun_divide_by_zero]
cpu_fun_divide_by_zero:
	mov eax, 0
	div eax
	ret

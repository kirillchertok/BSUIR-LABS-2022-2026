[BITS 16]
ORG 0x7E00

start:
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or al, 1
    mov cr0, eax
    jmp CODE_SEG:protected_mode

[BITS 32]
protected_mode:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov edi, 0xB8000
    mov ecx, 80*25
    mov ax, 0x0720 
    rep stosw

    mov esi, start_message
    mov edi, 0xB8000
    call print_string

    call next_str
    
    mov esi, protected_message
    call print_string

    mov dword [task1_esp], task1_stack_end
    mov dword [task2_esp], task2_stack_end
    mov byte [task1_pos], 0
    mov byte [task2_pos], 0
    call run_tasks

    mov esi, real_mode_message
    mov edi, 0xB8C80
    mov ah, 0x07
    call print_string

    mov eax, cr0
    and eax, 0xFFFFFFFE
    mov cr0, eax
    jmp 0x0000:real_mode_return 

[BITS 16]
real_mode_return:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov sp, 0x7C00

    sti

    mov ah, 0x00
    mov al, 0x03 
    int 0x10

    mov si, real_mode_message
    call print_string_rm

    jmp $

print_string_rm:
    mov ah, 0x0E
    mov bx, 0x0007
.loop:
    lodsb
    test al, al
    jz .done
    int 0x10
    jmp .loop
.done:
    ret

[BITS 32]
print_string:
    pushad
.loop:
    lodsb
    test al, al    
    jz .done       
    mov [edi], al
    inc edi
    inc edi
    jmp .loop
.done:
    popad
    ret

next_str:
    push eax
    mov eax, edi      
    sub eax, 0xB8000    
    mov ebx, 160         
    xor edx, edx       
    div ebx           
    inc eax           
    mul ebx             
    add eax, 0xB8000     
    mov edi, eax         
    pop eax
    ret

run_tasks:
    pushad
    mov ecx, 18 

.task_loop:
    pushad

    mov esp, [task1_esp]
    call task1
    mov [task1_esp], esp

    mov esp, [task2_esp]
    call task2
    mov [task2_esp], esp

    call small_delay
    popad
    dec ecx
    jnz .task_loop
    popad

    ret

small_delay:
    mov ecx, 10000000
.delay_loop:
    loop .delay_loop
    ret

task1:
    mov esi, task1_msg
    movzx eax, byte [task1_pos]
    cmp eax, 18
    jae .done
    add esi, eax
    mov edi, 0xB8320 
    imul eax, 160
    add edi, eax
    lodsb
    mov [edi], al
    inc byte [task1_pos]
.done:
    ret

task2:
    mov esi, task2_msg
    movzx eax, byte [task2_pos]
    cmp eax, 18
    jae .done
    add esi, eax
    mov edi, 0xB8324
    imul eax, 160
    add edi, eax 
    lodsb
    mov [edi], al
    inc byte [task2_pos]
.done:
    ret

gdt_start:
    dq 0x0000000000000000
gdt_code:
    dw 0xFFFF            
    dw 0x0000           
    db 0x00             
    db 10011010b      
    db 11001111b      
    db 0x00     
gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1 
    dd gdt_start              

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start


start_message: db "Program started!", 0
protected_message: db "Protected Mode!", 0
real_mode_message: db "Real Mode!", 0

task1_msg: db "Hello from Task 1!", 0
task2_msg: db "Hello from Task 2!", 0

task1_esp: dd 0
task2_esp: dd 0

task1_pos: db 0
task2_pos: db 0

; Стеки для задач
section .bss
    resb 8192
task1_stack_end:
    resb 8192
task2_stack_end:
    resb 8192
task3_stack_end:
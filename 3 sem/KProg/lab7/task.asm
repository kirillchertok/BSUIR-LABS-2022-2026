.model small

.stack 100h

.data
    EPB dw 0
    cmd_off dw offset commLine
    cmd_seg dw ?
    fcb1 dd 0
    fcb2 dd 0
         dd 0
         dd 0
    asdqwe db "asdqwe $"
    commLine db 15," input.txt asd",0Dh,'$'
    msgCount db "Enter number of starts: $"
    newl db 10, 13, '$'
    numBuff db 6
            db 0
            db 6 dup(0)
    programName db 32 dup(0)
    count dw 0
    data_size=$-EPB
    
.code
start:

    mov ax, @data
    mov ds, ax
    mov cmd_seg,ax
    
    mov si, 82h 
    lea di, ds:programName
    
file_loop: 
    mov al, byte ptr es:[si] 
    cmp al, 0Dh 
    je endfilename 
    mov byte ptr ds:[di], al 
    inc si 
    inc di 
    jmp file_loop 
endfilename: 
    inc si  
    mov byte ptr ds:[di], 0 
    xor dx, dx 
    xor ax, ax 
    
    mov ah, 09h
    lea dx, msgCount
    int 21h
    
    mov ah, 0Ah
    lea dx, numBuff
    int 21h
    
    mov bh, 0
    lea si, numBuff[1]
    mov bl, byte ptr [si]
    inc si
    add si, bx
    mov byte ptr [si], '$'
    
    lea si, numBuff[2]
    call stoi
    mov count, ax
    
    mov ah, 4Ah
    mov bx, (code_size / 16 + 17) + (data_size / 16 + 17) + 1
    int 21h
    
    mov ah, 09h
    lea dx, newl
    int 21h
    
    mov cx, count
    
    mov ax,@data
    mov es,ax
    
main_loop:
    mov ah, 4Bh
    mov al, 00h
    mov dx, offset programName
    mov bx, offset EPB
    int 21h
    
    mov ah,06h
    mov dx,ax
    int 21h
    
    mov ah, 09h
    lea dx, newl
    int 21h
    
    loop main_loop
    
    mov ax, 4c00h
    int 21h
    
stoi proc
    mov ax, 0
stoi_loop:   
    cmp byte ptr [si], '$'
    je endc

    sub byte ptr [si], '0'
    add al, byte ptr [si]

    inc si

    cmp byte ptr [si], '$'
    je endc 
    
    mov dx, 10
    mul dx
    
    jmp stoi_loop
endc:
    ret
stoi endp
code_size=$-start
end start
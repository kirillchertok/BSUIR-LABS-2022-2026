.model tiny
.code
org 100h 

print_line macro out_str
    mov ah,9
    mov dx,offset out_str
    int 21h
endm 

println macro
    print_line new_line
endm 

get_line macro get_str
    mov ah,0Ah
    mov dx,offset get_str
    int 21h
endm


start:

    print_line string_message
    get_line buffer_main
    println
    
    print_line word1_message
    get_line buffer_word1
    println
    
    print_line word2_message
    get_line buffer_word2
    println 
    
    mov bh,[buffer_main+1]
    
    lea si,buffer_main
    add si,2

    
find_word:

    cmp bh,0
    je not_found       
    mov al,[si]
    mov ah,[buffer_word1+2]
    push ax
    mov al,[buffer_word1+1]
    mov ah,0
    mov dl,al
    mov dh,ah
    pop ax
    push dx
    lea di,buffer_word1
    add di,2
    push si
    cmp al,ah
    je try_find
    jne next_char
        
try_find:

    mov al,[di]
    mov ah,[si]
    cmp al,ah
    je next_iteration
    jne next_char
    
next_iteration:

    add di,1
    add si,1
    pop cx
    pop ax
    add ah,1
    push ax
    push cx
    cmp al,ah
    je win
    jne try_find    
        
next_char:
    
    pop si
    pop ax
    mov al,0
    mov ah,0  
    add si,1
    sub bh,1
    jmp find_word
        
not_found:
    
    print_line not_found_message
    ret

kostyl:
    
    inc di
    jmp find_index
   
win:
    
    pop si
    pop ax
    mov ax,0
    lea di,buffer_main
    add di,2
    mov bx,1
find_index:
    inc bx
    cmp di,si
    jne kostyl
    lea si,buffer_word2
    add si,2
    mov al,[buffer_word2+1]
insert_w2:
    mov ah,[si]
    mov buffer_main[bx],ah
    inc bx
    inc si
    dec al
    cmp al,0
    jne insert_w2
    lea si,buffer_word1
    add si,2
    mov al,[buffer_word1+1]
insert_w1:
    mov ah,[si]
    mov buffer_main[bx],ah
    inc bx
    inc si
    dec al
    cmp al,0
    jne insert_w1
    print_line buffer_main+2
    
    

test_1 db "qweqwe"    
new_line db 0Dh,0Ah,'$'
word1 db ""
word2 db ""
string_message db "Enter string : $"
word1_message db "Enter first word : $"
word2_message db "Enter second word : $"
not_found_message db "Not found",0Dh,0Ah,'$'
buffer_main 200 dup ('$')
buffer_word1 200 dup ('$')
buffer_word2 200 dup ('$')

end start



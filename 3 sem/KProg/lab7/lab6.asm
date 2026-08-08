.model small 
.stack 100h
.data 

    dsadadsd db "Kirill lox $"
    startMsg db "Programm start $" 

    endMsg db "Programm end $" 

    openFileError db "Openfile error! $" 

    nl db 10, 13, '$' 

    nl_file db "",0Dh,0Ah 

    output_file db "output.txt",0 

    buffer_size db 255 

    string_size dw 0 

    file_name db 32 dup(0) 

    chars db 32 dup(0) 

    file_id dw ?     

    buffer db 255 dup(0) 

    string db 128 dup(0) 

    flag dw 0 

    chars_size dw 0 

    string_buff dw 0 

    chars_buff dw 0 

    current_char_chars dw 0 

    current_char_string dw 0     

.code 

  

print_line macro out_str 

    push ax 

    push dx 

    mov ah,09h 

    mov dx,offset out_str 

    int 21h 

    pop ax 

    pop dx 

endm  

println macro 

    print_line new_line 

endm 

newl macro  

    lea dx, ds:nl 

    mov ah, 09h 

    int 21h 

endm  

start: 

    mov ax, @data 

    mov ds, ax 

    print_line startMsg 
        
    mov si, 82h 

    lea di, ds:file_name 

    file_loop: 

        mov al, byte ptr es:[si] 

        cmp al, ' ' 

        je endfilename 

        mov byte ptr ds:[di], al 

        inc si 

        inc di 

        jmp file_loop 

    endfilename: 

        inc si 

        inc di 

        mov byte ptr ds:[di], '$' 

        xor dx, dx 

        xor ax, ax  

    lea di,ds:chars 

    chars_loop: 

        mov al, byte ptr es:[si] 

        cmp al, 0Dh 

        je endchars 

        inc chars_size 

        mov byte ptr ds:[di], al 

        inc si 

        inc di 

        jmp chars_loop 

    endchars: 

        inc si 

        inc di 

        mov byte ptr ds:[di], '$' 

        xor dx, dx 

        xor ax, ax 

    xor cx,cx
   
    ;mov ah,09h
    ;mov dx,offset file_name
    ;int 21h 

    mov ah,3Dh 

    mov al,0 

    lea dx, ds:file_name 

    int 21h
   
    ;call kirillnelox

    mov ds:[file_id],ax 

    mov ah,3Fh 

    mov bx,ds:[file_id] 

    mov cx,255 

    lea dx,ds:buffer 

    int 21h
    
    ;call kirillnelox 

    mov bx,ax 

    mov ds:[buffer+bx],'$' 
    
    main: 

        lea si,ds:buffer 

        xor cx,cx 

        xor bx,bx 

        str_loop: 

            mov al,byte ptr ds:[si] 

            cmp al,0Dh 

            je check_str 

            call asdadsadadsa

            mov string[bx],al 

            inc string_size 

            inc bx 

            inc si 

            jmp str_loop 

        check_str: 

            mov string[bx],0Dh 

            inc string_size 

            inc bx 

            mov string[bx],0Ah 

            inc string_size 

             

            lea bx,string 

            mov ax,[bx] 

            mov string_buff,ax 

            lea bx,chars 

            mov ax,[bx] 

            mov chars_buff,ax 

            xor bx,bx 

            xor ax,ax 

            xor cx,cx 

            xor dx,dx 

            check_chars_loop: 

                mov ax,string_buff 

                mov bx,chars_buff 

                cmp al,bl 

                je match 

                jne not_match 

                match: 

                    inc flag 

                    lea bx,string 

                    mov ax,[bx] 

                    mov string_buff,ax 

                    mov current_char_string,0 

                    inc current_char_chars 

                    mov ax,current_char_chars 

                    mov bx,chars_size 

                    cmp ax,bx 

                    jge check_flag 

                    jl continue 

                                          

                    continue: 

                        lea bx,chars 

                        add bx,current_char_chars 

                        mov ax,[bx] 

                        mov chars_buff,ax 

                        xor ax,ax 

                        xor bx,bx 

                        jmp check_chars_loop 

                    check_flag: 

                        mov ax,chars_size 

                        mov bx,flag 

                        cmp ax,bx 

                        je tooutputfile 

                        jne fail_string 

                not_match: 

                    inc current_char_string 

                    mov ax,current_char_string 

                    mov bx,string_size 

                    dec bx 

                    dec bx 

                    cmp ax,bx 

                    jge fail_string 

                    jl next_string_char 

                    fail_string: 

                        mov string_size,0 

                        mov current_char_string,0 

                        mov current_char_chars,0 

                        mov string_buff,0 

                        mov chars_buff,0 

                        add si,2 

                        mov bx,0 

                        jmp str_loop 

                    next_string_char: 

                        lea bx,string 

                        add bx,current_char_string 

                        mov ax,[bx] 

                        mov string_buff,ax 

                        jmp check_chars_loop                             

        tooutputfile: 
                        
                        ;mov ah,09h
                        ;mov dx,offset dsadadsd
                        ;int 21h

            mov ah,3Dh 

            mov al,1 

            lea dx,ds:output_file 

            int 21h 

            mov ds:[file_id],ax 

            mov ah,42h 

            mov al,2 

            mov bx,ds:[file_id] 

            mov dx,0 

            mov cx,0 

            int 21h 

            mov ah,40h 

            mov bx,ds:[file_id] 

            mov cx,string_size 

            lea dx,string 

            int 21h 

            mov ah,3Eh 

            mov bx,ds:[file_id] 

            int 21h 

            mov string_size,0 

            mov flag,0 

            mov current_char_string,0 

            mov current_char_chars,0 

            mov string_buff,0 

            mov chars_buff,0 

            add si,2 

            mov bx,0 

            jmp str_loop

            asdadsadadsa:
                cmp al,0
                je end_main
                ret 
                ;kirillnelox:
                ;jc lox
                ;ret
                
                ;lox:
                ;mov bx,ax
                ;mov ah,09h
                ;mov dx,offset dsadadsd
                ;int 21h
                
                ;mov dx,0
                ;mov ah,06h
                ;mov dl,bl
                ;int 21h
                ;ret
    end_main: 

        print_line endMsg
        mov ax,4c00h
        int 21h
                

end start 
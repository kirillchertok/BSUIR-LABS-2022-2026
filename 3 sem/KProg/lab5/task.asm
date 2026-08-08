.model small
.stack 100h
.data
    MaxArrayLenght equ 30
    ArrayLenght db ?
    
    InputArrayLenMsg db 0Dh,"Array lenght : $"
    InputLowerBoundMsg db 0Dh,"Lower bound : $"
    InputHigherBoundMsg db 0Dh,"Higher bound : $"
    
    ErrorInputMsg db 0Dh,"Incorrect value!",0Ah,"$"
    ErrorHigherMsg db "Higher bound should be geater than lower bound!",0Dh,0Ah,"$"
    ErrorArrayLenMsg db "Array length should be geater than 0 and not grater than 30!",0Dh,0Ah,"$"
    
    InputMsgStr db 0Dh,"Input"
    CurrentEl db 2 dup(0)
    InputMsgStrEnding db " element (-127..127) : $"
    enterStr db  0Ah, 0Dh, '$'
    
    Num db 5 dup (0)
    ResultMsgStr db  0Dh, 'Result: $'
    
    Buffer db ?
    MaxNumLen db 5
    Len db ?
    buff db  5 dup(0) 
    minus db 0
    LowerBound db ?
    HigherBound db ?
    Array db MaxArrayLenght dup(0)
    SaveDxBlock dw 0015h
    SaveDxNum dw 0000h
    XCoordinate db 0
    YCoordinate db 0
    Line db "                                $"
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

get_line macro get_str
    mov ah,0Ah
    mov dx,offset get_str
    int 21h
endm
    
start:
    mov ax,@data
    mov ds,ax
    xor ax,ax
    call Input
    call Task
    jmp program_end

Task proc
    call ResetBuffer
    call ClrScreen
    ;mov dx,SaveDxNum
    ;call SetCursor
    xor ax,ax
    xor bx,bx
    xor di,di
    mov cl,ArrayLenght
    TaskLoop:
        push cx
        ;push dx
        call CheckMatch
        inc di
        ;pop dx
        pop cx
    loop TaskLoop
    ret
endp

ClrScreen proc
    mov ax,0600h
	mov bh,07h
	mov cx,0000
	mov dx,184fh
	int 10h
	ret    
endp    

SetCursor proc
    mov ah,15
    int 10h
    mov	ah,02
	int	10h
	ret
endp

CheckMatch proc
    call ResetBuffer
    
    mov ah, LowerBound
    cmp Array[di],ah
    jl notMatch
    
    mov ah, HigherBound
    cmp Array[di],ah
    jg notMatch
    
    call Kostyl
    
    notMatch:
        ret           
               
endp               

Kostyl proc
    xor si,si
    xor ax,ax
    
    mov al,Array[di]
    or al,al
    js Negative
    jns Positive
    Positive:
        mov Num[si],'+'
        inc si
        xor ax,ax
        jmp Translate
    Negative:
        mov Num[si],'-'
        inc si
        neg Array[di]
        xor ax,ax
        jmp Translate
    Translate:    
    mov al,Array[di]
    mov bl,100
    div bl
    mov Num[si],al
    mov al,0
    push ax
    xor ax,ax
    mov bl,10
    pop ax
    mov al,ah
    mov ah,0 
    div bl
    inc si
    mov Num[si],al
    inc si
    mov Num[si],ah
    inc si
    mov Num[si],'$'
    xor si,si
    call PrintGist
    ret     
endp    

PrintGist proc
    xor si,si
    inc si
    add Num[si],'0'
    inc si
    add Num[si],'0'
    inc si
    add Num[si],'0'
    
    mov dl,XCoordinate
    mov dh,YCoordinate
    call SetCursor
    
    lea dx,Num
    mov ah,09h
    int 21h
    
    ;print_line Line
    call Kostyl_Block
    
    inc YCoordinate
    
    ret
endp

Kostyl_Block proc
    xor cx,cx
    mov al,0
    cmp al,Array[di]
    je endKostyl
    KostylLoop:
        inc cx
        inc al
        cmp al,Array[di]
        je endKostyl
        jne KostylLoop
    endKostyl:
        ;mov dx,SaveDxBlock
        ;call SetCursor
        ;mov dx,0005h
        call PrintBlock
        ret    
endp

PrintBlock proc
    ;mov dl,0
    ;mov dh,50
    ;call SetCursor
    xor dx,dx
    xor si,si
    cmp Num[si],'-'
    je Negative_Num_Block
    jne Positive_Num_Block
    Negative_Num_Block:
        neg Array[di]
        jmp Positive_Num_Block
    Positive_Num_Block:
        mov al,Array[di]
        or al,al
        js Negative_Block
        jns Positive_Block
        Negative_Block:
            mov dl,XCoordinate
            add dl,20
            sub dl,cl
            mov dh,YCoordinate
            call SetCursor
            jmp Print_Block
        Positive_Block:
            mov dl,XCoordinate
            add dl,20
            mov dh,YCoordinate
            call SetCursor
            jmp Print_Block
        Print_Block:
            mov	ah,09h
	        mov	al,13h
	        mov	bh,00h
	        mov	bl,50h
	        int	10h
	        ret
endp

Input proc
    
    call InputLowerBound
    call InputHigherBound
    call InputArrayLen
    call InputArray
    
    ret
endp

InputLowerBound proc
    mov cx,1
    inputLowerLoop:
        print_line InputLowerBoundMsg
        call CheckInput
        
        test ah,ah
        jnz inputLowerLoop
        
        mov bl,Buffer
        cmp bl,10
        jg UpperThanTen
        jnge Ok
        UpperThanTen:
            print_line ErrorInputMsg
            jmp inputLowerLoop
        Ok:
        mov LowerBound,bl
    loop inputLowerLoop
    ret
endp

InputHigherBound proc
    mov cx,1
    inputHigherLoop:
        print_line InputHigherBoundMsg
        call CheckInput
                                   
        test ah,ah
        jnz inputHigherLoop
        
        mov ah,LowerBound
        cmp Buffer,ah
        jnl Final_Check
        jl Error_Higher
        
        Final_Check:
            mov bl,Buffer
            cmp bl,20
            jnge InputHigher_OK
            jg Error_UpperThan
        
        Error_Higher:
            print_line ErrorHigherMsg
            jmp inputHigherLoop
        Error_UpperThan:
            print_line ErrorInputMsg
            jmp inputHigherLoop
        InputHigher_OK:
            mov bl,Buffer
            mov HigherBound,bl
    loop inputLowerLoop
    ret
endp

InputArrayLen proc
    mov cx,1
    inputArrayLenLoop:
        print_line InputArrayLenMsg
        call CheckInput
        
        test ah,ah
        jnz inputArrayLenLoop
        
        cmp Buffer,MaxArrayLenght
        jg  inputArrayLenLoop_fail
        
        cmp Buffer,0
        jg  inputArrayLenLoop_ok
        
        inputArrayLenLoop_fail:
            print_line ErrorArrayLenMsg
            jmp inputArrayLenLoop
            
        inputArrayLenLoop_ok:
            mov bl,Buffer
            mov ArrayLenght,bl
    loop inputArrayLenLoop
    ret 
endp

InputArray proc
    xor di,di
    mov cl,ArrayLenght
    inputArrayLoop:
        call PrintArrayEl
        call CheckInput
        
        test ah,ah
        jnz inputArrayLoop
        
        mov bl,Buffer
        mov Array[di],bl
        inc di
    loop inputArrayLoop
    ret
endp

PrintArrayEl proc
    mov ax,di
    mov ax,di
    mov bl,10
    div bl
    
    push di 
    
    xor di,di
    inc di
    mov CurrentEl[di],ah
    add CurrentEl[di],'0'
    
    test al,al
    jz lessThanTen
    
    dec di
    mov CurrentEl[di],al
    add CurrentEl[di],'0'
    
    lessThanTen:
        print_line InputMsgStr
        pop di 
        ret 
endp

ResetBuffer proc
    mov Buffer,0
    ret
endp

CheckInput proc
    push cx
    inputElMain:
        call ResetBuffer
        
        get_line MaxNumLen
        mov dl,10                 
        mov ah,2                  
        int 21h 
        
        cmp Len,0
        je ErrInput
        
        mov minus,0
        xor bx,bx
        mov bl,Len
        lea si,Len
        add si,bx
        mov bl,1
        xor cx,cx
        mov cl,Len
        inputElLoop:
            std
            lodsb
            
            call CheckIn
            
            cmp ah,1
            je ErrInput
            
            cmp ah,2
            je NextEl
            
            sub al,'0'
            mul bl
            
            test ah,ah
            jnz ErrInput
            
            add Buffer,al
            jo ErrInput
            js ErrInput
            
            mov al,bl
            mov bl,10
            mul bl
            
            test ah,ah
            jz ElNextCheck
        
            cmp ah,3
            jne ErrInput
            
            ElNextCheck:
                mov bl,al
                jmp NextEl
                
            ErrInput:
                print_line ErrorInputMsg
                jmp exitCheckInput
                
            NextEl:
                xor ah,ah
            loop inputElLoop
            
    cmp minus,0
    je exitCheckInput
    neg Buffer
        
    exitCheckInput:
        pop cx
        ret
endp



CheckIn proc
    cmp al,'-'
    je minusIn
    
    cmp al,'9'
    ja errCheckIn 
    
    cmp al,'0'
    jb errCheckIn 
    
    jmp exit_OK
    
    errCheckIn:
        mov ah,1
        jmp exitCheckIn
    minusIn:
        cmp si,offset Len
        je exit_minus
            
    exit_minus:
        mov ah,2
        mov minus,1
        cmp Len,1
        je errCheckIn
        jmp exitCheckIn
        
    exit_OK:
        xor ah,ah
        
    exitCheckIn:
        ret
    
endp


program_end:

end start 

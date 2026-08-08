model .tiny
.data
    MaxArrayLenght equ 30
    ArrayLenght db ?
    LowerBound db ?
    HigherBound db ?
    Array db MaxArrayLenght dup(0)
    Buffer db ?
    InputArrayLenMsg db 0Dh,'Array lenght : $'
    InputLowerBoundMsg db 0Dh,'Lower bound : $'
    InputHigherBoundMsg db 0Dh,'Higher bound : $'
    ErrorInputMsg db 0Dh,'Incorrect value!',0Ah,'$'
    InputMsgStr db 0Dh,'Input '
    InputMsgStrEnd db 0Dh,' element (-127..127) : $'
    CurrentEl db 2 dup(0)
    EnterStr db 0Dh,0Ah,'$'
    MaxNumLen db 5
.code
start:

    call Input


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
        print_line InputHigherBoundMsg
        call CheckInput
endp

InputHigherBound proc
    
endp

InputArrayLen proc
    
endp

InputArray proc
    
endp

end start

ResetBuffer proc
    mov Bufffer,0
    ret
endp

CheckInput proc
    push cx
    inputElMain:
        call ResetBuffer
        get_line MaxNumLen
endp

print_line macro out_str
    push ax
    push dx
    
    mov ah,9
    mov dx,offset out_str
    int 21h
    
    pop ax
    pop dx
endm 

println macro
    print_line new_line
endm 

get_line macro get_str
    push ax
    push dx
    
    mov ah,0Ah
    mov dx,offset get_str
    int 21h
    
    pop ax
    pop dx
endm






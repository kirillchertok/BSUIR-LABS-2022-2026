[BITS 16]
[ORG 0x7C00]

start:
    ; Инициализация сегментных регистров
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; Сохранение номера загрузочного диска
    mov [boot_drive], dl

    ; Загрузка основной программы
    mov ah, 0x02
    mov al, 40  ; Количество секторов для чтения
    mov ch, 0   ; Цилиндр
    mov cl, 2   ; Сектор (начиная со второго)
    mov dh, 0   ; Головка
    mov dl, [boot_drive]  ; Загрузочный диск
    mov bx, 0x7E00  ; Адрес для загрузки

    int 0x13
    jc disk_error

    ; Переход к основной программе
    jmp 0x7E00

disk_error:
    mov si, disk_error_msg
    call print_string
    jmp $

print_string:
    mov ah, 0x0E
.loop:
    lodsb
    test al, al
    jz .done
    int 0x10
    jmp .loop
.done:
    ret

disk_error_msg: db "Disk read error!", 0
boot_drive: db 0

times 510 - ($ - $$) db 0
dw 0xAA55
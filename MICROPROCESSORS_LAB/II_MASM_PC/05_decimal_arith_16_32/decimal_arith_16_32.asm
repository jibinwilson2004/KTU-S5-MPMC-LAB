        .model tiny
        .code
        org 100h

start:
        mov ax, 0099h
        add ax, 0001h
        
        call print_hex16
        mov dx, nl
        mov ah, 9
        int 21h

        mov dx, 1234h
        mov ax, 5678h
        mov bx, 0001h
        mov cx, 0002h
        add ax, cx
        adc dx, bx
        
        mov ax, dx
        call print_hex16
        mov dl, ':'
        mov ah, 2
        int 21h
        mov ax, ax             
        call print_hex16
        mov dx, nl
        mov ah, 9
        int 21h

        mov ax, 4C00h
        int 21h

print_hex16 proc near
        push ax
        push dx
        mov dx, ax
        mov al, dh
        call print_hex8
        mov al, dl
        call print_hex8
        pop dx
        pop ax
        ret
print_hex16 endp

print_hex8 proc near
        push ax
        push bx
        push cx
        push dx
        mov bl, al
        mov cl, 4
        mov al, bl
        shr al, cl
        call print_hex_digit
        mov al, bl
        and al, 0Fh
        call print_hex_digit
        pop dx
        pop cx
        pop bx
        pop ax
        ret
print_hex8 endp

print_hex_digit proc near
        cmp al, 10
        jb  ph_dec
        add al, 'A' - 10
        jmp short ph_out
ph_dec: add al, '0'
ph_out: mov dl, al
        mov ah, 2
        int 21h
        ret
print_hex_digit endp

nl db 0Dh,0Ah,'$'

        end start



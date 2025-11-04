        .model tiny
        .code
        org 100h

start:
        mov si, offset s1
        call strlen
        mov al, bl             ; length in BL
        call print_hex8
        mov dx, nl
        mov ah, 9
        int 21h

        mov si, offset s1
        call strrev
        mov dx, offset s1
        mov ah, 9
        int 21h
        mov dx, nl
        mov ah, 9
        int 21h

        mov si, offset s2
        mov di, offset s3
        call strcmp            
        call print_hex8
        mov dx, nl
        mov ah, 9
        int 21h

        mov ax, 4C00h
        int 21h

strlen proc near
        push ax
        push si
        xor bx, bx
sl_loop:
        lodsb
        cmp al, '$'
        je  sl_done
        inc bl
        jmp short sl_loop
sl_done:
        pop si
        pop ax
        ret
strlen endp

strrev proc near
        push ax
        push bx
        push cx
        push si
        push di
        mov di, si
sr_find:
        mov al, [di]
        cmp al, '$'
        je  sr_have_end
        inc di
        jmp short sr_find
sr_have_end:
        dec di                 
        mov bx, si             
sr_swap:
        cmp bx, di
        jae sr_done
        mov al, [bx]
        xchg al, [di]
        mov [bx], al
        inc bx
        dec di
        jmp short sr_swap
sr_done:
        pop di
        pop si
        pop cx
        pop bx
        pop ax
        ret
strrev endp

strcmp proc near
        push bx
sc_loop:
        mov al, [si]
        mov bl, [di]
        cmp al, '$'
        je  sc_end
        cmp bl, '$'
        je  sc_end
        cmp al, bl
        jne sc_end
        inc si
        inc di
        jmp short sc_loop
sc_end:
        sub al, bl
        pop bx
        ret
strcmp endp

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
s1 db 'HELLO$',0
s2 db 'ABC$',0
s3 db 'ABD$',0

        end start



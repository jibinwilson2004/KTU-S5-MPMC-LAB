        .model tiny
        .code
        org 100h

DACPORT equ 080h

start:
        mov cx, 256
        mov dx, DACPORT
        mov al, 0
out_loop:
        out dx, al
        call delay
        inc al
        loop out_loop

        mov ax, 4C00h
        int 21h

delay proc near
        push cx
        mov cx, 5000
dl1:    loop dl1
        pop cx
        ret
delay endp

        end start



        .model tiny
        .code
        org 100h

BASE    equ 060h         
PORTA   equ BASE+0       
PORTB   equ BASE+1
PORTC   equ BASE+2
CTRL    equ BASE+3

start:
        mov dx, CTRL
        mov al, 10000000b      
        out dx, al

        mov si, offset seq
        mov cx, 8
next_step:
        lodsb
        mov dx, PORTA
        out dx, al
        call delay
        loop next_step

        mov ax, 4C00h
        int 21h

delay proc near
        push cx
        mov cx, 0FFFFh
d1:     loop d1
        pop cx
        ret
delay endp

seq db 0001b, 0011b, 0010b, 0110b, 0100b, 1100b, 1000b, 1001b

        end start



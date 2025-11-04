        .model tiny
        .code
        org 100h

BASE    equ 060h
PA      equ BASE+0
PB      equ BASE+1
PC      equ BASE+2
CTRL    equ BASE+3

start:
        mov dx, CTRL
        mov al, 10000000b          
        out dx, al
        mov dx, PA
        mov al, 055h
        out dx, al
        mov dx, PB
        mov al, 0AAh
        out dx, al

        mov dx, CTRL
        mov al, 10010010b          
        out dx, al
        mov dx, PA
        in  al, dx
        mov dx, PB
        out dx, al

        mov ax, 4C00h
        int 21h

        end start



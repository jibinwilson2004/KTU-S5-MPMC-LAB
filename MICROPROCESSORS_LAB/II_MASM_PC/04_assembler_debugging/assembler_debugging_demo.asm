        .model tiny
        .code
        org 100h

start:
        mov ax, 1234h
        mov bx, 0ABCDh
        int 3
        xchg ax, bx
        nop
        mov ax, 4C00h
        int 21h

        end start



; Imported program: 16BitMul.asm
; Source: https://github.com/MBadriNarayanan/MASM.git

        .model tiny
        .code
        org 100h

start:
        mov ax, 4C00h
        int 21h

        end start



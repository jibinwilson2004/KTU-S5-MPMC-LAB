        .model tiny
        .code
        org 100h

BASE    equ 070h
DATA    equ BASE+0
CMD     equ BASE+1

start:
        mov dx, CMD
        mov al, 00011000b      
        out dx, al
        mov al, 00001011b      
        out dx, al

        mov dx, CMD
        mov al, 00000000b      
        out dx, al
        mov dx, DATA
        mov si, offset msg
        mov cx, msg_len
wr_loop:
        lodsb
        out dx, al
        loop wr_loop

        mov ax, 4C00h
        int 21h

msg db 'HELLO 8279',0
msg_len equ ($-msg)

        end start



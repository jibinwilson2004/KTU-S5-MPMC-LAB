        .model  small
        .stack  100h
        .data
off_newline db 0Dh,0Ah,'$'

        .code
start:  mov     ax, @data
        mov     ds, ax

        mov     al, 25          ; 25
        mov     bl, 17          ; 17

        mov     ah, 0
        mov     ah, al
        add     ah, bl          ; AH = 25 + 17 = 42

        mov     cl, al
        sub     cl, bl          ; CL = 8

        mov     dl, 10101010b
        not     dl              ; invert bits
        mov     dh, dl
        and     dh, 0F0h        ; mask high nibble
        or      dl,  0Fh        ; set low nibble
        xor     bl, bl          ; clear BL

        push    ax
        mov     al, ah          ; sum
        call    print_hex8
        lea     dx, off_newline
        mov     ah, 9
        int     21h

        mov     al, cl          ; difference
        call    print_hex8
        lea     dx, off_newline
        mov     ah, 9
        int     21h

        mov     al, dh          ; masked
        call    print_hex8
        lea     dx, off_newline
        mov     ah, 9
        int     21h

        mov     al, dl          ; or'ed low nibble
        call    print_hex8
        lea     dx, off_newline
        mov     ah, 9
        int     21h
        pop     ax

        mov     ax, 4C00h
        int     21h

print_hex8 proc near
        push    ax
        push    bx
        push    cx
        push    dx
        mov     bl, al
        mov     cl, 4
        mov     al, bl
        shr     al, cl
        call    print_hex_digit
        mov     al, bl
        and     al, 0Fh
        call    print_hex_digit
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret
print_hex8 endp

print_hex_digit proc near
        cmp     al, 10
        jb      ph_dec
        add     al, 'A' - 10
        jmp     short ph_out
ph_dec: add     al, '0'
ph_out: mov     dl, al
        mov     ah, 2
        int     21h
        ret
print_hex_digit endp

        end     start



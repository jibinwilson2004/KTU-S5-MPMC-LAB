        .model  small
        .stack  100h
        .data
nl db 0Dh,0Ah,'$'

        .code
start:
        mov     ax, @data
        mov     ds, ax
        mov     al, 042h        ; packed BCD
        call    bcd_packed_to_bin  ; AL=42
        call    print_dec8
        lea     dx, nl
        mov     ah, 9
        int     21h

        mov     al, 59          ; 59 -> 0x59
        call    bin_to_bcd_packed
        call    print_hex8
        lea     dx, nl
        mov     ah, 9
        int     21h

        mov     al, 0ACh
        call    print_hex8
        lea     dx, nl
        mov     ah, 9
        int     21h

        mov     ax, 4C00h
        int     21h

bcd_packed_to_bin proc near
        push    bx
        push    dx
        mov     bl, al          ; save packed
        mov     al, bl
        and     al, 0F0h
        mov     cl, 4
        shr     al, cl          ; AL = tens
        xor     ah, ah
        mov     dl, 10
        mul     dl              ; AX = tens * 10
        mov     dl, bl
        and     dl, 0Fh         ; DL = ones
        add     al, dl          ; AL = tens*10 + ones
        pop     dx
        pop     bx
        ret
bcd_packed_to_bin endp

bin_to_bcd_packed proc near
        aam                     ; AH=tens, AL=ones
        xchg    ah, al
        shl     al, 4
        or      al, ah
        ret
bin_to_bcd_packed endp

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

print_dec8 proc near
        push    ax
        push    bx
        push    cx
        push    dx
        xor     cx, cx          ; count
        mov     bx, 10
pd_loop:
        xor     ah, ah
        div     bl              ; AL/10 -> AL quotient, AH remainder
        push    ax              ; save quotient+remainder
        inc     cx
        cmp     al, 0
        jne     pd_loop
pd_out:
        pop     ax
        mov     al, ah
        add     al, '0'
        mov     dl, al
        mov     ah, 2
        int     21h
        loop    pd_out
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret
print_dec8 endp

        end     start



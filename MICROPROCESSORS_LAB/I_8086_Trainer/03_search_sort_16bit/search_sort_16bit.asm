        .model  small
        .stack  100h
        .data
nl db 0Dh,0Ah,'$'
arr dw 1234h, 0010h, 0ABCDh, 0F00Dh, 0001h
arr_count equ ($ - arr)/2
key dw 0F00Dh

        .code
start:
        mov     ax, @data
        mov     ds, ax
        mov     si, offset arr
        mov     cx, arr_count
        call    bubble_sort_words

        mov     si, offset arr
        mov     cx, arr_count
        mov     dx, key
        call    linear_search_word

        mov     al, 0FFh
        jnz     not_found
        mov     al, dl
not_found:
        call    print_hex8
        lea     dx, nl
        mov     ah, 9
        int     21h

        mov     ax, 4C00h
        int     21h

bubble_sort_words proc near
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        dec     cx
        jz      bs_done
bs_outer:
        mov     di, si
        mov     bx, cx
bs_inner:
        mov     ax, [di]
        cmp     ax, [di+2]
        jbe     bs_skip
        xchg    ax, [di+2]
        mov     [di], ax
bs_skip:
        add     di, 2
        dec     bx
        jnz     bs_inner
        dec     cx
        jnz     bs_outer
bs_done:
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret
bubble_sort_words endp

linear_search_word proc near
        push    ax
        push    bx
        push    cx
        push    si
        xor     bx, bx      ; index
ls_loop:
        cmp     cx, 0
        je      ls_nf
        mov     ax, [si]
        cmp     ax, dx
        je      ls_found
        add     si, 2
        inc     bx
        dec     cx
        jmp     short ls_loop
ls_found:
        mov     dl, bl
        pop     si
        pop     cx
        pop     bx
        pop     ax
        ret
ls_nf:
        or      al, 1       ; ensure ZF=0 (not found)
        pop     si
        pop     cx
        pop     bx
        pop     ax
        ret
linear_search_word endp

; Print AL as two hex digits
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

        end start



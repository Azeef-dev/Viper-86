; ---------- AL ka glyph (8 bytes) ROM font se glyph buffer mein copy ----------
get_glyph proc
    push ax
    push bx
    push cx
    push si
    push di
    push ds
    push es
    xor ah, ah
    mov cl, 3
    shl ax, cl
    add ax, fontoff
    mov si, ax
    mov bx, fontseg
    push ds
    pop es                  ; ES = data segment (destination)
    lea di, glyph
    mov ds, bx              ; DS = font segment (source)
    mov cx, 8
    rep movsb
    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    ret
get_glyph endp

; ---------- AL = character, txtx/txty/txtcol/txtscale use hote hain ----------
draw_char proc
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es

    call get_glyph
    mov ax, 0A000h
    mov es, ax
    mov ax, txty
    mov bx, 320
    mul bx
    add ax, txtx
    mov di, ax
    lea si, glyph
    mov ax, 8               ; 8 rows
dc_row:
    push ax
    mov bh, [si]            ; is row ke bits
    inc si
    mov bl, txtscale        ; row kitni baar repeat ho
dc_rep:
    push di
    mov dl, 80h
    mov dh, 8
dc_bit:
    xor cx, cx
    mov cl, txtscale
    test bh, dl
    jz dc_off
    mov al, txtcol
    rep stosb
    jmp dc_next
dc_off:
    add di, cx
dc_next:
    shr dl, 1
    dec dh
    jnz dc_bit
    pop di
    add di, 320
    dec bl
    jnz dc_rep
    pop ax
    dec ax
    jnz dc_row

    mov al, txtscale        ; cursor aage barhao
    xor ah, ah
    mov cl, 3
    shl ax, cl
    add txtx, ax

    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
draw_char endp

; ---------- SI = string ('$' pe khatam) ----------
print_str proc
    push ax
    push si
ps_loop:
    lodsb
    cmp al, '$'
    je ps_done
    call draw_char
    jmp ps_loop
ps_done:
    pop si
    pop ax
    ret
print_str endp

; ---------- AX = number, CL = kitne digits ----------
print_num proc
    push ax
    push bx
    push cx
    push dx
    mov numdig, cl
    xor ch, ch
    mov bx, 10
pn_div:
    xor dx, dx
    div bx
    push dx
    loop pn_div
    mov cl, numdig
    xor ch, ch
pn_out:
    pop ax
    add al, '0'
    call draw_char
    loop pn_out
    pop dx
    pop cx
    pop bx
    pop ax
    ret
print_num endp
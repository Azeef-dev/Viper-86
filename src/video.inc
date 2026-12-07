; ---------- palette set karo ----------
set_palette proc
    lea si, paltab
    mov cx, PALCOUNT
sp_loop:
    mov dx, 3C8h
    lodsb
    out dx, al
    inc dx
    lodsb
    out dx, al
    lodsb
    out dx, al
    lodsb
    out dx, al
    loop sp_loop
    ret
set_palette endp

; ---------- rectangle: BX=x DX=y CX=width SI=height AL=color ----------
fill_rect proc
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es
    push ax
    mov ax, 0A000h
    mov es, ax
    mov ax, dx
    mov di, 320
    mul di
    add ax, bx
    mov di, ax
    pop ax
fr_row:
    push cx
    push di
    rep stosb
    pop di
    pop cx
    add di, 320
    dec si
    jnz fr_row
    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
fill_rect endp

; ---------- 8x8 cell: AL=x(0-39) AH=y(0-24) DL=color DH=0 full / 1 inset ----------
draw_cell proc
    push ax
    push bx
    push cx
    push di
    push es
    mov bx, 0A000h
    mov es, bx
    mov bl, al
    xor bh, bh
    mov cl, 3
    shl bx, cl              ; x*8
    mov al, ah
    xor ah, ah
    mov di, ax
    mov cl, 11
    shl di, cl              ; y*2048
    mov cl, 9
    shl ax, cl              ; y*512
    add di, ax
    add di, bx              ; di = y*2560 + x*8
    mov al, dl
    cmp dh, 0
    je dcl_full
    add di, 321             ; 1 pixel andar
    mov bx, 6
    jmp dcl_go
dcl_full:
    mov bx, 8
dcl_go:
    mov cx, bx
dcl_row:
    push cx
    mov cx, bx
    rep stosb
    pop cx
    add di, 320
    sub di, bx
    loop dcl_row
    pop es
    pop di
    pop cx
    pop bx
    pop ax
    ret
draw_cell endp

; ---------- cell ko tile color se bhar do: AL=x AH=y ----------
erase_cell proc
    push bx
    push dx
    mov bl, al
    add bl, ah
    and bl, 1
    mov dl, C_TILE1
    jz ec_go
    mov dl, C_TILE2
ec_go:
    mov dh, 0
    call draw_cell
    pop dx
    pop bx
    ret
erase_cell endp

; ---------- poora board (walls + tiles) ----------
draw_field proc
    mov ah, 3
df_row:
    mov al, 0
df_col:
    push ax
    cmp ah, 3
    je df_wall
    cmp ah, 24
    je df_wall
    cmp al, 0
    je df_wall
    cmp al, 39
    je df_wall
    call erase_cell
    jmp df_next
df_wall:
    mov dl, C_WALLD
    mov dh, 0
    call draw_cell
    mov dl, C_WALL
    mov dh, 1
    call draw_cell
df_next:
    pop ax
    inc al
    cmp al, 40
    jb df_col
    inc ah
    cmp ah, 25
    jb df_row
    ret
draw_field endp
; ---------- random number (0-4095) ----------
rand proc
    push bx
    push cx
    push dx
    mov ax, seed
    mov bx, 25173
    mul bx
    add ax, 13849
    mov seed, ax
    mov cl, 4
    shr ax, cl
    pop dx
    pop cx
    pop bx
    ret
rand endp

; ---------- food ki nayi jagah chuno (snake par nahi) ----------
pick_food proc
pf_try:
    call rand
    xor dx, dx
    mov cx, 38
    div cx
    inc dl
    mov foodx, dl           ; x = 1..38
    call rand
    xor dx, dx
    mov cx, 20
    div cx
    add dl, 4
    mov foody, dl           ; y = 4..23
    mov cx, slen
    xor bx, bx
pf_chk:
    mov al, snx[bx]
    cmp al, foodx
    jne pf_nx
    mov al, sny[bx]
    cmp al, foody
    je pf_try
pf_nx:
    inc bx
    loop pf_chk
    ret
pick_food endp

draw_food proc
    push ax
    push dx
    mov al, foodx
    mov ah, foody
    mov dl, C_FOOD
    mov dh, 1
    call draw_cell
    pop dx
    pop ax
    ret
draw_food endp

; ---------- body ke segments (1..end), DL = color ----------
draw_body proc
    push ax
    push bx
    push cx
    push dx
    mov dh, 1
    mov cx, slen
    dec cx
    jcxz dbd_done
    mov bx, 1
dbd_l:
    mov al, snx[bx]
    mov ah, sny[bx]
    call draw_cell
    inc bx
    loop dbd_l
dbd_done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
draw_body endp

; ---------- head, DL = color ----------
draw_head proc
    push ax
    push dx
    mov al, snx[0]
    mov ah, sny[0]
    mov dh, 0
    call draw_cell
    pop dx
    pop ax
    ret
draw_head endp

; ---------- naya game shuru ----------
init_game proc
    mov score, 0
    mov lvl, 1
    mov tolevel, 5
    mov ax, basespeed
    mov speed, ax
    mov slen, 3
    mov snx[0], 20
    mov sny[0], 14
    mov snx[1], 19
    mov sny[1], 14
    mov snx[2], 18
    mov sny[2], 14
    mov curdir, 1
    mov movedir, 1
    mov isalive, 1
    mov exitflag, 0
    call pick_food
    call redraw_game
    ret
init_game endp

; ---------- food khane ke baad ----------
on_eat proc
    add score, 10
    mov ax, score
    cmp ax, best
    jbe oe_1
    mov best, ax
oe_1:
    dec tolevel
    jnz oe_2
    mov tolevel, 5
    inc lvl
    cmp speed, 40
    jbe oe_2
    sub speed, 8
oe_2:
    call draw_stats
    call pick_food
    call draw_food
    ret
on_eat endp

; ---------- snake ek step aage ----------
move_snake proc
    mov al, curdir
    mov movedir, al
    xor ah, ah
    mov si, ax

    mov bx, slen            ; tail yaad rakho
    dec bx
    mov al, snx[bx]
    mov tailx, al
    mov al, sny[bx]
    mov taily, al

    mov al, snx[0]          ; purana head ab body ban jaye
    mov ah, sny[0]
    mov dl, C_BODY
    mov dh, 1
    call draw_cell

    mov cx, bx              ; body ko shift karo
    jcxz ms_nosh
ms_sh:
    mov al, snx[bx-1]
    mov snx[bx], al
    mov al, sny[bx-1]
    mov sny[bx], al
    dec bx
    loop ms_sh
ms_nosh:
    mov al, snx[0]          ; naya head
    add al, dxt[si]
    mov snx[0], al
    mov al, sny[0]
    add al, dyt[si]
    mov sny[0], al

    mov al, snx[0]          ; deewar se takrao?
    mov ah, sny[0]
    cmp al, 0
    je ms_dead
    cmp al, 39
    je ms_dead
    cmp ah, 3
    je ms_dead
    cmp ah, 24
    je ms_dead

    mov cx, slen            ; apne aap se takrao?
    dec cx
    jcxz ms_food
    mov bx, 1
ms_self:
    cmp al, snx[bx]
    jne ms_sn
    cmp ah, sny[bx]
    je ms_dead
ms_sn:
    inc bx
    loop ms_self

ms_food:
    cmp al, foodx
    jne ms_move
    cmp ah, foody
    jne ms_move

    mov bx, slen            ; food khaya: snake barhao
    cmp bx, MAXLEN
    jae ms_full
    mov dl, tailx
    mov snx[bx], dl
    mov dl, taily
    mov sny[bx], dl
    inc slen
    jmp ms_ate
ms_full:
    mov al, tailx
    mov ah, taily
    call erase_cell
ms_ate:
    call on_eat
    jmp ms_head

ms_move:
    mov al, tailx           ; normal move: tail mitao
    mov ah, taily
    call erase_cell
ms_head:
    mov al, snx[0]
    mov ah, sny[0]
    mov dl, C_HEAD
    mov dh, 0
    call draw_cell
    ret

ms_dead:
    mov isalive, 0
    ret
move_snake endp

; ---------- keyboard ----------
read_keys proc
rk_next:
    mov ah, 1
    int 16h
    jnz rk_got
    ret
rk_got:
    mov ah, 0
    int 16h
    cmp al, 27
    je rk_esc
    or al, 20h              ; chhota letter banao
    cmp al, 'p'
    je rk_pause
    cmp al, 'w'
    je rk_up
    cmp al, 'd'
    je rk_right
    cmp al, 's'
    je rk_down
    cmp al, 'a'
    je rk_left
    cmp ah, 48h
    je rk_up
    cmp ah, 4Dh
    je rk_right
    cmp ah, 50h
    je rk_down
    cmp ah, 4Bh
    je rk_left
    jmp rk_next
rk_up:
    mov bl, 0
    jmp rk_set
rk_right:
    mov bl, 1
    jmp rk_set
rk_down:
    mov bl, 2
    jmp rk_set
rk_left:
    mov bl, 3
rk_set:
    mov al, movedir         ; ulta direction allowed nahi
    add al, 2
    and al, 3
    cmp al, bl
    je rk_next
    mov curdir, bl
    jmp rk_next
rk_pause:
    call draw_pause
rk_pw:
    mov ah, 0
    int 16h
    cmp al, 27
    je rk_esc
    or al, 20h
    cmp al, 'p'
    jne rk_pw
    call redraw_game
    jmp rk_next
rk_esc:
    mov exitflag, 1
    ret
read_keys endp

; ---------- AX = milliseconds ----------
delay_ms proc
    push ax
    push bx
    push cx
    push dx
    mov bx, 1000
    mul bx
    mov cx, dx
    mov dx, ax
    mov ah, 86h
    int 15h
    pop dx
    pop cx
    pop bx
    pop ax
    ret
delay_ms endp

flush_keys proc
    push ax
fk_l:
    mov ah, 1
    int 16h
    jz fk_done
    mov ah, 0
    int 16h
    jmp fk_l
fk_done:
    pop ax
    ret
flush_keys endp

; ---------- game loop: AL=1 mar gaya, AL=0 ESC ----------
play proc
    call init_game
pl_loop:
    mov ax, speed
    call delay_ms
    call read_keys
    cmp exitflag, 1
    je pl_quit
    call move_snake
    cmp isalive, 0
    jne pl_loop

    mov dl, C_DEAD          ; maut: snake laal
    call draw_body
    call draw_head
    mov ax, 800
    call delay_ms
    call flush_keys
    mov al, 1
    ret
pl_quit:
    mov al, 0
    ret
play endp
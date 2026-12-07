MAXLEN   equ 250

; palette indexes (custom colors)
C_BG     equ 32
C_TILE1  equ 33
C_TILE2  equ 34
C_WALLD  equ 35
C_WALL   equ 36
C_HEADER equ 37
C_ACCENT equ 38
C_BODY   equ 39
C_HEAD   equ 40
C_FOOD   equ 41
C_DEAD   equ 42
C_TITLE  equ 43
C_LABEL  equ 44
C_VALUE  equ 45
PALCOUNT equ 14

; text position aur style set karo (pixel x, y, color, scale)
SETPOS macro vx, vy, vc, vs
    mov txtx, vx
    mov txty, vy
    mov txtcol, vc
    mov txtscale, vs
endm

; rectangle fill karo (x, y, width, height, color)
FILL macro fx, fy, fw, fh, fc
    mov bx, fx
    mov dx, fy
    mov cx, fw
    mov si, fh
    mov al, fc
    call fill_rect
endm
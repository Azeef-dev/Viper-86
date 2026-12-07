draw_header proc
    FILL   0,0,320,24,C_HEADER
    FILL   0,22,320,2,C_ACCENT
    SETPOS 8,4,C_TITLE,2
    lea    si, sTitle
    call   print_str
    SETPOS 100,8,C_LABEL,1
    lea    si, sScore
    call   print_str
    SETPOS 188,8,C_LABEL,1
    lea    si, sBest
    call   print_str
    SETPOS 268,8,C_LABEL,1
    lea    si, sLv
    call   print_str
    ret    
draw_header endp

;  score, best, level ke numbers 
draw_stats proc
    push   ax
    push   bx
    push   cx
    push   dx
    push   si
    FILL   144,8,32,8,C_HEADER
    SETPOS 144,8,C_VALUE,1
    mov    ax, score
    mov    cl, 4
    call   print_num
    FILL   224,8,32,8,C_HEADER
    SETPOS 224,8,C_VALUE,1
    mov    ax, best
    mov    cl, 4
    call   print_num
    FILL   288,8,16,8,C_HEADER
    SETPOS 288,8,C_VALUE,1
    mov    ax, lvl
    mov    cl, 2
    call   print_num
    pop    si
    pop    dx
    pop    cx
    pop    bx
    pop    ax
    ret    
draw_stats endp

redraw_game proc
    call draw_field
    call draw_header
    call draw_stats
    mov  dl, C_BODY
    call draw_body
    mov  dl, C_HEAD
    call draw_head
    call draw_food
    ret  
redraw_game endp

;  start menu 
draw_menu proc
    FILL   0,0,320,200,C_BG
    FILL   0,0,320,4,C_ACCENT
    FILL   0,196,320,4,C_ACCENT

    SETPOS 63,25,C_WALLD,5          ; title shadow
    lea    si, sTitle
    call   print_str
    SETPOS 60,22,C_TITLE,5          ; title
    lea    si, sTitle
    call   print_str

    SETPOS 76,70,C_LABEL,1
    lea    si, sSub
    call   print_str

    mov    ah, 11                      ; chhoti si decoration snake
    mov    al, 15
    mov    dl, C_BODY
    mov    dh, 1
dm_deco:
    call   draw_cell
    inc    al
    cmp    al, 21
    jb     dm_deco
    mov    dl, C_HEAD
    mov    dh, 0
    call   draw_cell
    mov    al, 23
    mov    dl, C_FOOD
    mov    dh, 1
    call   draw_cell

    SETPOS 92,112,C_VALUE,1
    lea    si, sSel
    call   print_str
    SETPOS 120,128,C_LABEL,1
    lea    si, sEasy
    call   print_str
    SETPOS 120,140,C_LABEL,1
    lea    si, sNorm
    call   print_str
    SETPOS 120,152,C_LABEL,1
    lea    si, sHard
    call   print_str

    SETPOS 80,172,C_TITLE,1
    lea    si, sCtl1
    call   print_str
    SETPOS 72,184,C_TITLE,1
    lea    si, sCtl2
    call   print_str
    ret    
draw_menu endp

;  menu: AL=1 start, AL=0 exit 
show_menu proc
    call draw_menu
    call flush_keys
sm_wait:
    mov  ah, 0
    int  16h
    cmp  al, 27
    je   sm_exit
    cmp  al, '1'
    je   sm_easy
    cmp  al, '2'
    je   sm_norm
    cmp  al, '3'
    je   sm_hard
    jmp  sm_wait
sm_easy:
    mov  basespeed, 152
    jmp  sm_go
sm_norm:
    mov  basespeed, 104
    jmp  sm_go
sm_hard:
    mov  basespeed, 64
sm_go:
    mov  al, 1
    ret  
sm_exit:
    mov  al, 0
    ret  
show_menu endp

;  pause box 
draw_pause proc
    FILL   96,80,128,44,C_ACCENT
    FILL   98,82,124,40,C_HEADER
    SETPOS 112,86,C_VALUE,2
    lea    si, sPaused
    call   print_str
    SETPOS 116,108,C_LABEL,1
    lea    si, sResume
    call   print_str
    ret    
draw_pause endp

;  game over box 
draw_gameover proc
    FILL   70,56,180,88,C_ACCENT
    FILL   73,59,174,82,C_HEADER
    SETPOS 88,68,C_FOOD,2
    lea    si, sOver
    call   print_str
    SETPOS 104,92,C_LABEL,1
    lea    si, sScore
    call   print_str
    SETPOS 152,92,C_VALUE,1
    mov    ax, score
    mov    cl, 4
    call   print_num
    SETPOS 104,104,C_LABEL,1
    lea    si, sBest
    call   print_str
    SETPOS 152,104,C_VALUE,1
    mov    ax, best
    mov    cl, 4
    call   print_num
    SETPOS 112,118,C_TITLE,1
    lea    si, sEnter
    call   print_str
    SETPOS 120,128,C_TITLE,1
    lea    si, sEsc
    call   print_str
    ret    
draw_gameover endp

;  AL=1 menu, AL=0 exit 
game_over proc
    call draw_gameover
go_wait:
    mov  ah, 0
    int  16h
    cmp  al, 13
    je   go_menu
    cmp  al, 27
    je   go_exit
    jmp  go_wait
go_menu:
    mov  al, 1
    ret  
go_exit:
    mov  al, 0
    ret  
game_over endp
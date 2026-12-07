        snx      db MAXLEN dup(0)
        sny      db MAXLEN dup(0)
        slen     dw 3
        curdir   db 1               ; 0=up 1=right 2=down 3=left
        movedir  db 1
        isalive  db 1
        exitflag db 0
        foodx    db 0
        foody    db 0
        tailx    db 0
        taily    db 0
        score    dw 0
        best     dw 0
        lvl      dw 1
        tolevel  db 5
        speed    dw 104
        basespeed dw 104
        seed     dw 1234h

        dxt      db 0, 1, 0, -1
        dyt      db -1, 0, 1, 0

        ;  text engine 
        txtx     dw 0
        txty     dw 0
        txtcol   db 15
        txtscale db 1
        numdig   db 4
        fontseg  dw 0
        fontoff  dw 0
        glyph    db 8 dup(0)

        ;  palette: index, R, G, B (0-63) 
        paltab  db 32,  4,  5, 12      ; BG
        db 33,  7, 10, 20      ; TILE1
        db 34,  9, 13, 25      ; TILE2
        db 35, 14, 16, 34      ; WALL dark
        db 36, 26, 30, 56      ; WALL light
        db 37,  8, 10, 24      ; HEADER
        db 38, 63, 40, 10      ; ACCENT (orange)
        db 39,  8, 48, 22      ; BODY
        db 40, 30, 63, 38      ; HEAD
        db 41, 63, 16, 24      ; FOOD
        db 42, 48,  8,  8      ; DEAD
        db 43, 25, 63, 35      ; TITLE
        db 44, 36, 42, 58      ; LABEL
        db 45, 63, 56, 16      ; VALUE

        ;  strings 
        sTitle   db 'SNAKE$'
        sScore   db 'SCORE$'
        sBest    db 'BEST$'
        sLv      db 'LV$'
        sSub     db 'ASSEMBLY 8086 EDITION$'
        sSel     db 'SELECT DIFFICULTY$'
        sEasy    db '1 - EASY$'
        sNorm    db '2 - NORMAL$'
        sHard    db '3 - HARD$'
        sCtl1    db 'ARROWS / WASD = MOVE$'
        sCtl2    db 'P = PAUSE   ESC = EXIT$'
        sPaused  db 'PAUSED$'
        sResume  db 'P TO RESUME$'
        sOver    db 'GAME OVER$'
        sEnter   db 'ENTER = MENU$'
        sEsc     db 'ESC = EXIT$'
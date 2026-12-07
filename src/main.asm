.model small
.stack 200h

include consts.inc

.data
    include data.inc

.code
    main proc
        mov  ax, @data
        mov  ds, ax
        cld  

        mov  ah, 0               
        int  1Ah
        mov  seed, dx

        mov  ax, 1130h           
        mov  bh, 3
        int  10h
        mov  fontseg, es
        mov  fontoff, bp

        mov  ax, 13h             
        int  10h
        call set_palette

main_menu:
        call show_menu          
        cmp  al, 0
        je   quit_prog
        call play               
        cmp  al, 0
        je   main_menu
        call game_over          
        cmp  al, 0
        je   quit_prog
        jmp  main_menu

quit_prog:
        mov  ax, 3               
        int  10h
        mov  ax, 4C00h
        int  21h
    main endp

    include video.inc
    include text.inc
    include snake.inc
    include screens.inc

    end main
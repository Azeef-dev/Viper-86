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

        mov  ah, 0               ; timer se random seed
        int  1Ah
        mov  seed, dx

        mov  ax, 1130h           ; BIOS 8x8 font ka address lo
        mov  bh, 3
        int  10h
        mov  fontseg, es
        mov  fontoff, bp

        mov  ax, 13h             ; VGA 320x200, 256 colors
        int  10h
        call set_palette

main_menu:
        call show_menu          ; AL=1 start, AL=0 exit
        cmp  al, 0
        je   quit_prog
        call play               ; AL=1 mar gaya, AL=0 ESC dabaya
        cmp  al, 0
        je   main_menu
        call game_over          ; AL=1 menu, AL=0 exit
        cmp  al, 0
        je   quit_prog
        jmp  main_menu

quit_prog:
        mov  ax, 3               ; wapas text mode
        int  10h
        mov  ax, 4C00h
        int  21h
    main endp

    include video.inc
    include text.inc
    include snake.inc
    include screens.inc

    end main
section .text
    global distance_asm     ; Used to be able to call this function from C code

; void distance_asm(int n, float* X1, float* X2, float* Y1, float* Y2, float* Z)
distance_asm:
    ; Get the parameters from the function call
    mov r10, [rsp + 40]     ; Y2 pointer
    mov r11, [rsp + 48]     ; Z pointer

    ; Check if n <= 0, if yes, return immediately
    cmp ecx, 0
    jle done

calc_loop:
    ; Calculates (X2 - X1)^2
    movss xmm0, [r8]
    subss xmm0, [rdx]
    mulss xmm0, xmm0

    ; Calculates (Y2 - Y1)^2
    movss xmm1, [r10]
    subss xmm1, [r9]
    mulss xmm1, xmm1

    ; Calculates sqrt(dx^2 + dy^2) into Z
    addss xmm0, xmm1
    sqrtss xmm0, xmm0
    movss [r11], xmm0

    ; Advance pointers by 4 bytes
    add rdx, 4
    add r8,  4
    add r9,  4
    add r10, 4
    add r11, 4

    ; Loops until all points are processed
    dec ecx
    jnz calc_loop

done:
    ret     ; Return
option casemap:none
.radix 10t

EXTERN ExitProcess:PROC
EXTERN GetStdHandle:PROC
EXTERN WriteFile:PROC

.code
PUBLIC start

start PROC
    ; 8 to align the stack to 16 bytes (also handy for the OVERLAPPED argument of WriteFile).
    ; 20h to reserve the x64 ABI shadow space, needed to call OS functions.
    sub rsp, 28h

    lea rdi, [roygbvr]
    xor r13, r13        ; Total distance
    xor ebx, ebx        ; Color index,
    mov bl, 6           ; starting at 6 and ending at 1
    xor ecx, ecx        ; Program color
    xor eax, eax        ; Current color
    xor r8, r8          ; Distance to subtract from the first hit (because we add 6 to all hits!)
    ; Just count the instances of each color in the palette, backwards, adjusting for the transition between the colors.
outerLoop:
    xor edx, edx        ; Distance for the current color (6 * count of current color)
    mov al, [rdi+rbx]
    lea rsi, [program]
innerLoop:
    mov cl, [rsi]
    jecxz innerDone
    inc rsi
    cmp cl, al
    jne innerLoop
    add rdx, 6
    jmp innerLoop
innerDone:
    ; This is the tricky part.
    ; Add 1 to the "distance to subtract from the first hit", in case the color wasn't present,
    ; then we'll search for the next color which will be at a shorter distance from the last.
    inc r8
    test rdx, rdx
    jz @f
     ; Undo the increment and subtract.
     dec r8
     sub rdx, r8
     ; The next color we'll search will always be 5 away, so we'll want to subtract 1.
     mov r8, 1
@@:
    add r13, rdx
    dec bl
    jnz outerLoop

    mov ecx, -11
    call GetStdHandle
    mov r12, rax ; r12 = stdout

    lea rdi, [numberEnd]
    mov rax, r13
    mov rbx, 10
numberLoop:
    xor edx, edx
    div rbx
    add dl, '0'
    mov [rdi], dl
    dec rdi
    test eax, eax
    jnz numberLoop

    mov rcx, r12
    lea rdx, [message]
    mov r8d, messageEnd - message
    xor r9d, r9d
    mov [rsp+20h], r9
    call WriteFile

    xor ecx, ecx
    call ExitProcess
start ENDP

.data

program:
;            db "yb"
;            db "rybryb"
;            db "groovyyoyo"
;            db "roygbvroygbvroygbv"
include input.asm
programEnd  db 0

roygbvr     db "roygbvr"

message     db "The answer is: "
number      db "        "
numberEnd   db " ", 13, 10
messageEnd  db 0

END
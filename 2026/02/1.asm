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

    lea rdi, [roygbv]
    lea rsi, [program]
    xor edx, edx
    xor ebx, ebx
    xor ecx, ecx
    xor eax, eax
outerLoop:
    mov cl, [rsi]
    jecxz done
innerLoop:
    inc rbx
    inc edx
    cmp dl, 6
    jne @f
     xor edx,edx
@@:
    cmp cl, [rdi+rdx]
    jne innerLoop
    inc rsi
    jmp outerLoop
done:

    mov ecx, -11
    call GetStdHandle
    mov r12, rax ; r12 = stdout

    lea rdi, [numberEnd]
    mov rax, rbx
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
include input.asm
programEnd  db 0

roygbv      db "roygbv"

message     db "The answer is: "
number      db "        "
numberEnd   db " ", 13, 10
messageEnd  db 0

END
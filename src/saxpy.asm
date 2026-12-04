.code
PUBLIC saxpy_asm

; Windows x64: ECX = n, XMM1 = A, R8 = X, R9 = Y
; The fifth argument (Z) is on the stack.
saxpy_asm PROC
    mov r10, [rsp + 40]
    mov rax, 0

L1:
    cmp eax, ecx
    jge L2

    movss xmm0, DWORD PTR [r8 + rax*4]
    mulss xmm0, xmm1
    addss xmm0, DWORD PTR [r9 + rax*4]
    movss DWORD PTR [r10 + rax*4], xmm0

    inc rax
    jmp L1

L2:
    ret
saxpy_asm ENDP
END

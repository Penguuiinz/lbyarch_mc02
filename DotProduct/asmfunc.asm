; void asmdot(long long n, double* A, double* B, double* sdot)
; RCX = n
; RDX = A
; R8  = B
; R9  = sdot

bits 64
default rel

section .text
global asmdot

asmdot:
    xor      rax, rax               ; i = 0
    cvtsi2sd xmm0, rax              ; sum = 0.0

    test     rcx, rcx               ; check if n <= 0
    jle      done

L1:
    movsd    xmm1, [rdx + rax*8]    ; xmm1 = A[i]
    mulsd    xmm1, [r8 + rax*8]     ; xmm1 = A[i] * B[i]
    addsd    xmm0, xmm1             ; sum += A[i] * B[i]

    inc      rax                    ; i++
    cmp      rax, rcx               ; compare i with n
    jl       L1

done:
    movsd    [r9], xmm0             ; store sum to sdot
    ret

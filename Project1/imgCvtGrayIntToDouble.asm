section .data
    var1 dq 255.0

section .text
bits 64
default rel

global imgCvtGrayIntToDouble

imgCvtGrayIntToDouble:
    ; RCX = input 
    ; RDX = output 
    ; R8 = count
    movsd xmm1, [var1]          
    xor   rax, rax              ; counter

.loop:
    cmp   rax, r8
    jae   .done                 
    movzx r9d, byte [rcx + rax] 
    cvtsi2sd xmm0, r9d          ; convert int to double
    divsd xmm0, xmm1            ; divide it by 255
    movsd [rdx + rax*8], xmm0   ; initialize to output, it is 8 bytes because it is double
    inc   rax
    jmp   .loop

.done:
    ret
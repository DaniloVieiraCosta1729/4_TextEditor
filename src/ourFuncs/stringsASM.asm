default rel
section .note.GNU-stack noalloc nowrite noexec

section .text
    global strLen
    global strCmp

; --------- strLen ---------
; pointer to the string in rdi
; returns the length of the string in rax (int64_t strLen(char * string);)
strLen:
    mov rax, -1
    mov r9, -1
    .count:
    inc r9
    inc rax
    cmp byte [rdi + r9], 0
    jne .count
    ret

; --------- strCmp ---------
; pointer to wild string in rdi
; pointer to the domestic string in rsi
; rdx has the length of the domestic sequence of bytes (pls, don't use a length bigger than the domestic string length, i'll not check this)
; rax = 1 means they are equal
; int strCmp(char * req, char * pattern, int length)
strCmp:
    mov r9, -1
    .compare:
    inc r9
    cmp rdx, 0
    je .sameString
    dec rdx
    mov r8b, byte [rdi + r9]
    cmp r8b, byte [rsi + r9]
    je .compare
    .notTheSameString:
    mov eax, 0
    ret

    .sameString:
    mov eax, 1
    ret


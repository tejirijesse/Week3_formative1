; nasm macho64 on mac (run under Rosetta as x86_64)
default rel
global _main
extern _printf
extern _scanf

section .data align=8
    menu_fmt      db 10, 'ATM',10,'1) Deposit',10,'2) Withdraw',10,'3) Check Balance',10,'4) Exit',10,'Choice: ',0
    prompt_amt    db 'Amount: ',0
    bal_fmt       db 'Balance: %ld',10,0
    inval_fmt     db 'Invalid',10,0
    dep_ok        db 'Deposited %ld',10,0
    wdraw_ok      db 'Withdrew %ld',10,0
    wdraw_fail    db 'Insufficient',10,0
    scan_i64      db '%ld',0

section .bss align=8
    choice    resq 1
    amount    resq 1
    balance   resq 1

section .text align=16

%macro PRINTL 1
    lea rdi, [rel %1]
    xor eax, eax
    call _printf
%endmacro

%macro SCAN_I64 1
    lea rdi, [rel scan_i64]
    mov rsi, %1
    xor eax, eax
    call _scanf
%endmacro

deposit:
    push rbp
    mov rbp, rsp
    PRINTL prompt_amt
    lea rsi, [rel amount]
    SCAN_I64 rsi
    mov rax, [amount]
    add [balance], rax
    mov rsi, [amount]
    lea rdi, [rel dep_ok]
    xor eax, eax
    call _printf
    pop rbp
    ret

withdraw:
    push rbp
    mov rbp, rsp
    PRINTL prompt_amt
    lea rsi, [rel amount]
    SCAN_I64 rsi
    mov rax, [amount]
    mov rdx, [balance]
    cmp rdx, rax
    jl .no
    sub rdx, rax
    mov [balance], rdx
    mov rsi, [amount]
    lea rdi, [rel wdraw_ok]
    xor eax, eax
    call _printf
    jmp .done
.no:
    PRINTL wdraw_fail
.done:
    pop rbp
    ret

check_balance:
    push rbp
    mov rbp, rsp
    mov rsi, [balance]
    lea rdi, [rel bal_fmt]
    xor eax, eax
    call _printf
    pop rbp
    ret

exit_program:
    mov eax, 0
    ret

_main:
    mov qword [balance], 1000
.loop:
    PRINTL menu_fmt
    lea rsi, [rel choice]
    SCAN_I64 rsi

    mov rax, [choice]
    cmp rax, 1
    je .d
    cmp rax, 2
    je .w
    cmp rax, 3
    je .c
    cmp rax, 4
    je .e

    PRINTL inval_fmt
    jmp .loop
.d: call deposit
    jmp .loop
.w: call withdraw
    jmp .loop
.c: call check_balance
    jmp .loop
.e: call exit_program
    ret

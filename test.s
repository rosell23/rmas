SECTION .text
GLOBAL _start

_start:
        movl $60, %rax
        movl $0, %rbx
        syscall


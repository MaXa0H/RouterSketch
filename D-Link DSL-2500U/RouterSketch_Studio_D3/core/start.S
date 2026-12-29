    .set noreorder
    .section .text.start,"ax",@progbits
    .globl _start
_start:
    lw      $a0, 0($sp)
    addiu   $a1, $sp, 4
    addiu   $sp, $sp, -16
    jal     main
    nop
    move    $a0, $v0
    li      $v0, 4001
    syscall
1:  b       1b
    nop

    .text
    .macro linux_call name, number
    .section .text.\name,"ax",@progbits
    .globl \name
\name:
    li      $v0, \number
    syscall
    beqz    $a3, 1f
    nop
    subu    $v0, $zero, $v0
1:  jr      $ra
    nop
    .endm
    linux_call os_read,       4003
    linux_call os_write,      4004
    linux_call os_open,       4005
    linux_call os_close,      4006
    linux_call os_ioctl,      4054
    linux_call os_timeofday,  4078
    linux_call os_sleep,      4166
    linux_call os_accept,     4168
    linux_call os_bind,       4169
    linux_call os_listen,     4174
    linux_call os_send,       4178
    linux_call os_setsockopt, 4181
    linux_call os_socket,     4183
    linux_call os_poll,       4188
    linux_call os_select,     4142
    linux_call os_clock,      4263
    linux_call os_exit,       4001
    linux_call os_fork,       4002
    linux_call os_execve,     4011
    linux_call os_chdir,      4012
    linux_call os_chmod,      4015
    linux_call os_setuid,     4023
    linux_call os_kill,       4037
    linux_call os_mkdir,      4039
    linux_call os_setgid,     4046
    linux_call os_fcntl,      4055
    linux_call os_chroot,     4061
    linux_call os_dup2,       4063
    linux_call os_setrlimit,  4075
    linux_call os_setgroups,  4081
    linux_call os_wait4,      4114
    linux_call os_sigmask,    4195
    linux_call os_getpid,     4020
    linux_call os_getppid,    4064
    linux_call os_rename,     4038
    linux_call os_prctl,      4192
    linux_call os_connect,    4170

    # Linux MIPS o32 pipe returns the descriptors in v0 and v1.
    .section .text.os_pipe,"ax",@progbits
    .globl os_pipe
os_pipe:
    li      $v0, 4042
    syscall
    bnez    $a3, 1f
    nop
    sw      $v0, 0($a0)
    sw      $v1, 4($a0)
    jr      $ra
    move    $v0, $zero
1:  jr      $ra
    subu    $v0, $zero, $v0

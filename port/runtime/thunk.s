# Entry from native code into the ARM interpreter.
#
# A function the interpreter runs has `call _interp_thunk` written at its DS
# address. On entry here: [esp] = DS address + 5, [esp+4] = the native
# caller's return address, [esp+8...] = the caller's (cdecl) arguments.
        .text
        .globl  _interp_thunk
_interp_thunk:
        pushl   %ebp
        movl    %esp, %ebp
        leal    12(%ebp), %eax          # first argument
        pushl   %eax
        pushl   4(%ebp)                 # DS address + 5
        call    _interp_entry           # u64 interp_entry(u32, const u32 *)
        addl    $8, %esp
        popl    %ebp
        addl    $4, %esp                # drop the trampoline's return address
        ret


# Asynchronous interrupt entry. The preemption thread (main.c) points a
# suspended game thread here after pushing its interrupted EIP. Everything
# the interrupted code could be using is saved around the dispatch.
        .globl  _irq_inject_entry
_irq_inject_entry:
        pushfl
        pushal
        movl    %esp, %ebp
        subl    $528, %esp
        andl    $-16, %esp
        fxsave  (%esp)
        call    _os_async_irq
        fxrstor (%esp)
        movl    %ebp, %esp
        popal
        popfl
        ret

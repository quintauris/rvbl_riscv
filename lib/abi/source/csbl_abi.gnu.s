.global csbl_thread_pointer_register_write
.global csbl_thread_pointer_register_read
.global csbl_stack_pointer_register_write
.global csbl_stack_pointer_register_read
.global csbl_global_pointer_register_read
.global csbl_global_pointer_register_write
.global csbl_system_call_0
.global csbl_system_call_1
.global csbl_system_call_2
.global csbl_system_call_3

.section .text

csbl_thread_pointer_register_read:
    mv a0, tp
    ret

csbl_thread_pointer_register_write:
    mv tp, a0
    ret

csbl_stack_pointer_register_read:
    mv a0, sp
    ret

csbl_stack_pointer_register_write:
    mv sp, a0
    ret

csbl_global_pointer_register_read:
    mv a0, gp
    ret

csbl_global_pointer_register_write:
    mv gp, a0
    ret

csbl_system_call_3:
csbl_system_call_2:
csbl_system_call_1:
csbl_system_call_0:
    ecall
    ret

.end

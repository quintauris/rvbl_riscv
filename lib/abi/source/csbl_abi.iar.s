    public csbl_thread_pointer_register_write
    public csbl_thread_pointer_register_read
    public csbl_stack_pointer_register_write
    public csbl_stack_pointer_register_read
    public csbl_global_pointer_register_read
    public csbl_global_pointer_register_write
    public csbl_system_call_0
    public csbl_system_call_1
    public csbl_system_call_2
    public csbl_system_call_3
    section `.text`:CODE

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

    end

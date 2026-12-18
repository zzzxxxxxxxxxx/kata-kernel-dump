
// WARNING: Control flow encountered bad instruction data

void fcn.ffffffffc020f006(int64_t arg1)
{
    (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x28))();
    (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x38))(arg1);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}


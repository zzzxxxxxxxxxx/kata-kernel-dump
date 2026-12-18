### pgmap_array_delete @ 0xffff87ff81360930

// WARNING: Control flow encountered bad instruction data

void pgmap_array_delete(void *range)
{
    int64_t iVar1;
    char cVar2;
    undefined2 extraout_DX;
    int64_t var_7f1a8ac8h;
    int64_t var_5c4eec83h;
    int64_t var_5c28014bh;
    int64_t var_144afafbh;
    int64_t var_88h;
    int64_t var_80h;
    int64_t var_78h;
    int64_t var_40h;
    int64_t var_28h;
    int64_t var_20h;
    
    cVar2 = '\0';
    iVar1 = sym.xa_store_range(0xffff87ff83605ca0, *(uint64_t *)range >> 0xc, *(uint64_t *)((int64_t)range + 8) >> 0xc, 
                               0, 0xcc0);
    *(char *)(iVar1 + -0x7d) = *(char *)(iVar1 + -0x7d) + cVar2;
    in(extraout_DX);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

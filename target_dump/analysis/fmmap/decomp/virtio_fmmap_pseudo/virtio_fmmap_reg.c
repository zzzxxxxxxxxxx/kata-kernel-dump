
undefined8 fcn.ffffffffc020f546(int64_t arg1)
{
    undefined *puVar1;
    undefined8 extraout_RDX;
    
    func_0xffffffff81d12960(0xffffffffc0211608);
    puVar1 = *(undefined **)0xffffffffc0211600;
    *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 0x11) = 0;
    puVar1[0x19] = 0;
    *(undefined8 *)(puVar1 + 1) = 0;
    *(undefined8 *)(puVar1 + 9) = 0;
    *puVar1 = 1;
    *(undefined8 *)(puVar1 + 0x12) = *(undefined8 *)(arg1 + 0x70);
    sym.fmmap_vq_send_action(puVar1, arg1 + 0x88);
    func_0xffffffff81d12a00(0xffffffffc0211608);
    return extraout_RDX;
}


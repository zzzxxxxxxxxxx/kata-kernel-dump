// ===== virtio_fmmap_unreg (0xffffffffc020f5b0) body=0xffffffffc020f5b6 =====
// source: virtio_fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

uint64_t fcn.ffffffffc020f5b6(int64_t arg1, int64_t arg_8h)
{
    undefined *puVar1;
    uint64_t extraout_RDX;
    
    func_0xffffffff81d12960(0xffffffffc0211608);
    puVar1 = *(undefined **)0xffffffffc0211600;
    *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 1) = 0;
    *(undefined8 *)(puVar1 + 9) = 0;
    *(undefined8 *)(puVar1 + 0x11) = 0;
    puVar1[0x19] = 0;
    *puVar1 = 2;
    *(undefined8 *)(puVar1 + 2) = *(undefined8 *)(arg1 + 8);
    sym.fmmap_vq_send_action(puVar1, 0);
    func_0xffffffff81d12a00(0xffffffffc0211608);
    return extraout_RDX & 0xffffffff;
}


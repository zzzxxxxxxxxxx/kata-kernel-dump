
undefined8 fcn.ffffffffc0219156(void)
{
    undefined8 *puVar1;
    undefined8 *puVar2;
    char cVar3;
    int32_t iVar4;
    undefined8 uVar5;
    
    cVar3 = func_0xffffffff81184180(obj.__this_module);
    if (cVar3 == '\0') {
        func_0xffffffff811545a0(0xffffffffc022cb10);
        return 0xfffffff0;
    }
    func_0xffffffff81d0ec10(0xffffffffc0226ab0);
    LOCK();
    *(int32_t *)0xffffffffc0226ad0 = *(int32_t *)0xffffffffc0226ad0 + 1;
    UNLOCK();
    LOCK();
    UNLOCK();
    if (*(int32_t *)0xffffffffc0226ad4 < 1) {
        if (*(undefined8 **)0xffffffffc0226aa0 == (undefined8 *)0x0) {
            cVar3 = '\0';
        } else {
            (**(code **)((*(undefined8 **)0xffffffffc0226aa0)[3] + 0x28))();
        }
        iVar4 = func_0xffffffff81183140(obj.__this_module);
        puVar2 = *(undefined8 **)0xffffffffc0226aa8;
        puVar1 = *(undefined8 **)0xffffffffc0226aa0;
        if (iVar4 != -1) {
            iVar4 = iVar4 + -2 + (uint32_t)(*(undefined8 **)0xffffffffc0226aa0 == (undefined8 *)0x0);
            if (*(undefined8 **)0xffffffffc0226aa8 == (undefined8 *)0x0) {
                if (iVar4 != 0) goto code_r0xffffffffc021929c;
                *(undefined8 **)0xffffffffc0226aa0 = (undefined8 *)0x0;
                func_0xffffffff81d0db90(0xffffffffc0226ab0);
            } else {
                if (iVar4 != 1) {
code_r0xffffffffc021929c:
                    func_0xffffffff811545a0(0xffffffffc022cbb8);
                    if (cVar3 != '\0') {
                        (**(code **)((*(undefined8 **)0xffffffffc0226aa0)[3] + 0x30))();
                    }
                    func_0xffffffff81d0db90(0xffffffffc0226ab0);
                    goto code_r0xffffffffc0219275;
                }
                *(undefined8 **)0xffffffffc0226aa0 = (undefined8 *)0x0;
                *(undefined8 **)0xffffffffc0226aa8 = (undefined8 *)0x0;
                func_0xffffffff81d0db90(0xffffffffc0226ab0);
                func_0xffffffff81183540(*puVar2);
            }
            if (puVar1 != (undefined8 *)0x0) {
                func_0xffffffff811545a0(0xffffffffc022cbe8);
                (**(code **)(puVar1[3] + 8))();
                func_0xffffffff81183540(*puVar1);
            }
            uVar5 = 0;
            goto code_r0xffffffffc0219247;
        }
        func_0xffffffff811545a0(0xffffffffc022cb88);
        func_0xffffffff81d0db90(0xffffffffc0226ab0);
    } else {
        func_0xffffffff811545a0(0xffffffffc022cb40);
        func_0xffffffff81d0db90(0xffffffffc0226ab0);
    }
code_r0xffffffffc0219275:
    uVar5 = 0xfffffff0;
code_r0xffffffffc0219247:
    LOCK();
    *(int32_t *)0xffffffffc0226ad0 = *(int32_t *)0xffffffffc0226ad0 + -1;
    UNLOCK();
    func_0xffffffff81183540(obj.__this_module);
    return uVar5;
}

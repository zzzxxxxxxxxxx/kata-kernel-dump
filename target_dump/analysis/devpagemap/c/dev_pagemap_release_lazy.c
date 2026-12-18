### dev_pagemap_release_lazy @ 0xffff87ff81361660

// WARNING: Control flow encountered bad instruction data
// WARNING: Instruction at (ram,0xffff87ff81361c1d) overlaps instruction at (ram,0xffff87ff81361c1b)
// 
// WARNING: Removing unreachable block (ram,0xffff87ff8136197c)
// WARNING: Removing unreachable block (ram,0xffff87ff81361984)
// WARNING: Removing unreachable block (ram,0xffff87ff81361c72)
// WARNING: Removing unreachable block (ram,0xffff87ff8136199e)
// WARNING: Removing unreachable block (ram,0xffff87ff813619c6)
// WARNING: Removing unreachable block (ram,0xffff87ff81361a48)
// WARNING: Removing unreachable block (ram,0xffff87ff81361a63)
// WARNING: Removing unreachable block (ram,0xffff87ff81361acc)
// WARNING: Removing unreachable block (ram,0xffff87ff81361a68)
// WARNING: Removing unreachable block (ram,0xffff87ff81361a86)
// WARNING: Removing unreachable block (ram,0xffff87ff81361a93)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b1f)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b2f)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b3b)
// WARNING: Removing unreachable block (ram,0xffff87ff81361bfc)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b4c)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b6c)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b82)
// WARNING: Removing unreachable block (ram,0xffff87ff81361aa5)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b91)
// WARNING: Removing unreachable block (ram,0xffff87ff81361b96)
// WARNING: Removing unreachable block (ram,0xffff87ff81361ba2)
// WARNING: Removing unreachable block (ram,0xffff87ff81361c0e)
// WARNING: Removing unreachable block (ram,0xffff87ff81361baf)
// WARNING: Removing unreachable block (ram,0xffff87ff81361bbf)
// WARNING: Removing unreachable block (ram,0xffff87ff81361bcf)
// WARNING: Removing unreachable block (ram,0xffff87ff81361aae)
// WARNING: Removing unreachable block (ram,0xffff87ff81361bed)
// WARNING: Removing unreachable block (ram,0xffff87ff813619ce)

undefined8 dev_pagemap_release_lazy(void *lazy)
{
    uint8_t *puVar1;
    uint8_t uVar2;
    uint8_t uVar3;
    int64_t iVar5;
    uint64_t uVar6;
    uint8_t uVar7;
    char cVar8;
    undefined8 *puVar9;
    int64_t *piVar10;
    char *pcVar11;
    uint8_t uVar12;
    char *in_RCX;
    int64_t iVar13;
    uint64_t in_RSI;
    int64_t in_GS_OFFSET;
    unkbyte10 Var14;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    uint8_t uVar4;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490);
    if (lazy != (void *)0x0) {
        if (*(int64_t *)((int64_t)lazy + 0x68) != 0) {
            sym.kobject_del();
            sym.kobject_put(*(undefined8 *)((int64_t)lazy + 0x68));
            *(undefined8 *)((int64_t)lazy + 0x68) = 0;
        }
        iVar13 = 0;
        sym.mutex_lock((int64_t)lazy + 0x38);
        *(undefined *)((int64_t)lazy + 0x70) = 1;
        var_40h = 0;
        while (var_40h = sym._find_next_bit(*(undefined8 *)((int64_t)lazy + 0x20), *(undefined8 *)((int64_t)lazy + 0x18)
                                           ), (uint64_t)var_40h < *(uint64_t *)((int64_t)lazy + 0x18)) {
            iVar13 = iVar13 + 0x200;
            LOCK();
            puVar1 = (uint8_t *)(*(int64_t *)((int64_t)lazy + 0x20) + (var_40h >> 3));
            *puVar1 = *puVar1 & ~('\x01' << (var_40h & 7U));
            UNLOCK();
            var_40h = var_40h + 1;
        }
        sym.mutex_unlock((int64_t)lazy + 0x38);
        sym.percpu_ref_kill_and_confirm(*(int64_t *)lazy + 0x30, 0);
        if (iVar13 != 0) {
            iVar5 = *(int64_t *)lazy;
            if ((*(uint64_t *)(iVar5 + 0x30) & 3) == 0) {
                piVar10 = (int64_t *)(in_GS_OFFSET + *(uint64_t *)(iVar5 + 0x30));
                *piVar10 = *piVar10 - iVar13;
            } else {
                piVar10 = *(int64_t **)(iVar5 + 0x38);
                LOCK();
                *piVar10 = *piVar10 - iVar13;
                UNLOCK();
                if (*piVar10 == 0) {
                    (**(code **)(*(int64_t *)(iVar5 + 0x38) + 8))(iVar5 + 0x30);
                }
            }
        }
        iVar13 = (int64_t)lazy + 0x28;
        sym.wait_for_completion(*(int64_t *)lazy + 0x40);
        var_40h = 0;
        puVar9 = (undefined8 *)sym.xa_find(iVar13, &var_40h, 0xffffffffffffffff, 0x80008);
        while (puVar9 != (undefined8 *)0x0) {
    // WARNING: Read-only address (ram,0xffff87ff81361ca5) is written
    // WARNING: Read-only address (ram,0xffff87ff81361de1) is written
    // WARNING: Read-only address (ram,0xffff87ff81361e44) is written
            sym.mem_hotplug_begin();
            sym.vendor_81335ac0(*puVar9, 0);
            piVar10 = (int64_t *)sym.xa_erase(iVar13, var_40h);
            iVar5 = *piVar10;
            uVar6 = *(uint64_t *)(iVar5 * 0x40 + _obj.vmemmap_base);
            sym.remove_pfn_range_from_zone
                      ((uint64_t)((uint32_t)(uVar6 >> 0x37) & 7) * 0x600 +
                       *(int64_t *)((uVar6 >> 0x3a) * 8 + -0x78007d48d020), iVar5, 0x200);
            sym.vendor_81335b40(iVar5);
            sym.mem_hotplug_done();
            sym.kfree(piVar10);
            LOCK();
            *(int64_t *)((int64_t)lazy + 0x58) = *(int64_t *)((int64_t)lazy + 0x58) + -1;
            UNLOCK();
            puVar9 = (undefined8 *)sym.xa_find_after(iVar13, &var_40h, 0xffffffffffffffff, 8);
        }
    // WARNING: Read-only address (ram,0xffff87ff81361ca5) is written
    // WARNING: Read-only address (ram,0xffff87ff81361de1) is written
    // WARNING: Read-only address (ram,0xffff87ff81361e44) is written
        iVar5 = *(int64_t *)lazy;
        sym.mem_hotplug_begin();
        sym.kernel_physical_mapping_remove
                  (*(int64_t *)(iVar5 + 0x88), (*(int64_t *)(iVar5 + 0x90) + 1) - *(int64_t *)(iVar5 + 0x88));
        sym.mem_hotplug_done();
        in_RCX = (char *)0x1;
        in_RSI = *(uint64_t *)(iVar5 + 0x88) >> 0xc;
        sym.untrack_pfn(0, in_RSI, (*(int64_t *)(iVar5 + 0x90) + 1) - *(uint64_t *)(iVar5 + 0x88));
        sym.pgmap_array_delete(iVar5 + 0x88);
        sym.percpu_ref_exit(iVar5 + 0x30);
        *(uint32_t *)(iVar5 + 100) = *(uint32_t *)(iVar5 + 100) & 0xfffffffd;
        sym.devmap_managed_enable_put(iVar5);
        sym.xa_destroy(iVar13);
        sym.kfree(*(undefined8 *)((int64_t)lazy + 0x20));
        sym.kfree();
    }
    if (var_38h == *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
        return 0;
    }
    pcVar11 = (char *)sym.__stack_chk_fail();
    if ((in_RSI & 4) == 0) {
        if ((uint32_t)in_RSI < 0x20) {
code_r0xffff87ff813618ff:
            puVar1 = (uint8_t *)(in_RCX + -0x1b7cbe24);
            uVar2 = *puVar1;
            uVar12 = (uint8_t)in_RCX;
            *puVar1 = *puVar1 + uVar12;
            puVar1 = (uint8_t *)(in_RCX + -0x7d);
            uVar3 = *puVar1;
            uVar7 = (uint8_t)pcVar11;
            uVar4 = *puVar1;
            *puVar1 = (uVar4 - uVar7) - CARRY1(uVar2, uVar12);
            *(uint8_t *)lazy =
                 (*(char *)lazy - uVar12) - (uVar3 < uVar7 || (uint8_t)(uVar4 - uVar7) < CARRY1(uVar2, uVar12));
            *pcVar11 = *pcVar11 + uVar7;
            *(char *)((int64_t)lazy + -0x7b) = *(char *)((int64_t)lazy + -0x7b) + uVar7;
            cVar8 = in(0xf);
            pcVar11 = (char *)CONCAT71((unkint7)((uint64_t)pcVar11 >> 8), cVar8);
            *pcVar11 = *pcVar11 + cVar8;
            *pcVar11 = *pcVar11 + cVar8;
            Var14 = sym.task_active_pid_ns(*(undefined8 *)0xffff880000031f80);
            cVar8 = (char)((unkuint10)Var14 >> 0x48);
            if ((int64_t)Var14 != 0) {
                *in_RCX = *in_RCX + cVar8;
                in((int16_t)((unkuint10)Var14 >> 0x40));
                pcVar11 = (char *)((in_RSI & 0xffffffff) + 0x39414840);
                *pcVar11 = *pcVar11 + (char)in_RCX;
    // WARNING: Bad instruction - Truncating control flow here
                halt_baddata();
            }
            if ((in_RSI & 8) != 0) {
                in_RCX[-0x6f8f1711] = in_RCX[-0x6f8f1711] + (char)in_RCX;
                return 0xfffffffffffffff2;
            }
            *in_RCX = *in_RCX + cVar8;
    // WARNING: Bad instruction - Truncating control flow here
            halt_baddata();
        }
    } else if ((in_RSI & 0x3ffffe0) == 0) goto code_r0xffff87ff813618ff;
    // WARNING: Read-only address (ram,0xffff87ff81361ca5) is written
    // WARNING: Read-only address (ram,0xffff87ff81361de1) is written
    // WARNING: Read-only address (ram,0xffff87ff81361e44) is written
    return 0xffffffffffffffea;
}

/* hpvs_proxy 3.5.7 key function decompilations (rz-ghidra, analysis ELF: stack_chk_fail call replaced by ud2).
 * Module text VA 0xffffffffc0219000; body address = symbol+6 for ftrace NOP prologue entries. */

/* === set_upgrade_timeout_s @ entry 0xffffffffc0219000 body 0xffffffffc0219006 size 0x5c === */
undefined8 fcn.ffffffffc0219006(undefined8 placeholder_0, int64_t arg2, int64_t arg_8h)
{
    code *pcVar1;
    undefined8 uVar2;
    undefined8 in_RDI;
    int64_t in_GS_OFFSET;
    int64_t iStack_18;
    int64_t var_10h;
    
    var_10h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar2 = func_0xffffffff81717fa0(in_RDI, 0, &iStack_18);
    if ((int32_t)uVar2 == 0) {
        if (iStack_18 == 0) {
            uVar2 = 0xffffffea;
        } else {
            **(int64_t **)(arg2 + 0x20) = iStack_18;
        }
    }
    if (var_10h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar2;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === set_freeze_timeout_s @ entry 0xffffffffc0219060 body 0xffffffffc0219066 size 0x64 === */
undefined8 fcn.ffffffffc0219066(undefined8 placeholder_0, int64_t arg2, int64_t arg_8h)
{
    code *pcVar1;
    undefined8 uVar2;
    undefined8 in_RDI;
    int64_t in_GS_OFFSET;
    int64_t iStack_18;
    int64_t var_10h;
    
    var_10h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar2 = func_0xffffffff81717fa0(in_RDI, 0, &iStack_18);
    if ((int32_t)uVar2 == 0) {
        if (iStack_18 - 1U < 0xe10) {
            **(int64_t **)(arg2 + 0x20) = iStack_18;
        } else {
            uVar2 = 0xffffffea;
        }
    }
    if (var_10h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar2;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === upgrade_is_broken @ entry 0xffffffffc02190e0 body 0xffffffffc02190e6 size 0x6e === */
int32_t fcn.ffffffffc02190e6(void)
{
    int64_t iVar1;
    int64_t iVar2;
    int64_t iVar3;
    
    iVar2 = *(int64_t *)0xffffffffc0226bc0;
    iVar1 = *(int64_t *)0xffffffffc0226020;
    if (*(char *)0xffffffffc0226bb8 != '\0') {
        if (*(int32_t *)0xffffffffc0226bc8 != 0) {
            return *(int32_t *)0xffffffffc0226bc8;
        }
        if (0 < *(int32_t *)0xffffffffc0226af8) {
            *(undefined4 *)0xffffffffc0226bc8 = 0xffffff00;
            return -0x10;
        }
        iVar3 = func_0xffffffff81192470();
        if (iVar2 < iVar3 + iVar1 * -1000000000) {
            *(undefined4 *)0xffffffffc0226bc8 = 0xffffffc2;
            return -0x3e;
        }
    }
    return 0;
}

/* === trigger_unload @ entry 0xffffffffc0219150 body 0xffffffffc0219156 size 0x1a6 === */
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

/* === trigger_freeze @ entry 0xffffffffc0219c50 body 0xffffffffc0219c56 size 0x187 === */
int32_t fcn.ffffffffc0219c56(int64_t arg_8h)
{
    code *pcVar1;
    int32_t iVar2;
    int32_t iVar3;
    int32_t iVar4;
    int64_t iVar5;
    undefined8 in_RDI;
    int64_t in_GS_OFFSET;
    bool bVar6;
    int64_t iStack_60;
    int64_t var_58h;
    int64_t var_18h;
    
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar3 = func_0xffffffff81717fa0(in_RDI, 0, &iStack_60);
    if (iVar3 == 0) {
        if (iStack_60 == 0) {
            iVar4 = *(int32_t *)0xffffffffc0226ad8;
            if (((*(int64_t *)0xffffffffc0226aa0 != 0) && (*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) != 0)) &&
               (pcVar1 = *(code **)(*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) + 0x40), pcVar1 != (code *)0x0))
            {
                (*pcVar1)();
                iVar4 = *(int32_t *)0xffffffffc0226ad8;
            }
            do {
                if (iVar4 == 0) break;
                LOCK();
                bVar6 = iVar4 != *(int32_t *)0xffffffffc0226ad8;
                iVar2 = iVar4 + -1;
                if (bVar6) {
                    iVar4 = *(int32_t *)0xffffffffc0226ad8;
                    iVar2 = *(int32_t *)0xffffffffc0226ad8;
                }
                *(int32_t *)0xffffffffc0226ad8 = iVar2;
                UNLOCK();
            } while (bVar6);
            func_0xffffffff8113a830(0xffffffffc0226b70, 0x30003, 0, 0);
            func_0xffffffff811545a0(0xffffffffc022cefc, 0xffffffffc022cf46);
        } else {
            iVar3 = -0x16;
            if (iStack_60 == 1) {
                LOCK();
                *(int32_t *)0xffffffffc0226ad8 = *(int32_t *)0xffffffffc0226ad8 + 1;
                UNLOCK();
                iVar5 = func_0xffffffff8118b6f0(*(int32_t *)0xffffffffc0226018 * 0x300);
                iVar5 = *(int64_t *)0xffffffff82a079c0 + iVar5;
                while (iVar3 = sym._store(), 0 < iVar3) {
                    if (-1 < *(int64_t *)0xffffffff82a079c0 - iVar5) {
                        iVar3 = -0x3e;
                        goto code_r0xffffffffc0219d14;
                    }
                    sym.p_all(1);
                }
                if (((*(int64_t *)0xffffffffc0226aa0 == 0) || (*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) == 0)
                    ) || (pcVar1 = *(code **)(*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) + 0x38),
                         pcVar1 == (code *)0x0)) {
                    iVar3 = -0x5f;
                } else {
                    iVar3 = (*pcVar1)(iVar5);
                }
code_r0xffffffffc0219d14:
                sym.hpvs_snprintf(&var_58h, 0x40, 0xffffffffc022cf5b, iVar3);
                func_0xffffffff811545a0(0xffffffffc022cefc, &var_58h);
            }
        }
    }
    if (var_18h != *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
    // WARNING: Does not return
        pcVar1 = (code *)invalidInstructionException();
        (*pcVar1)();
    }
    return iVar3;
}

// WARNING: Control flow encountered bad instruction data

/* === get_vsp_status @ entry 0xffffffffc0219820 body 0xffffffffc0219826 size 0x116 === */
void fcn.ffffffffc0219826(int64_t arg1)
{
    undefined4 uVar1;
    undefined uVar2;
    undefined4 uVar3;
    undefined4 uVar4;
    undefined4 uVar5;
    undefined4 uVar6;
    undefined4 uVar7;
    undefined8 uVar8;
    undefined4 uVar9;
    undefined8 uVar10;
    undefined4 uVar11;
    undefined4 uVar12;
    int64_t var_50h;
    int64_t var_40h;
    int64_t var_34h;
    
    uVar3 = *(undefined4 *)0xffffffffc0226bc8;
    uVar2 = *(undefined *)0xffffffffc0226bb8;
    uVar1 = *(undefined4 *)0xffffffffc0226af8;
    if (*(int64_t *)0xffffffffc0226aa8 == 0) {
        uVar7 = 0;
        uVar9 = 0;
        uVar10 = 0xffffffffc022cf41;
    } else {
        uVar9 = *(undefined4 *)(*(int64_t *)0xffffffffc0226aa8 + 0x28);
        uVar7 = *(undefined4 *)(*(int64_t *)0xffffffffc0226aa8 + 0x10);
        uVar10 = *(undefined8 *)(*(int64_t *)0xffffffffc0226aa8 + 8);
    }
    if (*(int64_t *)0xffffffffc0226aa0 == 0) {
        uVar11 = 0;
        uVar12 = 0;
        uVar8 = 0xffffffffc022cf41;
    } else {
        uVar12 = *(undefined4 *)(*(int64_t *)0xffffffffc0226aa0 + 0x28);
        uVar11 = *(undefined4 *)(*(int64_t *)0xffffffffc0226aa0 + 0x10);
        uVar8 = *(undefined8 *)(*(int64_t *)0xffffffffc0226aa0 + 8);
    }
    uVar4 = sym.vsp_none_count_read();
    uVar5 = sym.vsp_recv_count_read();
    uVar6 = sym._store();
    func_0xffffffff81cf9250
              (arg1, 0x1000, 0xffffffffc022cd80, *(undefined4 *)0xffffffffc0226ad8, *(undefined4 *)0xffffffffc0226adc, 
               uVar6, uVar5, uVar4, uVar1, uVar8, uVar11, uVar12, uVar10, uVar7, uVar9, uVar2, uVar3);
    return;
}

/* === register_vs_module @ entry 0xffffffffc0219300 body 0xffffffffc0219306 size 0xf3 === */
int32_t fcn.ffffffffc0219306(int64_t arg1)
{
    int64_t iVar1;
    char cVar2;
    int32_t iVar3;
    
    func_0xffffffff81d0ec10(0xffffffffc0226ab0);
    iVar1 = *(int64_t *)0xffffffffc0226aa0;
    cVar2 = func_0xffffffff81184180(*(undefined8 *)arg1);
    if (cVar2 == '\0') {
        func_0xffffffff811545a0(0xffffffffc022cc10);
        iVar3 = -0x16;
        func_0xffffffff81d0db90(0xffffffffc0226ab0);
    } else {
        if (*(undefined8 **)0xffffffffc0226aa8 != (undefined8 *)0x0) {
            func_0xffffffff811545a0(0xffffffffc022cc40, *(undefined4 *)(*(undefined8 **)0xffffffffc0226aa8 + 2));
            func_0xffffffff81183540(**(undefined8 **)0xffffffffc0226aa8);
        }
        *(undefined4 *)(arg1 + 0x14) = 0x772b;
        if (iVar1 == 0) {
            *(int64_t *)0xffffffffc0226aa0 = arg1;
            func_0xffffffff81d09390(0xffffffffc0226ab0);
            func_0xffffffff811545a0(0xffffffffc022cc88);
            iVar3 = (*(code *)**(undefined8 **)(*(int64_t *)0xffffffffc0226aa0 + 0x18))();
            if (iVar3 != 0) {
                func_0xffffffff811545a0(0xffffffffc022ccb8, iVar3);
                *(undefined8 *)0xffffffffc0226aa0 = 0;
                func_0xffffffff81183540(*(undefined8 *)arg1);
                return iVar3;
            }
        } else {
            *(int64_t *)0xffffffffc0226aa8 = (undefined8 *)arg1;
            func_0xffffffff81d0db90(0xffffffffc0226ab0);
        }
        iVar3 = 0;
    }
    return iVar3;
}

/* === vsp_call_upgrade_stage @ entry 0xffffffffc021a130 body 0xffffffffc021a136 size 0x4c === */
undefined4 fcn.ffffffffc021a136(int64_t arg1)
{
    undefined4 uVar1;
    
    uVar1 = (**(code **)(*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) + 0x20))
                      (*(undefined8 *)0xffffffffc0226aa8, arg1 & 0xffffffff);
    func_0xffffffff811545a0
              (0xffffffffc022ce50, arg1 & 0xffffffff, *(undefined8 *)((int64_t)(int32_t)arg1 * 8 + -0x3fdd9fc0), uVar1);
    return uVar1;
}

/* === vsp_call_upgrade_module @ entry 0xffffffffc021a180 body 0xffffffffc021a186 size 0x21 === */
void fcn.ffffffffc021a186(void)
{
    // WARNING: Could not recover jumptable at 0xffffffffc021a19c. Too many branches
    // WARNING: Treating indirect jump as call
    (**(code **)(*(int64_t *)(*(int64_t *)0xffffffffc0226aa8 + 0x18) + 0x10))(*(undefined8 *)0xffffffffc0226aa0);
    return;
}

/* === vsp_call_degrade_module @ entry 0xffffffffc021a1b0 body 0xffffffffc021a1b6 size 0x2a === */
void fcn.ffffffffc021a1b6(void)
{
    if (*(uint32_t *)(*(int64_t *)0xffffffffc0226aa8 + 0x10) < *(uint32_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x10)) {
    // WARNING: Could not recover jumptable at 0xffffffffc021a1d4. Too many branches
    // WARNING: Treating indirect jump as call
        (**(code **)(*(int64_t *)(*(int64_t *)0xffffffffc0226aa0 + 0x18) + 0x18))();
        return;
    }
    return;
}

/* === vsp_replace_curr_module @ entry 0xffffffffc021a1e0 body 0xffffffffc021a1e6 size 0x2f === */
void fcn.ffffffffc021a1e6(void)
{
    func_0xffffffff81183540(**(undefined8 **)0xffffffffc0226aa0);
    *(undefined8 *)0xffffffffc0226aa0 = (undefined8 *)*(undefined8 *)0xffffffffc0226aa8;
    *(undefined8 *)0xffffffffc0226aa8 = 0;
    return;
}

/* === __vsp_wait_end @ entry 0xffffffffc021a430 body 0xffffffffc021a436 size 0xa9 === */
int32_t fcn.ffffffffc021a436(int64_t arg1)
{
    code *pcVar1;
    int32_t iVar2;
    int32_t iVar3;
    undefined4 uVar4;
    undefined4 uVar5;
    undefined8 uVar6;
    int64_t in_GS_OFFSET;
    undefined auStack_60 [64];
    int64_t var_20h;
    
    var_20h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar6 = sym.hpvs_msecs_to_jiffies(1);
    do {
        iVar2 = sym.upgrade_is_broken();
        iVar3 = iVar2;
        if (iVar2 != 0) {
code_r0xffffffffc021a487:
            uVar4 = sym.vsp_recv_count_read();
            uVar5 = sym._store();
            sym.hpvs_snprintf(auStack_60, 0x40, 0xffffffffc022ce88, uVar5, uVar4, iVar3);
            sym.hpvs_info(auStack_60);
            iVar2 = iVar3;
            break;
        }
        if ((int32_t)arg1 == 1) {
            iVar3 = sym.p_all();
        } else {
            iVar3 = sym.vsp_recv_end_wq_wait_int_timeout(uVar6);
        }
        if (iVar3 < 0) goto code_r0xffffffffc021a487;
    } while (iVar3 == 0);
    if (var_20h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar2;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === vsm_begin_access @ entry 0xffffffffc021a7c0 body 0xffffffffc021a7c6 size 0x237 === */
void fcn.ffffffffc021a7c6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    code *pcVar1;
    char cVar2;
    uint8_t uVar3;
    uint32_t uVar4;
    int32_t iVar5;
    int32_t iVar6;
    int32_t *piVar7;
    undefined8 uVar8;
    uint8_t *puVar9;
    uint64_t uVar10;
    int64_t in_GS_OFFSET;
    int64_t var_74h;
    int64_t var_30h;
    
    uVar10 = arg3 & 0xffffffff;
    var_30h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.hpvs_BUG_ON(*(int32_t *)arg2 != 0);
    iVar5 = (int32_t)arg1;
    if (iVar5 == 0) {
        if (var_30h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
            piVar7 = (int32_t *)
                     (*(int64_t *)0xffffffffc0226af0 + *(int64_t *)((int64_t)(int32_t)arg3 * 8 + -0x7dcb2280));
            LOCK();
            *piVar7 = *piVar7 + 1;
            UNLOCK();
            return;
        }
        goto code_r0xffffffffc021a9f2;
    }
    if (iVar5 == 1) {
        sym.vsp_send_count_inc(uVar10);
        cVar2 = sym.hpvs_in_atomic();
        if (cVar2 == '\0') goto code_r0xffffffffc021a81c;
code_r0xffffffffc021a8c4:
        *(undefined4 *)arg2 = 1;
        sym.hpvs_WARN(0xffffffffc022d017);
        while( true ) {
            sym.vsp_fail_count_inc();
            cVar2 = sym.hpvs_in_atomic();
            if ((cVar2 != '\0') || (cVar2 = sym.vsp_is_upgrading_get(), cVar2 == '\0')) break;
            sym.vsp_fail_count_dec();
            sym.vsp_upgraded_wq_wait();
        }
    } else {
        sym.vsp_recv_count_inc();
        cVar2 = sym.hpvs_in_atomic();
        if (cVar2 != '\0') goto code_r0xffffffffc021a8c4;
code_r0xffffffffc021a81c:
        sym.hpvs_debug_check();
        uVar8 = sym.hpvs_current_pid();
        puVar9 = (uint8_t *)sym.vsp_fn_count_load(uVar8);
        if (puVar9 == (uint8_t *)0x0) {
            puVar9 = (uint8_t *)sym.hpvs_kzalloc(4);
            if (puVar9 == (uint8_t *)0x0) {
                sym.hpvs_WARN(0xffffffffc022d02a);
            } else {
                iVar6 = sym.vsp_fn_count_store(uVar8, puVar9);
                if (iVar6 == 0) goto code_r0xffffffffc021a83d;
                var_74h._0_4_ = iVar6;
                sym.hpvs_kfree(puVar9);
                sym.hpvs_snprintf((int64_t)&var_74h + 4, 0x40, 0xffffffffc022d03a, (int32_t)var_74h);
                sym.hpvs_err((int64_t)&var_74h + 4);
            }
            *(undefined4 *)arg2 = 2;
            while( true ) {
                sym.vsp_fail_count_inc();
                cVar2 = sym.hpvs_in_atomic();
                if ((cVar2 != '\0') || (cVar2 = sym.vsp_is_upgrading_get(), cVar2 == '\0')) break;
                sym.vsp_fail_count_dec();
                sym.vsp_upgraded_wq_wait();
            }
        } else {
code_r0xffffffffc021a83d:
            uVar3 = puVar9[1];
            if (iVar5 == 1) {
                *puVar9 = *puVar9 + 1;
                uVar4 = (uint32_t)uVar3 + (uint32_t)*puVar9;
            } else {
                if (iVar5 == 2) {
                    uVar3 = uVar3 + 1;
                    puVar9[1] = uVar3;
                }
                uVar4 = (uint32_t)uVar3 + (uint32_t)*puVar9;
            }
            if (uVar4 < 2) {
                if (iVar5 == 1) {
                    while (iVar5 = sym.vsp_stop_send_read(), iVar5 != 0) {
                        sym.vsp_wait_stop_send(1, uVar10);
                    }
                } else {
                    func_0xffffffffb296ab6f();
                    iVar5 = sym.vsp_stop_recv_read();
                    while (iVar5 != 0) {
                        sym.vsp_wait_stop_recv(2, uVar10);
                        iVar5 = sym.vsp_stop_recv_read();
                    }
                }
            }
        }
    }
    if (var_30h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return;
    }
code_r0xffffffffc021a9f2:
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

// WARNING: [rz-ghidra] Variable var_1h extends beyond the stackframe. Try changing its type to something smaller.

/* === vsm_end_access @ entry 0xffffffffc021aa00 body 0xffffffffc021aa06 size 0xae === */
void fcn.ffffffffc021aa06(int64_t arg1, int64_t arg2, int64_t arg3)
{
    code *pcVar1;
    undefined8 uVar2;
    char *pcVar3;
    int64_t in_GS_OFFSET;
    undefined auStack_58 [64];
    int64_t var_18h;
    
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.dec_access_count(arg1, arg3 & 0xffffffff);
    if ((int32_t)arg1 != 0) {
        if ((int32_t)arg2 - 1U < 2) {
            if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
                LOCK();
                *(int32_t *)0xffffffffc0226af8 = *(int32_t *)0xffffffffc0226af8 + -1;
                UNLOCK();
                if (*(int32_t *)0xffffffffc0226af8 != 0) {
                    return;
                }
                func_0xffffffff8113a830(0xffffffffc0226b58, 3, 0, 0);
                LOCK();
                *(int32_t *)0xffffffffc0226ad4 = *(int32_t *)0xffffffffc0226ad4 + 1;
                UNLOCK();
                LOCK();
                UNLOCK();
                return;
            }
            goto code_r0xffffffffc021aaa9;
        }
        uVar2 = sym.hpvs_current_pid();
        pcVar3 = (char *)sym.vsp_fn_count_load(uVar2);
        if (pcVar3 == (char *)0x0) {
            sym.hpvs_snprintf(auStack_58, 0x40, 0xffffffffc022d053, uVar2);
            sym.hpvs_WARN(auStack_58);
        } else if ((int32_t)arg1 == 1) {
            *pcVar3 = *pcVar3 + -1;
        } else {
            pcVar3[1] = pcVar3[1] + -1;
        }
    }
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return;
    }
code_r0xffffffffc021aaa9:
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_24h

/* === upgrade_module @ entry 0xffffffffc021a4e0 body 0xffffffffc021a4e6 size 0x222 === */

int32_t fcn.ffffffffc021a4e6(void)
{
    code *pcVar1;
    int32_t iVar2;
    int64_t iVar3;
    int64_t in_GS_OFFSET;
    undefined auStack_58 [64];
    int64_t var_18h;
    
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.lock_vsp();
    iVar3 = sym.vsp_curr_get();
    if (iVar3 != 0) {
        iVar3 = sym.vsp_new_vsm_get();
        if (iVar3 != 0) {
            iVar2 = sym.vsp_call_upgrade_stage(0);
            if (iVar2 == 0) {
                sym.vsp_upgrade_err_set(0);
                sym.vsp_start_time_set();
                sym.vsp_is_upgrading_set(1);
                sym.hpvs_smp_mb();
                iVar2 = sym.vsp_call_upgrade_stage(1);
                if (iVar2 == 0) {
                    sym.vsp_stop_send_inc();
                    iVar2 = sym.vsp_call_upgrade_stage(2);
                    if (iVar2 == 0) {
                        iVar2 = sym.__vsp_wait_end(1);
                        sym.hpvs_snprintf(auStack_58, 0x40, 0xffffffffc022cfdb, iVar2);
                        sym.hpvs_info(auStack_58);
                        if (iVar2 == 0) {
                            iVar2 = sym.vsp_call_upgrade_stage(3);
                            if (iVar2 == 0) {
                                sym.vsp_stop_recv_inc();
                                iVar2 = sym.vsp_call_upgrade_stage(4);
                                if (iVar2 == 0) {
                                    iVar2 = sym.__vsp_wait_end(2);
                                    sym.hpvs_snprintf(auStack_58, 0x40, 0xffffffffc022cff9, iVar2);
                                    sym.hpvs_info(auStack_58);
                                    if (iVar2 == 0) {
                                        iVar2 = sym.vsp_call_upgrade_stage(5);
                                        if (iVar2 == 0) {
                                            iVar2 = sym.vsp_call_upgrade_module();
                                            if (iVar2 == 0) {
                                                sym.vsp_call_degrade_module();
                                                sym.vsp_replace_curr_module();
                                                sym.vsp_resume_recv();
                                                sym.vsp_call_upgrade_stage(6);
                                                sym.vsp_resume_send();
                                                sym.vsp_call_upgrade_stage(7);
                                                sym.vsp_none_end_wq_wait();
                                                sym.vsp_fail_end_wq_wait();
                                                sym.vsp_call_upgrade_stage(8);
                                                goto code_r0xffffffffc021a554;
                                            }
                                        }
                                    }
                                }
                                sym.vsp_resume_recv();
                                sym.vsp_call_upgrade_stage(6);
                            }
                        }
                    }
                    sym.vsp_resume_send();
                    sym.vsp_call_upgrade_stage(7);
                    if (iVar2 != -0x3e) {
                        iVar3 = sym.vsp_remain_ktime_get();
                        if (0 < iVar3) {
                            sym.vsp_none_end_wq_wait_timeout(iVar3);
                        }
                        iVar3 = sym.vsp_remain_ktime_get();
                        if (0 < iVar3) {
                            sym.vsp_fail_end_wq_wait_timeout(iVar3);
                        }
                    }
                    sym.vsp_call_upgrade_stage(8);
                }
code_r0xffffffffc021a554:
                sym.vsp_is_upgrading_set(0);
                sym.vsp_upgraded_wq_wake_up_all();
                sym.vsp_upgrade_err_set(0);
            }
            sym.unlock_vsp();
            goto code_r0xffffffffc021a56c;
        }
    }
    sym.unlock_vsp();
    iVar2 = -0x16;
    sym.hpvs_info(0xffffffffc022cfc2);
code_r0xffffffffc021a56c:
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar2;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === vs_v_bus_name @ entry 0xffffffffc021b2f0 body 0xffffffffc021b2f6 size 0xad === */
undefined8 fcn.ffffffffc021b2f6(int64_t arg1)
{
    undefined4 uVar1;
    undefined4 uVar2;
    int64_t iVar3;
    code *pcVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    undefined4 var_2ch;
    int64_t var_28h;
    
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_2ch = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(arg1 + 0x2f0) + 0xb8);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    uVar5 = 0xffffffffffffffda;
    sym.vsm_begin_access(uVar1, &var_2ch, uVar2);
    iVar3 = *(int64_t *)(*(int64_t *)(arg1 + 0x2f0) + 0x88);
    if ((iVar3 != 0) && (pcVar4 = *(code **)(iVar3 + 0x58), pcVar4 != (code *)0x0)) {
        uVar5 = (*pcVar4)(arg1);
    }
    sym.vsm_end_access(uVar1, var_2ch, uVar2);
    if (var_28h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_24h

/* === vs_v_get_status @ entry 0xffffffffc021b880 body 0xffffffffc021b886 size 0xa4 === */
undefined4 fcn.ffffffffc021b886(int64_t arg1)
{
    undefined4 uVar1;
    undefined4 uVar2;
    int64_t iVar3;
    code *pcVar4;
    undefined4 uVar5;
    int64_t in_GS_OFFSET;
    undefined4 var_24h;
    int64_t var_20h;
    
    var_20h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_24h = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(arg1 + 0x2f0) + 0x9c);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    sym.vsm_begin_access(uVar1, &var_24h, uVar2);
    iVar3 = *(int64_t *)(*(int64_t *)(arg1 + 0x2f0) + 0x88);
    if ((iVar3 == 0) || (pcVar4 = *(code **)(iVar3 + 0x18), pcVar4 == (code *)0x0)) {
        uVar5 = 0xffffffda;
    } else {
        uVar5 = (*pcVar4)(arg1);
    }
    sym.vsm_end_access(uVar1, var_24h, uVar2);
    if (var_20h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_24h

/* === vs_f_read_iter @ entry 0xffffffffc0221980 body 0xffffffffc0221986 size 0xbb === */
undefined8 fcn.ffffffffc0221986(int64_t arg1, int64_t arg2)
{
    undefined4 uVar1;
    undefined4 uVar2;
    int64_t iVar3;
    code *pcVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    undefined4 var_2ch;
    int64_t var_28h;
    
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_2ch = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(*(int64_t *)arg1 + 0xb0) + 0x11c);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    sym.vsm_begin_access(uVar1, &var_2ch, uVar2);
    iVar3 = *(int64_t *)(*(int64_t *)(*(int64_t *)arg1 + 0xb0) + 0x108);
    if ((iVar3 == 0) || (pcVar4 = *(code **)(iVar3 + 0x20), pcVar4 == (code *)0x0)) {
        uVar5 = 0xffffffffffffffda;
    } else {
        uVar5 = (*pcVar4)(arg1, arg2);
    }
    sym.vsm_end_access(uVar1, var_2ch, uVar2);
    if (var_28h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_3ch

/* === vs_f_write_iter @ entry 0xffffffffc02218c0 body 0xffffffffc02218c6 size 0xbb === */
undefined8 fcn.ffffffffc02218c6(int64_t arg1, int64_t arg2)
{
    undefined4 uVar1;
    undefined4 uVar2;
    int64_t iVar3;
    code *pcVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    undefined4 var_2ch;
    int64_t var_28h;
    
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_2ch = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(*(int64_t *)arg1 + 0xb0) + 0x120);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    sym.vsm_begin_access(uVar1, &var_2ch, uVar2);
    iVar3 = *(int64_t *)(*(int64_t *)(*(int64_t *)arg1 + 0xb0) + 0x108);
    if ((iVar3 == 0) || (pcVar4 = *(code **)(iVar3 + 0x28), pcVar4 == (code *)0x0)) {
        uVar5 = 0xffffffffffffffda;
    } else {
        uVar5 = (*pcVar4)(arg1, arg2);
    }
    sym.vsm_end_access(uVar1, var_2ch, uVar2);
    if (var_28h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_2ch

/* === vs_i_lookup @ entry 0xffffffffc021f9e0 body 0xffffffffc021f9e6 size 0xba === */
undefined8 fcn.ffffffffc021f9e6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    undefined4 uVar1;
    undefined4 uVar2;
    undefined8 *puVar3;
    code *pcVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    undefined4 var_3ch;
    int64_t var_38h;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_3ch = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(arg1 + 0x30) + 0x108);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    uVar5 = 0xffffffffffffffda;
    sym.vsm_begin_access(uVar1, &var_3ch, uVar2);
    puVar3 = *(undefined8 **)(*(int64_t *)(arg1 + 0x30) + 0x100);
    if ((puVar3 != (undefined8 *)0x0) && (pcVar4 = (code *)*puVar3, pcVar4 != (code *)0x0)) {
        uVar5 = (*pcVar4)(arg1, arg2, arg3 & 0xffffffff);
    }
    sym.vsm_end_access(uVar1, var_3ch, uVar2);
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_3ch

undefined4

/* === vs_dma_map_page @ entry 0xffffffffc021c610 body 0xffffffffc021c616 size 0xdc === */
undefined8 fcn.ffffffffc021c616(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4, int64_t arg5, int64_t arg6)
{
    undefined4 uVar1;
    undefined4 uVar2;
    int64_t iVar3;
    code *pcVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    int64_t var_50h;
    int64_t var_48h;
    undefined4 var_3ch;
    int64_t var_38h;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_3ch = 0;
    uVar1 = *(undefined4 *)(*(int64_t *)(arg1 + 0x228) + 0xd8);
    uVar2 = *(undefined4 *)(in_GS_OFFSET + 0x31f8c);
    sym.vsm_begin_access(uVar1, &var_3ch, uVar2);
    iVar3 = *(int64_t *)(*(int64_t *)(arg1 + 0x228) + 200);
    if ((iVar3 == 0) || (pcVar4 = *(code **)(iVar3 + 0x48), pcVar4 == (code *)0x0)) {
        uVar5 = 0xffffffffffffffda;
    } else {
        uVar5 = (*pcVar4)(arg1, arg2, arg3, arg4, arg5 & 0xffffffff, arg6);
    }
    sym.vsm_end_access(uVar1, var_3ch, uVar2);
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_3ch

/* === proxy_exit @ entry 0xffffffffc0223fe0 body 0xffffffffc0223fe0 size 0xbd === */
void sym.proxy_exit(void)
{
    code *pcVar1;
    int64_t iVar2;
    int64_t in_GS_OFFSET;
    undefined8 uStack_20;
    int64_t var_18h;
    
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    func_0xffffffff811545a0(0xffffffffc022cce8);
    uStack_20 = 0;
    iVar2 = func_0xffffffff81cfafa0(0xffffffffc0226b00, &uStack_20, 0xffffffffffffffff, 8);
    while (iVar2 != 0) {
        func_0xffffffff812dc810(iVar2);
        iVar2 = func_0xffffffff81cfb070(0xffffffffc0226b00, &uStack_20, 0xffffffffffffffff, 8);
    }
    func_0xffffffff81cfbbb0(0xffffffffc0226b00);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226ae0);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226ae8);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226af0);
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

void sym.proxy_exit(void)
{
    code *pcVar1;
    int64_t iVar2;
    int64_t in_GS_OFFSET;
    undefined8 uStack_20;
    int64_t var_18h;
    
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    func_0xffffffff811545a0(0xffffffffc022cce8);
    uStack_20 = 0;
    iVar2 = func_0xffffffff81cfafa0(0xffffffffc0226b00, &uStack_20, 0xffffffffffffffff, 8);
    while (iVar2 != 0) {
        func_0xffffffff812dc810(iVar2);
        iVar2 = func_0xffffffff81cfb070(0xffffffffc0226b00, &uStack_20, 0xffffffffffffffff, 8);
    }
    func_0xffffffff81cfbbb0(0xffffffffc0226b00);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226ae0);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226ae8);
    func_0xffffffff812d8020(*(undefined8 *)0xffffffffc0226af0);
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

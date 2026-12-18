### zone_device_page_init @ 0xffff87ff81360660

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Detected overlap for variable var_99h

void zone_device_page_init(void *page)
{
    char *pcVar1;
    int64_t iVar2;
    undefined8 *puVar3;
    uint64_t uVar4;
    code *pcVar5;
    uint8_t *puVar6;
    uint8_t uVar7;
    char cVar8;
    uint32_t uVar9;
    uint64_t *puVar10;
    char *pcVar11;
    int32_t iVar12;
    int64_t iVar13;
    char *in_RCX;
    int64_t *piVar14;
    uint64_t uVar15;
    int64_t unaff_RBX;
    undefined8 uVar16;
    undefined8 *unaff_RBP;
    int32_t iVar17;
    uint64_t *puVar18;
    uint64_t *puVar19;
    undefined8 unaff_R12;
    undefined8 unaff_R13;
    undefined8 unaff_R14;
    undefined8 unaff_R15;
    int64_t in_GS_OFFSET;
    bool bVar20;
    undefined auVar21 [16];
    int64_t var_a8h;
    int64_t var_a0h;
    int64_t var_98h;
    int64_t var_90h;
    int64_t var_88h;
    int64_t var_78h;
    int64_t var_70h;
    int64_t var_68h;
    int64_t var_60h;
    int64_t var_58h;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    piVar14 = *(int64_t **)((int64_t)page + 8);
    pcVar11 = (char *)piVar14[6];
    if (((uint64_t)pcVar11 & 3) == 0) {
        *(int64_t *)(pcVar11 + in_GS_OFFSET) = *(int64_t *)(pcVar11 + in_GS_OFFSET) + 1;
code_r0xffff87ff81360676:
        *(undefined4 *)((int64_t)page + 0x34) = 1;
        pcVar1 = (char *)(unaff_RBX + 0x1a80847);
        *pcVar1 = *pcVar1 + (char)in_RCX;
        if (*pcVar1 != '\0') {
            page = pcVar11 + -1;
        }
        LOCK();
        uVar15 = *(uint64_t *)page;
        *(uint64_t *)page = *(uint64_t *)page | 1;
        UNLOCK();
        if ((uVar15 & 1) == 0) {
            return;
        }
        *in_RCX = *in_RCX + (char)((uint64_t)piVar14 >> 8);
        uVar16 = *unaff_RBP;
        iVar17 = 0;
        *unaff_RBP = unaff_R15;
        unaff_RBP[-1] = unaff_R14;
        unaff_RBP[-2] = unaff_R13;
        unaff_RBP[-3] = unaff_R12;
        unaff_RBP[-4] = uVar16;
        iVar12 = (int32_t)in_RCX;
        iVar13 = -0x78007d5f84c0;
        unaff_RBP[-5] = unaff_RBX;
        unaff_RBP[-6] = *(undefined8 *)(in_GS_OFFSET + -0x77fffffdf490);
        uVar15 = (uint64_t)((int64_t)page * 0x61c8864680b583eb) >> 0x38;
        iVar2 = uVar15 * 0x18;
        unaff_RBP[-0x12] = iVar2;
        puVar19 = (uint64_t *)(iVar2 + -0x78007d5f84c0);
        *(undefined4 *)(unaff_RBP + -0x13) = *(undefined4 *)0xffff87ff82aa1068;
        if (((*(uint64_t *)page & 8) == 0) &&
           (uVar4 = *(uint64_t *)page, *(uint8_t *)((int64_t)unaff_RBP + -0x91) = (uint8_t)(uVar4 >> 9) & 1,
           (uVar4 >> 9 & 1) != 0)) {
            *(undefined4 *)(unaff_RBP + -0x14) = 0;
            unaff_RBP[-0x15] = 0xffff87ff812ade07;
            sym.psi_memstall_enter(unaff_RBP + -0xe);
            iVar17 = *(int32_t *)(unaff_RBP + -0x14);
        } else {
            *(undefined *)((int64_t)unaff_RBP + -0x91) = 0;
        }
        puVar3 = unaff_RBP + -8;
        unaff_RBP[-0xd] = page;
        unaff_RBP[-9] = 0xffff87ff812ac420;
        unaff_RBP[-8] = puVar3;
        uVar16 = *(undefined8 *)(in_GS_OFFSET + -0x77fffffce080);
        unaff_RBP[-7] = puVar3;
        unaff_RBP[-10] = uVar16;
        *(int32_t *)(unaff_RBP + -0xc) = iVar17;
        unaff_RBP[-0x14] = (int64_t)iVar17;
        if (iVar12 == 0) goto code_r0xffff87ff812adcff;
        *(undefined4 *)(unaff_RBP + -0xb) = 0;
        do {
            unaff_RBP[-0x15] = 0xffff87ff812adc0a;
            sym._raw_spin_lock_irq(puVar19);
            LOCK();
            *(uint8_t *)page = (uint8_t)*(uint64_t *)page | 0x80;
            UNLOCK();
            uVar4 = unaff_RBP[-0x14];
            if ((*(uint8_t *)(unaff_RBP + -0xb) & 1) == 0) {
                if ((*(uint8_t *)((int64_t)page + ((int64_t)uVar4 >> 3)) >> (uVar4 & 7) & 1) == 0)
                goto code_r0xffff87ff812adc29;
code_r0xffff87ff812add7e:
                unaff_RBP[-0x11] = *(undefined8 *)(iVar2 + -0x78007d5f84b0);
                unaff_RBP[-0x10] = unaff_RBP[-0x12] + -0x78007d5f84b8;
                unaff_RBP[-0x15] = 0xffff87ff812adda6;
                cVar8 = sym.__list_add_valid_or_report(puVar3);
                if (cVar8 != '\0') {
                    piVar14 = (int64_t *)unaff_RBP[-0x11];
                    uVar16 = unaff_RBP[-0x10];
                    iVar13 = -0x78007d5f84c0;
                    *(undefined8 **)(uVar15 * 0x18 + -0x78007d5f84b0) = puVar3;
                    unaff_RBP[-8] = uVar16;
                    unaff_RBP[-7] = piVar14;
                    *piVar14 = (int64_t)puVar3;
                }
            } else {
                LOCK();
                puVar6 = (uint8_t *)((int64_t)page + ((int64_t)uVar4 >> 3));
                uVar7 = *puVar6;
                *puVar6 = *puVar6 | '\x01' << (uVar4 & 7);
                UNLOCK();
                if ((uVar7 >> (uVar4 & 7) & 1) != 0) goto code_r0xffff87ff812add7e;
code_r0xffff87ff812adc29:
                *(uint32_t *)(unaff_RBP + -0xb) = *(uint32_t *)(unaff_RBP + -0xb) | 0x12;
            }
            unaff_RBP[-0x15] = 0xffff87ff812adc36;
            puVar18 = puVar19;
            func_0xffff87ff81d12a00();
            unaff_RBP[-0x15] = 0xffff87ff812adc3c;
            func_0xffff87ff81d00af0();
            if (iVar12 == 2) {
                LOCK();
                puVar6 = (uint8_t *)((int64_t)page + 0x34);
                *(int32_t *)puVar6 = *(int32_t *)puVar6 + -1;
                UNLOCK();
                if (*(int32_t *)puVar6 == 0) {
                    unaff_RBP[-0x15] = 0xffff87ff812ade27;
                    puVar18 = page;
                    sym.__folio_put();
                }
            }
            puVar10 = *(uint64_t **)(in_GS_OFFSET + -0x77fffffce080);
            LOCK();
            *(undefined4 *)(puVar10 + 3) = 2;
            UNLOCK();
            uVar9 = *(uint32_t *)(unaff_RBP + -0xb);
            if ((uVar9 & 2) == 0) {
                iVar17 = 0;
                do {
                    if ((iVar17 != 0) &&
                       ((((*puVar10 & 0x20000) != 0 || ((*puVar10 & 4) != 0)) &&
                        ((*(uint8_t *)((int64_t)puVar10 + 0x7e9) & 1) != 0)))) goto code_r0xffff87ff812add3e;
                    unaff_RBP[-0x10] = puVar10;
                    *(int32_t *)(unaff_RBP + -0x11) = iVar17;
                    unaff_RBP[-0x15] = 0xffff87ff812adc7c;
                    func_0xffff87ff81d0c2c0();
                    iVar13 = *(int64_t *)(in_GS_OFFSET + -0x77fffffce080);
                    LOCK();
                    *(undefined4 *)(iVar13 + 0x18) = 2;
                    UNLOCK();
                    uVar9 = *(uint32_t *)(unaff_RBP + -0xb);
                    iVar17 = *(int32_t *)(unaff_RBP + -0x11);
                    puVar10 = (uint64_t *)unaff_RBP[-0x10];
                } while ((uVar9 & 2) == 0);
            }
            if ((uVar9 & 0x10) != 0 || iVar12 != 0) {
code_r0xffff87ff812add3e:
                unaff_RBP[-0x15] = 0xffff87ff812add4b;
                uVar9 = func_0xffff87ff81139850(puVar19, unaff_RBP + -0xb);
                if (*(char *)((int64_t)unaff_RBP + -0x91) != '\0') goto code_r0xffff87ff812ade2e;
                goto code_r0xffff87ff812add56;
            }
            *(char *)(uVar15 + 0x49f02404) = *(char *)(uVar15 + 0x49f02404) + (char)iVar13;
            puVar6 = (uint8_t *)((int64_t)puVar18 + ((int64_t)(int32_t)(uint32_t)puVar10 >> 3));
            uVar9 = (uint32_t)puVar10 & 7;
            uVar7 = *puVar6;
            *puVar6 = *puVar6 | '\x01' << uVar9;
            if ((uVar7 >> uVar9 & 1) == 0) goto code_r0xffff87ff812adcb2;
code_r0xffff87ff812adcff:
            *(int32_t *)(unaff_RBP + -0x13) = *(int32_t *)(unaff_RBP + -0x13) + -1;
            *(uint32_t *)(unaff_RBP + -0xb) = (*(int32_t *)(unaff_RBP + -0x13) >> 0x1f & 8U) + 1;
        } while( true );
    }
    if ((*(uint8_t *)(piVar14 + 6) & 2) == 0) {
        piVar14 = (int64_t *)piVar14[7];
        pcVar1 = (char *)*piVar14;
        do {
            in_RCX = pcVar1;
            if (in_RCX == (char *)0x0) break;
            LOCK();
            pcVar11 = (char *)*piVar14;
            bVar20 = in_RCX == pcVar11;
            if (bVar20) {
                *piVar14 = (int64_t)(in_RCX + 1);
                pcVar11 = in_RCX;
            }
            UNLOCK();
            pcVar1 = pcVar11;
        } while (!bVar20);
        if (in_RCX != (char *)0x0) goto code_r0xffff87ff81360676;
    }
    // WARNING: Does not return
    pcVar5 = (code *)invalidInstructionException();
    (*pcVar5)();
code_r0xffff87ff812adcb2:
    *(uint32_t *)(unaff_RBP + -0xb) = *(uint32_t *)(unaff_RBP + -0xb) | 0x10;
    unaff_RBP[-0x15] = 0xffff87ff812adcc4;
    func_0xffff87ff81139850(puVar19, unaff_RBP + -0xb);
    if (*(char *)((int64_t)unaff_RBP + -0x91) == '\0') {
        uVar9 = *(uint32_t *)(unaff_RBP + -0xb);
    } else {
code_r0xffff87ff812ade2e:
        puVar19 = unaff_RBP + -0xe;
        unaff_RBP[-0x15] = 0xffff87ff812ade38;
        uVar9 = sym.psi_memstall_leave();
code_r0xffff87ff812add56:
        cVar8 = (char)uVar9;
        *(char *)(unaff_RBP + -0xb) = *(char *)(unaff_RBP + -0xb) + cVar8;
        if (iVar12 != 0) {
            uVar9 = uVar9 & 2;
            goto joined_r0xffff87ff812add64;
        }
    }
    cVar8 = (char)uVar9;
    uVar9 = uVar9 & 0x10;
joined_r0xffff87ff812add64:
    if (uVar9 == 0) {
        cVar8 = -4;
    } else {
        cVar8 = cVar8 * '\x02';
    }
    if (unaff_RBP[-6] != *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
        unaff_RBP[-0x15] = 0xffff87ff812ade87;
        auVar21 = sym.__stack_chk_fail();
        pcVar11 = auVar21._0_8_;
        cVar8 = auVar21[0];
        *auVar21._8_8_ = *auVar21._8_8_ + cVar8;
        *pcVar11 = *pcVar11 + cVar8;
        *pcVar11 = *pcVar11 + cVar8;
        *(int32_t *)puVar19 = auVar21._0_4_;
    // WARNING: Bad instruction - Truncating control flow here
        halt_baddata();
    }
    *(char *)(uVar15 + 0x5d5b78c4) = *(char *)(uVar15 + 0x5d5b78c4) + cVar8;
    return;
}

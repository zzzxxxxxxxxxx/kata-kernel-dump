
int64_t fcn.ffffffffc0201026(int64_t arg1)
{
    int64_t *piVar1;
    int32_t *piVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t in_GS_OFFSET;
    
    iVar3 = *(int64_t *)0xffffffffc0204270 + -0x48;
    iVar4 = iVar3;
    if (*(int64_t *)0xffffffffc0204270 != -0x3fdfbd90) {
        do {
            if (*(uint64_t *)(iVar4 + 0x78) ==
                (*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff)) {
                if (*(int64_t *)(iVar4 + 0x68) != 0) {
                    return *(int64_t *)(iVar4 + 0x68);
                }
                break;
            }
            piVar1 = (int64_t *)(iVar4 + 0x48);
            iVar4 = *piVar1 + -0x48;
        } while (*piVar1 != -0x3fdfbd90);
        do {
            if (*(uint64_t *)(iVar3 + 0x78) == (arg1 & 0xffffffffffffU)) {
                iVar3 = *(int64_t *)(iVar3 + 0x68);
                *(int64_t *)(iVar4 + 0x68) = iVar3;
                LOCK();
                piVar2 = (int32_t *)(iVar3 + 4);
                *piVar2 = *piVar2 + 1;
                UNLOCK();
                return *(int64_t *)(iVar4 + 0x68);
            }
            piVar1 = (int64_t *)(iVar3 + 0x48);
            iVar3 = *piVar1 + -0x48;
        } while (*piVar1 != -0x3fdfbd90);
    }
    return 0;
}


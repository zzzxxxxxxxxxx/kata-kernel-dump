### free_zone_device_page @ 0xffff87ff81360af0

void free_zone_device_page(void *page)
{
    int64_t *piVar1;
    int64_t iVar2;
    code *pcVar3;
    void *pvVar4;
    int64_t in_GS_OFFSET;
    
    piVar1 = *(int64_t **)(*(int64_t *)((int64_t)page + 8) + 0x70);
    if ((piVar1 != (int64_t *)0x0) && (*piVar1 != 0)) {
        pvVar4 = page;
        if ((*(uint64_t *)((int64_t)page + 8) & 1) != 0) {
            pvVar4 = (void *)(*(uint64_t *)((int64_t)page + 8) - 1);
        }
        func_0xffff87ff8134fec0(pvVar4);
        pvVar4 = page;
        if ((*(uint64_t *)((int64_t)page + 8) & 1) != 0) {
            pvVar4 = (void *)(*(uint64_t *)((int64_t)page + 8) - 1);
        }
        if ((*(uint8_t *)((int64_t)pvVar4 + 0x18) & 1) != 0) {
            *(uint64_t *)page = *(uint64_t *)page & 0xfffffffffffdffff;
        }
        *(undefined8 *)((int64_t)page + 0x18) = 0;
        (*(code *)**(undefined8 **)(*(int64_t *)((int64_t)page + 8) + 0x70))(page);
        iVar2 = *(int64_t *)((int64_t)page + 8);
        if (*(int32_t *)(iVar2 + 0x60) - 1U < 2) {
            if (iVar2 != 0) {
                if ((*(uint64_t *)(iVar2 + 0x30) & 3) == 0) {
                    piVar1 = (int64_t *)(in_GS_OFFSET + *(uint64_t *)(iVar2 + 0x30));
                    *piVar1 = *piVar1 + -1;
                } else {
                    piVar1 = *(int64_t **)(iVar2 + 0x38);
                    LOCK();
                    *piVar1 = *piVar1 + -1;
                    UNLOCK();
                    if (*piVar1 == 0) {
                        (**(code **)(*(int64_t *)(iVar2 + 0x38) + 8))(iVar2 + 0x30);
                    }
                }
                return;
            }
        } else {
            *(undefined4 *)((int64_t)page + 0x34) = 1;
        }
        return;
    }
    // WARNING: Does not return
    pcVar3 = (code *)invalidInstructionException();
    (*pcVar3)();
}

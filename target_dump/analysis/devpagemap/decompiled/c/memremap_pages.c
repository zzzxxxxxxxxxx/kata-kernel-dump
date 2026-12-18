### memremap_pages @ 0xffff87ff8135fff0

// WARNING: Control flow encountered bad instruction data
// WARNING: Instruction at (ram,0xffff87ff81360088) overlaps instruction at (ram,0xffff87ff81360083)
// 
// WARNING: This function may have set the stack pointer
// WARNING: Removing unreachable block (ram,0xffff87ff813600e5)
// WARNING: Removing unreachable block (ram,0xffff87ff8136010b)
// WARNING: Removing unreachable block (ram,0xffff87ff81360114)
// WARNING: Removing unreachable block (ram,0xffff87ff813601ab)
// WARNING: Removing unreachable block (ram,0xffff87ff81360567)
// WARNING: Removing unreachable block (ram,0xffff87ff813601c4)
// WARNING: Removing unreachable block (ram,0xffff87ff81360580)
// WARNING: Removing unreachable block (ram,0xffff87ff813601dd)
// WARNING: Removing unreachable block (ram,0xffff87ff813604ce)
// WARNING: Removing unreachable block (ram,0xffff87ff813605a6)
// WARNING: Removing unreachable block (ram,0xffff87ff813605d6)
// WARNING: Removing unreachable block (ram,0xffff87ff813605da)
// WARNING: Removing unreachable block (ram,0xffff87ff813604db)
// WARNING: Removing unreachable block (ram,0xffff87ff81360201)
// WARNING: Removing unreachable block (ram,0xffff87ff8136022e)
// WARNING: Removing unreachable block (ram,0xffff87ff8136023a)
// WARNING: Removing unreachable block (ram,0xffff87ff81360245)
// WARNING: Removing unreachable block (ram,0xffff87ff8136024f)
// WARNING: Removing unreachable block (ram,0xffff87ff813602c3)
// WARNING: Removing unreachable block (ram,0xffff87ff813603c9)
// WARNING: Removing unreachable block (ram,0xffff87ff813602e8)
// WARNING: Removing unreachable block (ram,0xffff87ff8136040d)
// WARNING: Removing unreachable block (ram,0xffff87ff81360306)
// WARNING: Removing unreachable block (ram,0xffff87ff81360316)
// WARNING: Removing unreachable block (ram,0xffff87ff8136031f)
// WARNING: Removing unreachable block (ram,0xffff87ff8136042a)
// WARNING: Removing unreachable block (ram,0xffff87ff81360442)
// WARNING: Removing unreachable block (ram,0xffff87ff81360448)
// WARNING: Removing unreachable block (ram,0xffff87ff8136044d)
// WARNING: Removing unreachable block (ram,0xffff87ff81360458)
// WARNING: Removing unreachable block (ram,0xffff87ff81360599)
// WARNING: Removing unreachable block (ram,0xffff87ff8136046f)
// WARNING: Removing unreachable block (ram,0xffff87ff8136039e)
// WARNING: Removing unreachable block (ram,0xffff87ff81360406)
// WARNING: Removing unreachable block (ram,0xffff87ff813603cf)
// WARNING: Removing unreachable block (ram,0xffff87ff8136027a)
// WARNING: Removing unreachable block (ram,0xeec1480c)
// WARNING: Removing unreachable block (ram,0xffff87ff813604e6)
// WARNING: Removing unreachable block (ram,0xffff87ff8136011c)
// WARNING: Removing unreachable block (ram,0xffff87ff8136054d)
// WARNING: Removing unreachable block (ram,0xffff87ff81360129)
// WARNING: Removing unreachable block (ram,0xffff87ff8136012f)
// WARNING: Removing unreachable block (ram,0xffff87ff81360478)
// WARNING: [rz-ghidra] Detected overlap for variable var_60h
// WARNING: [rz-ghidra] Detected overlap for variable var_58h

uint64_t memremap_pages(void *pgmap, int nid)
{
    uint32_t uVar1;
    int32_t iVar2;
    uint64_t uVar3;
    char in_CL;
    int64_t in_RDX;
    int64_t extraout_RDX;
    char cVar4;
    void *unaff_RBX;
    undefined4 in_RSI;
    code *pcVar5;
    undefined4 *puVar6;
    int64_t var_68h;
    int64_t var_5ch;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    pcVar5 = (code *)CONCAT44(in_RSI, nid);
    if (*(int32_t *)((int64_t)pgmap + 0x80) == 0) {
        if (*(char *)0xffff87ff82b35ff3 == '\0') {
            *(undefined *)0xffff87ff82b35ff3 = 1;
            sym.__warn_printk(0xffff87ff821f5600);
    // WARNING: Does not return
            pcVar5 = (code *)invalidInstructionException();
            (*pcVar5)();
        }
        uVar3 = 0xffffffffffffffea;
        puVar6 = pgmap;
    } else {
        uVar1 = *(uint32_t *)((int64_t)pgmap + 0x60);
        cVar4 = (char)((uint64_t)pgmap >> 8);
        if (uVar1 == 3) {
            sym.cc_mkdec((_obj.sme_me_mask | 0x8000000000000163) & _obj.__default_kernel_pte_mask);
        } else {
            *(char *)((uint64_t)uVar1 + 0x100) =
                 *(char *)((uint64_t)uVar1 + 0x100) + (char)*(int32_t *)((int64_t)pgmap + 0x80);
            if (uVar1 != 4) {
                if (uVar1 != 5) {
                    sym.__warn_printk(0xffff87ff821f5645);
    // WARNING: Does not return
                    pcVar5 = (code *)invalidInstructionException();
                    (*pcVar5)();
                }
                obj.boot_cpu_data = (code)((char)obj.boot_cpu_data + cVar4);
                LOCK();
                *(int32_t *)((int64_t)pgmap + -0x38fffffc) = (int32_t)pgmap;
                UNLOCK();
    // WARNING: Bad instruction - Truncating control flow here
                halt_baddata();
            }
        }
        *(undefined4 *)((int64_t)pgmap + 0x40) = 0;
        sym.__init_swait_queue_head((int64_t)pgmap + 0x48, 0xffff87ff821c015a, 0xffff87ff83605ca0);
        puVar6 = (undefined4 *)((int64_t)pgmap + 0x30);
        in_CL = -0x40;
        pcVar5 = sym.dev_pagemap_percpu_release;
        iVar2 = sym.percpu_ref_init(puVar6, sym.dev_pagemap_percpu_release, 0);
        uVar3 = (uint64_t)iVar2;
        in_RDX = extraout_RDX;
        unaff_RBX = pgmap;
        if (iVar2 == 0) {
            *(char *)((int64_t)pgmap + 0x60) = *(char *)((int64_t)pgmap + 0x60) + cVar4;
            in_CL = in_CL + (char)*puVar6;
            uVar3 = _obj.page_offset_base + *(int64_t *)((int64_t)pgmap + 0x88);
        }
    }
    *(char *)((int64_t)unaff_RBX + 0x65302454) = *(char *)((int64_t)unaff_RBX + 0x65302454) + in_CL;
    if (in_RDX != *(int64_t *)0xffff880000020b70) {
        sym.__stack_chk_fail();
        uVar3 = sym.memremap_pages(pcVar5, puVar6[0xa0]);
        if ((uVar3 < 0xfffffffffffff001) &&
           (iVar2 = sym.__devm_add_action(puVar6, sym.devm_memremap_pages_release, pcVar5, 0xffff87ff821f565c),
           iVar2 != 0)) {
            uVar3 = (uint64_t)iVar2;
            sym.memunmap_pages(pcVar5);
        }
        return uVar3;
    }
    *(char *)((int64_t)unaff_RBX + 0x5d5b38c4) = *(char *)((int64_t)unaff_RBX + 0x5d5b38c4) + (char)uVar3;
    return uVar3;
}

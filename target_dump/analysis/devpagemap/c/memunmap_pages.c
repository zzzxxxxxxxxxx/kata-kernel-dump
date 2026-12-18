### memunmap_pages @ 0xffff87ff8135fd40

// WARNING: Control flow encountered bad instruction data

void memunmap_pages(void *pgmap)
{
    uint8_t *puVar1;
    uint8_t uVar2;
    char cVar3;
    undefined8 uVar4;
    char in_CL;
    char in_CH;
    int32_t *in_R8;
    int64_t var_7070f02eh;
    char *pcVar5;
    
    sym.percpu_ref_kill_and_confirm((int64_t)pgmap + 0x30, 0);
    if ((1 < *(int32_t *)((int64_t)pgmap + 0x60) - 1U) &&
       (cVar3 = (char)*(undefined4 *)((int64_t)pgmap + 0x80),
       (char)(cVar3 * '\x02') != '\0' && SCARRY1(cVar3, cVar3) == (char)(cVar3 * '\x02') < '\0')) {
        *(char *)0xffffffffc14801c0 = *(char *)0xffffffffc14801c0 + (char)*(undefined8 *)((int64_t)pgmap + 0x90);
    // WARNING: Bad instruction - Truncating control flow here
        halt_baddata();
    }
    uVar4 = sym.wait_for_completion((int64_t)pgmap + 0x40);
    *(char *)0x2a5e9525 = *(char *)0x2a5e9525 + in_CL;
    cVar3 = (char)uVar4 + *(char *)0xffffffff8f8f0fd2;
    pcVar5 = (char *)CONCAT71((unkint7)((uint64_t)uVar4 >> 8), cVar3);
    *pcVar5 = *pcVar5 + cVar3;
    *in_R8 = *in_R8 + (int32_t)pcVar5;
    puVar1 = (uint8_t *)(pcVar5 + -0x75);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + in_CL + in_CH;
    *(uint32_t *)(pcVar5 + 0x31000000) =
         *(int32_t *)(pcVar5 + 0x31000000) + -0x2e + (uint32_t)CARRY1(uVar2, in_CL + in_CH);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

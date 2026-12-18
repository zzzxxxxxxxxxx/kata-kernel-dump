### devm_memremap_pages @ 0xffff87ff81360600

uint64_t devm_memremap_pages(void *dev, void *pgmap)
{
    int32_t iVar1;
    uint64_t uVar2;
    
    uVar2 = sym.memremap_pages(pgmap, *(undefined4 *)((int64_t)dev + 0x280));
    if (uVar2 < 0xfffffffffffff001) {
        iVar1 = sym.__devm_add_action(dev, sym.devm_memremap_pages_release, pgmap, 0xffff87ff821f565c);
        if (iVar1 != 0) {
            uVar2 = (uint64_t)iVar1;
            sym.memunmap_pages(pgmap);
        }
    }
    return uVar2;
}

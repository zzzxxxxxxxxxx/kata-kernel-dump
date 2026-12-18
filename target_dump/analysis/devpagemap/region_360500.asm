  ────────< 0xffff87ff81360500      jmp   0xffff87ff6b3bcb05
  ╎╎╎╎╎╎╎   0xffff87ff81360505      pop   rdx
  ────────< 0xffff87ff81360506      jnl   0xffff87ff81360509
  ╎╎╎╎╎╎╎   0xffff87ff81360508      add   eax, ebp
  ╎╎╎╎╎╎╎   0xffff87ff8136050a      add   ch, bl
  ╎╎╎╎╎╎╎   0xffff87ff8136050c      xlat
  ╎╎╎╎╎╎╎   0xffff87ff8136050d      dec   dword [rdi]
  ╎╎╎╎╎╎╎   0xffff87ff8136050f      or    ebp, ebx
  ╎╎╎╎╎╎╎   0xffff87ff81360511      mov   al, 0x48                     ; 'H' ; 72
  ╎╎╎╎╎╎╎   0xffff87ff81360513      lea   edi, qword [0xffff87ff83605c90]
  ╎╎╎╎╎╎╎   0xffff87ff81360519      call  0xffff87ff812a9d10
  ╎╎╎╎╎└──< 0xffff87ff8136051e      jmp   0xffff87ff813600d3
  ╎╎╎╎╎ ╎   0xffff87ff81360523      mov   edi, 0x02
  ╎╎╎╎╎ ╎   0xffff87ff81360528      add   byte [rbx-0x06], ah
  ╎╎╎╎╎ ╎   0xffff87ff8136052b      sar   bh, 0x01
  ╎╎╎╎╎ ╎   0xffff87ff8136052d      or    rbp, rax
  ╎╎╎╎╎ ╎   0xffff87ff81360530      mov   qword [rsp+0x20], rbp
  ╎╎╎╎╎ └─< 0xffff87ff81360535      jmp   0xffff87ff81360088
  ╎╎╎╎╎     0xffff87ff8136053a      lea   rdi, qword [0xffff87ff821f561c]
  ╎╎╎╎╎     0xffff87ff81360541      call  0xffff87ff810df010
  ╎╎╎╎╎     0xffff87ff81360546      ud2
  └───────< 0xffff87ff81360548      jmp   0xffff87ff813604c2
   ╎╎╎╎     0xffff87ff8136054d      lea   rdi, qword [0xffff87ff821f5570]
   ╎╎╎╎     0xffff87ff81360554      mov   byte [0xffff87ff82b35ff5], 0x01
   ╎╎╎╎     0xffff87ff8136055b      call  0xffff87ff810df010
   ╎╎╎╎     0xffff87ff81360560      ud2
   ╎╎╎└───< 0xffff87ff81360562      jmp   0xffff87ff81360129
   ╎╎╎      0xffff87ff81360567      lea   rdi, qword [0xffff87ff821f55a0]
   ╎╎╎      0xffff87ff8136056e      call  0xffff87ff810df010
   ╎╎╎      0xffff87ff81360573      ud2
   ╎╎╎      0xffff87ff81360575      mov   r14d, 0xfffffff4             ; 4294967284
   ╎└─────< 0xffff87ff8136057b      jmp   0xffff87ff8136012f
   ╎ ╎      0xffff87ff81360580      lea   rdi, qword [0xffff87ff821f55a0]
   ╎ ╎      0xffff87ff81360587      call  0xffff87ff810df010
   ╎ ╎      0xffff87ff8136058c      ud2
   ╎ ╎      0xffff87ff8136058e      mov   r14d, 0xfffffff4             ; 4294967284
   ╎ └────< 0xffff87ff81360594      jmp   0xffff87ff8136012f
   ╎        0xffff87ff81360599      mov   rdx, qword [rbx+0x38]
   ╎        0xffff87ff8136059d      lock  add qword [rdx], rax
   └──────< 0xffff87ff813605a1      jmp   0xffff87ff8136039e
            0xffff87ff813605a6      movsxd rdx, ebp
            0xffff87ff813605a9      lea   rsi, qword [0xffff87ff821b0d3d]
            0xffff87ff813605b0      lea   rdi, qword [0xffff87ff821f55c8]
            0xffff87ff813605b7      mov   byte [0xffff87ff82b35ff4], 0x01
            0xffff87ff813605be      shl   rdx, 0x04
            0xffff87ff813605c2      add   rdx, rbx
            0xffff87ff813605c5      cmp   eax, 0x02                    ; 2
            0xffff87ff813605c8      lea   rax, qword [0xffff87ff821f55fa]
            0xffff87ff813605cf      mov   rcx, qword [rdx+0x90]
            0xffff87ff813605d6      cmovz rsi, rax
            0xffff87ff813605da      mov   rdx, qword [rdx+0x88]
            0xffff87ff813605e1      call  0xffff87ff810df010
            0xffff87ff813605e6      ud2
  ────────< 0xffff87ff813605e8      jmp   0xffff87ff813604db
            0xffff87ff813605ed      call  0xffff87ff81d051b0
            0xffff87ff813605f2      nop   word [rax+rax*1], ax
            0xffff87ff813605fd      nop   dword [rax], eax
            0xffff87ff81360600      nop   dword [rax+rax*1], eax
            0xffff87ff81360605      add   byte [rcx+0x54], al
            0xffff87ff81360608      mov   r12, rdi
            0xffff87ff8136060b      push  rbp
            0xffff87ff8136060c      mov   rbp, rsi
            0xffff87ff8136060f      push  rbx
            0xffff87ff81360610      mov   esi, dword [rdi+0x280]
            0xffff87ff81360616      mov   rdi, rbp
            0xffff87ff81360619      call  0xffff87ff8135fff0
            0xffff87ff8136061e      mov   rbx, rax
            0xffff87ff81360621      cmp   rax, 0xfffffffffffff000
            0xffff87ff81360627      jnbe  0xffff87ff81360654
            0xffff87ff81360629      mov   rdi, r12
            0xffff87ff8136062c      lea   rcx, qword [0xffff87ff821f565c]
            0xffff87ff81360633      mov   rdx, rbp
            0xffff87ff81360636      lea   rsi, qword [0xffff87ff8135ffe0]
            0xffff87ff8136063d      call  0xffff87ff818409f0
            0xffff87ff81360642      mov   r12d, eax
            0xffff87ff81360645      test  eax, eax
            0xffff87ff81360647      jz    0xffff87ff81360654
            0xffff87ff81360649      mov   rdi, rbp
            0xffff87ff8136064c      movsxd rbx, r12d
            0xffff87ff8136064f      call  0xffff87ff8135fd40
            0xffff87ff81360654      mov   rax, rbx
            0xffff87ff81360657      pop   rbx
            0xffff87ff81360658      pop   rbp
            0xffff87ff81360659      pop   r12
            0xffff87ff8136065b      ret
            0xffff87ff8136065c      nop   dword [rax], eax
            0xffff87ff81360660      nop   dword [rax+rax*1], eax
            0xffff87ff81360665      add   byte [rax-0x75], cl
            0xffff87ff81360668      push  rdi
            0xffff87ff81360669      or    byte [rax-0x75], cl
            0xffff87ff8136066c      xor   byte [rax+0x65427503], bpl
            0xffff87ff81360673      inc   qword [rax]
            0xffff87ff81360676      mov   dword [rdi+0x34], 0x01
            0xffff87ff8136067d      add   byte [rbx+0x1a80847], cl
            0xffff87ff81360683      jnz   0xffff87ff813606ef
            0xffff87ff81360685      nop
            0xffff87ff81360687      lock  bts qword [rdi], 0x00
            0xffff87ff8136068d      jb    0xffff87ff813606af
            0xffff87ff8136068f      ret
            0xffff87ff81360690      test  edi, 0xfff
            0xffff87ff81360696      jnz   0xffff87ff81360687
            0xffff87ff81360698      mov   rax, qword [rdi]
            0xffff87ff8136069b      test  al, 0x40                     ; 64
            0xffff87ff8136069d      jz    0xffff87ff81360687
            0xffff87ff8136069f      mov   rax, qword [rdi+0x48]
            0xffff87ff813606a3      lea   rdx, qword [rax-0x01]
            0xffff87ff813606a7      test  al, 0x01                     ; 1
            0xffff87ff813606a9      cmovnz rdi, rdx
            0xffff87ff813606ad      jmp   0xffff87ff81360687
            0xffff87ff813606af      jmp   0xffff87ff812ae020
            0xffff87ff813606b4      test  byte [rdx+0x30], 0x02
            0xffff87ff813606b8      jnz   0xffff87ff813606f5
            0xffff87ff813606ba      mov   rdx, qword [rdx+0x38]
            0xffff87ff813606be      mov   rcx, qword [rdx]
            0xffff87ff813606c1      test  rcx, rcx
            0xffff87ff813606c4      jz    0xffff87ff813606d9
            0xffff87ff813606c6      lea   rsi, qword [rcx+0x01]
            0xffff87ff813606ca      mov   rax, rcx
            0xffff87ff813606cd      lock  cmpxchg qword [rdx], rsi
            0xffff87ff813606d2      jz    0xffff87ff813606d9
            0xffff87ff813606d4      mov   rcx, rax
            0xffff87ff813606d7      jmp   0xffff87ff813606c1
            0xffff87ff813606d9      test  rcx, rcx
            0xffff87ff813606dc      jnz   0xffff87ff81360676
            0xffff87ff813606de      ud2
            0xffff87ff813606e0      mov   dword [rdi+0x34], 0x01
            0xffff87ff813606e7      mov   rax, qword [rdi+0x08]
            0xffff87ff813606eb      test  al, 0x01                     ; 1
            0xffff87ff813606ed      jz    0xffff87ff81360685
            0xffff87ff813606ef      lea   rdi, qword [rax-0x01]
            0xffff87ff813606f3      jmp   0xffff87ff81360687
            0xffff87ff813606f5      jmp   0xffff87ff813606de
            0xffff87ff813606f7      nop   word [rax+rax*1], ax
            0xffff87ff81360700      nop   dword [rax+rax*1], eax
            0xffff87ff81360705      nop
            0xffff87ff81360706      mov   rdx, rdi
            0xffff87ff81360709      push  rbp
            0xffff87ff8136070a      mov   rbp, rdi
            0xffff87ff8136070d      push  rbx
            0xffff87ff8136070e      shl   rdx, 0x0c
            0xffff87ff81360712      test  rsi, rsi
            0xffff87ff81360715      jz    0xffff87ff81360741
            0xffff87ff81360717      mov   rax, rsi
            0xffff87ff8136071a      cmp   rdx, qword [rsi+0x88]
            0xffff87ff81360721      add   byte [0xffff87ff11cc406f], cl
            0xffff87ff81360727      add   byte [rax], al
            0xffff87ff81360729      add   byte [rax], al
            0xffff87ff8136072b      and   ecx, 0x00
            0xffff87ff8136072e      add   byte [rax], al
            0xffff87ff81360730      mov   rdx, qword [rax+0x30]
            0xffff87ff81360734      test  dl, 0x03                     ; 3
            0xffff87ff81360737      jnz   0xffff87ff8136089e
            0xffff87ff8136073d      dec   qword gs:[rdx]
            0xffff87ff81360741      mov   rbx, 0xfffffffffffff         ; 4503599627370495
            0xffff87ff8136074b      mov   rsi, rbp
            0xffff87ff8136074e      lea   rdi, qword [0xffff87ff83605ca0]
            0xffff87ff81360755      and   rsi, rbx
            0xffff87ff81360758      call  0xffff87ff81cfbcc0
            0xffff87ff8136075d      mov   rdx, rax
            0xffff87ff81360760      test  rax, rax
            0xffff87ff81360763      jz    0xffff87ff81360897
            0xffff87ff81360769      test  byte [rax+0x64], 0x02
            0xffff87ff8136076d      jnz   0xffff87ff81360785
            0xffff87ff8136076f      mov   rax, qword [rdx+0x30]
            0xffff87ff81360773      test  al, 0x03                     ; 3
            0xffff87ff81360775      jnz   0xffff87ff813608c8
            0xffff87ff8136077b      inc   qword gs:[rax]
            0xffff87ff8136077f      mov   rax, rdx
            0xffff87ff81360782      pop   rbx
            0xffff87ff81360783      pop   rbp
            0xffff87ff81360784      ret
            0xffff87ff81360785      cmp   rbx, rbp
            0xffff87ff81360788      jb    0xffff87ff81360897
            0xffff87ff8136078e      mov   rax, rbp
            0xffff87ff81360791      shr   rax, 0x0f
            0xffff87ff81360795      cmp   rax, 0x7ffff
            0xffff87ff8136079b      jnbe  0xffff87ff81360897
            0xffff87ff813607a1      add   byte [rbx+0x2a29300d], cl
            0xffff87ff813607a7      add   cl, byte [rax-0x77]
            0xffff87ff813607aa      out   dx, al
            0xffff87ff813607ab      shr   rsi, 0x16
            0xffff87ff813607af      test  rcx, rcx
            0xffff87ff813607b2      jz    0xffff87ff81360897
            0xffff87ff813607b8      mov   rcx, qword [rcx+rsi*8]
            0xffff87ff813607bc      test  rcx, rcx
            0xffff87ff813607bf      jz    0xffff87ff81360897
            0xffff87ff813607c5      add   al, ah
            0xffff87ff813607c7      jnle  0xffff87ff81360811
            0xffff87ff813607c9      shl   eax, 0x05
            0xffff87ff813607cc      add   rcx, rax
            0xffff87ff813607cf      test  rcx, rcx
            0xffff87ff813607d2      jz    0xffff87ff81360897
            0xffff87ff813607d8      mov   rax, qword [rcx]
            0xffff87ff813607db      test  al, 0x02                     ; 2
            0xffff87ff813607dd      jz    0xffff87ff81360897
            0xffff87ff813607e3      add   byte [rax], cl
            0xffff87ff813607e5      jnz   0xffff87ff8136080c
            0xffff87ff813607e7      mov   rax, rbp
            0xffff87ff813607ea      mov   rcx, qword [rcx+0x08]
            0xffff87ff813607ee      shr   rax, 0x09
            0xffff87ff813607f2      and   eax, 0x3f                    ; 63
            0xffff87ff813607f5      test  rcx, rcx
            0xffff87ff813607f8      jz    0xffff87ff81360897
            0xffff87ff813607fe      invalid
            0xffff87ff813607ff      invalid
            0xffff87ff81360800      adc   byte [r8+0x0f], cl
            0xffff87ff81360804      mov   dword [0x8b830fc1], eax
            0xffff87ff8136080d      pop   rsi
            0xffff87ff8136080e      invalid
            0xffff87ff8136080f      invalid
            0xffff87ff81360810      push  rsi
            0xffff87ff81360812      add   dh, byte fs:[rbp+0x08]
            0xffff87ff81360817      mov   rdx, rax
            0xffff87ff8136081a      jmp   0xffff87ff8136077f
            0xffff87ff8136081f      mov   rcx, rdi
            0xffff87ff81360822      shr   rcx, 0x34
            0xffff87ff81360826      jnz   0xffff87ff81360730
            0xffff87ff8136082c      mov   rdx, rdi
            0xffff87ff8136082f      shr   rdx, 0x0f
            0xffff87ff81360833      cmp   rdx, 0x7ffff
            0xffff87ff8136083a      jnbe  0xffff87ff81360730
            0xffff87ff81360840      mov   rcx, qword [0xffff87ff836030d8]
            0xffff87ff81360847      mov   rsi, rdi
            0xffff87ff8136084a      shr   rsi, 0x16
            0xffff87ff8136084e      test  rcx, rcx
            0xffff87ff81360851      jz    0xffff87ff813608c3
            0xffff87ff81360853      mov   rcx, qword [rcx+rsi*8]
            0xffff87ff81360857      test  rcx, rcx
            0xffff87ff8136085a      jz    0xffff87ff813608c3
            0xffff87ff8136085c      and   edx, 0x7f                    ; 127
            0xffff87ff8136085f      shl   rdx, 0x05
            0xffff87ff81360863      add   rdx, rcx
            0xffff87ff81360866      test  rdx, rdx
            0xffff87ff81360869      jz    0xffff87ff813608c3
            0xffff87ff8136086b      mov   rcx, qword [rdx]
            0xffff87ff8136086e      test  cl, 0x02                     ; 2
            0xffff87ff81360871      jz    0xffff87ff813608c3
            0xffff87ff81360873      and   ecx, 0x08
            0xffff87ff81360876      jnz   0xffff87ff81360895
            0xffff87ff81360878      mov   rcx, rdi
            0xffff87ff8136087b      mov   rdx, qword [rdx+0x08]
            0xffff87ff8136087f      shr   rcx, 0x09
            0xffff87ff81360883      and   ecx, 0x3f                    ; 63
            0xffff87ff81360886      test  rdx, rdx
            0xffff87ff81360889      jz    0xffff87ff813608c3
            0xffff87ff8136088b      mov   rdx, qword [rdx+0x10]
            0xffff87ff8136088f      bt    rdx, rcx
            0xffff87ff81360893      jnb   0xffff87ff813608c3
            0xffff87ff81360895      jmp   0xffff87ff81360817
            0xffff87ff81360897      xor   edx, edx
            0xffff87ff81360899      jmp   0xffff87ff8136077f
            0xffff87ff8136089e      mov   rdx, qword [rax+0x38]
            0xffff87ff813608a2      lock  sub qword [rdx], 0x01
            0xffff87ff813608a7      jnz   0xffff87ff81360741
            0xffff87ff813608ad      lea   rdi, qword [rax+0x30]
            0xffff87ff813608b1      mov   rax, qword [rax+0x38]
            0xffff87ff813608b5      mov   rax, qword [rax+0x08]
            0xffff87ff813608b9      call  rax
            0xffff87ff813608bb      nop   dword [rax], eax
            0xffff87ff813608be      jmp   0xffff87ff81360741
            0xffff87ff813608c3      jmp   0xffff87ff81360730
            0xffff87ff813608c8      test  byte [rdx+0x30], 0x02
            0xffff87ff813608cc      jnz   0xffff87ff81360897
            0xffff87ff813608ce      mov   rcx, qword [rdx+0x38]
            0xffff87ff813608d2      mov   rax, qword [rcx]
            0xffff87ff813608d5      test  rax, rax
            0xffff87ff813608d8      jz    0xffff87ff81360897
            0xffff87ff813608da      lea   rsi, qword [rax+0x01]
            0xffff87ff813608de      lock  cmpxchg qword [rcx], rsi
            0xffff87ff813608e3      jz    0xffff87ff8136077f
            0xffff87ff813608e9      jmp   0xffff87ff813608d5
            0xffff87ff813608eb      nop   dword [rax+rax*1], eax
            0xffff87ff813608f0      nop   dword [rax+rax*1], eax
            0xffff87ff813608f5      nop
            0xffff87ff813608f6      cmp   dword [rdi+0x60], 0x03
            0xffff87ff813608fa      jz    0xffff87ff813608fd
            0xffff87ff813608fc      ret
            0xffff87ff813608fd      invalid
            0xffff87ff813608fe      invalid
            0xffff87ff813608ff      invalid
            0xffff87ff81360900      mov   word [rbx+0x2a], ss
            0xffff87ff81360903      add   ch, cl
            0xffff87ff81360905      out   0x8d, eax
            0xffff87ff81360907      hlt
            0xffff87ff81360908      dec   dword [rdi]
            0xffff87ff8136090a      invalid
            0xffff87ff8136090b      add   byte [rax], 0x00
            0xffff87ff8136090e      add   byte [rax], al
            0xffff87ff81360910      nop   dword [rax+rax*1], eax
            0xffff87ff81360915      add   byte [rbx+0x7403607f], al
            0xffff87ff8136091b      add   ebx, eax
            0xffff87ff8136091d      lea   rdi, qword [0xffff87ff83605c90]
            0xffff87ff81360924      jmp   0xffff87ff812a9d10
            0xffff87ff81360929      nop   dword [rax], eax
            0xffff87ff81360930      nop   dword [rax+rax*1], eax
            0xffff87ff81360935      add   byte [rax-0x75], cl
            0xffff87ff81360938      push  rdi
            0xffff87ff81360939      or    byte [rax-0x75], cl
            0xffff87ff8136093c      invalid
            0xffff87ff8136093d      mov   r8d, 0xcc0                   ; 3264
            0xffff87ff81360943      add   cl, cl
            0xffff87ff81360945      lea   rdi, qword [0xffff87ff83605ca0]
            0xffff87ff8136094c      shr   rdx, 0x0c
            0xffff87ff81360950      shr   rsi, 0x0c
            0xffff87ff81360954      call  0xffff87ff81cfc660
            0xffff87ff81360959      jmp   0xffff87ff81178620
            0xffff87ff8136095e      nop
            0xffff87ff81360960      nop   dword [rax+rax*1], eax
            0xffff87ff81360965      nop
            0xffff87ff81360966      mov   rsi, rdi
            0xffff87ff81360969      lea   rdi, qword [0xffff87ff83605ca0]
            0xffff87ff81360970      call  0xffff87ff81cfbcc0
            0xffff87ff81360975      test  rax, rax
            0xffff87ff81360978      setnz al
            0xffff87ff8136097b      ret
            0xffff87ff8136097c      nop   dword [rax], eax
            0xffff87ff81360980      nop   dword [rax+rax*1], eax
            0xffff87ff81360985      nop
            0xffff87ff81360986      mov   rdx, qword [rdi+0x08]
            0xffff87ff8136098a      mov   rcx, rsi
            0xffff87ff8136098d      mov   rsi, qword [rdi]
            0xffff87ff81360990      mov   r8d, 0xcc0                   ; 3264
            0xffff87ff81360996      lea   rdi, qword [0xffff87ff83605ca0]
            0xffff87ff8136099d      shr   rdx, 0x0c
            0xffff87ff813609a1      shr   rsi, 0x0c
            0xffff87ff813609a5      call  0xffff87ff81cfc660
            0xffff87ff813609aa      mov   rdx, rax
            0xffff87ff813609ad      and   edx, 0x03
            0xffff87ff813609b0      cmp   rdx, 0x02                    ; 2
            0xffff87ff813609b4      jnz   0xffff87ff813609be
            0xffff87ff813609b6      cmp   rax, 0xffffffffffffc005
            0xffff87ff813609bc      jnbe  0xffff87ff813609c1
            0xffff87ff813609be      xor   eax, eax
            0xffff87ff813609c0      ret
            0xffff87ff813609c1      sar   rax, 0x02
            0xffff87ff813609c5      ret
            0xffff87ff813609c6      nop   word [rax+rax*1], ax
            0xffff87ff813609d0      nop   dword [rax+rax*1], eax
            0xffff87ff813609d5      add   byte [rcx-0x77], cl
            0xffff87ff813609d8      stc
            0xffff87ff813609d9      mov   rdi, rsi
            0xffff87ff813609dc      test  byte [r9+0x64], 0x02
            0xffff87ff813609e1      jnz   0xffff87ff81360a24
            0xffff87ff813609e3      mov   r8d, dword [r9+0x80]
            0xffff87ff813609ea      test  r8d, r8d
            0xffff87ff813609ed      jle   0xffff87ff81360a91
            0xffff87ff813609f3      add   byte [rbp+0x8891], cl
            0xffff87ff813609f9      add   byte [rcx], dh
            0xffff87ff813609fb      leave
            0xffff87ff813609fc      mov   rax, qword [rdx]
            0xffff87ff813609ff      invalid
            0xffff87ff81360a00      shr   eax, 0x0c
            0xffff87ff81360a03      cmp   rdi, rax
            0xffff87ff81360a06      jb    0xffff87ff81360a15
            0xffff87ff81360a08      mov   rsi, qword [rdx+0x08]
            0xffff87ff81360a0c      shr   rsi, 0x0c
            0xffff87ff81360a10      cmp   rsi, rdi
            0xffff87ff81360a13      jnb   0xffff87ff81360a94
            0xffff87ff81360a15      add   ecx, 0x01
            0xffff87ff81360a18      add   rdx, 0x10                    ; 16
            0xffff87ff81360a1c      cmp   ecx, r8d
            0xffff87ff81360a1f      jnz   0xffff87ff813609fc
            0xffff87ff81360a21      xor   eax, eax
            0xffff87ff81360a23      ret
            0xffff87ff81360a24      mov   rax, rsi
            0xffff87ff81360a27      shr   rax, 0x34
            0xffff87ff81360a2b      jnz   0xffff87ff81360a91
            0xffff87ff81360a2d      mov   rax, rsi
            0xffff87ff81360a30      shr   rax, 0x0f
            0xffff87ff81360a34      cmp   rax, 0x7ffff
            0xffff87ff81360a3a      jnbe  0xffff87ff81360a91
            0xffff87ff81360a3c      mov   rdx, qword [0xffff87ff836030d8]
            0xffff87ff81360a43      mov   rcx, rsi
            0xffff87ff81360a46      shr   rcx, 0x16
            0xffff87ff81360a4a      test  rdx, rdx
            0xffff87ff81360a4d      jz    0xffff87ff81360abb
            0xffff87ff81360a4f      mov   rdx, qword [rdx+rcx*8]
            0xffff87ff81360a53      test  rdx, rdx
            0xffff87ff81360a56      jz    0xffff87ff81360abb
            0xffff87ff81360a58      and   eax, 0x7f                    ; 127
            0xffff87ff81360a5b      shl   rax, 0x05
            0xffff87ff81360a5f      add   rax, rdx
            0xffff87ff81360a62      test  rax, rax
            0xffff87ff81360a65      jz    0xffff87ff81360a91
            0xffff87ff81360a67      mov   rdx, qword [rax]
            0xffff87ff81360a6a      test  dl, 0x02                     ; 2
            0xffff87ff81360a6d      jz    0xffff87ff81360a91
            0xffff87ff81360a6f      and   edx, 0x08
            0xffff87ff81360a72      jnz   0xffff87ff81360ab6
            0xffff87ff81360a74      mov   rdx, rsi
            0xffff87ff81360a77      mov   rax, qword [rax+0x08]
            0xffff87ff81360a7b      shr   rdx, 0x09
            0xffff87ff81360a7f      and   edx, 0x3f                    ; 63
            0xffff87ff81360a82      test  rax, rax
            0xffff87ff81360a85      jz    0xffff87ff81360a91
            0xffff87ff81360a87      mov   rax, qword [rax+0x10]
            0xffff87ff81360a8b      bt    rax, rdx
            0xffff87ff81360a8f      jb    0xffff87ff81360ab6
            0xffff87ff81360a91      xor   eax, eax
            0xffff87ff81360a93      ret
            0xffff87ff81360a94      test  ecx, ecx
            0xffff87ff81360a96      jnz   0xffff87ff81360aaf
            0xffff87ff81360a98      test  byte [r9+0x64], 0x01
            0xffff87ff81360a9d      jz    0xffff87ff81360aaf
            0xffff87ff81360a9f      test  r9, r9
            0xffff87ff81360aa2      jz    0xffff87ff81360aaf
            0xffff87ff81360aa4      mov   rdx, qword [r9+0x18]
            0xffff87ff81360aa8      add   rdx, qword [r9+0x10]
            0xffff87ff81360aac      add   rax, rdx
            0xffff87ff81360aaf      cmp   rdi, rax
            0xffff87ff81360ab2      setnb al
            0xffff87ff81360ab5      ret
            0xffff87ff81360ab6      jmp   0xffff87ff813609e3
            0xffff87ff81360abb      jmp   0xffff87ff81360a91
            0xffff87ff81360abd      nop   dword [rax], eax
            0xffff87ff81360ac0      nop   dword [rax+rax*1], eax
            0xffff87ff81360ac5      nop
            0xffff87ff81360ac6      xor   eax, eax
            0xffff87ff81360ac8      test  rdi, rdi
            0xffff87ff81360acb      jz    0xffff87ff81360ad5
            0xffff87ff81360acd      mov   rax, qword [rdi+0x18]
            0xffff87ff81360ad1      add   rax, qword [rdi+0x10]
            0xffff87ff81360ad5      ret
            0xffff87ff81360ad6      nop   word [rax+rax*1], ax
            0xffff87ff81360ae0      nop   dword [rax+rax*1], eax
            0xffff87ff81360ae5      add   byte [rax+0x29], cl
            0xffff87ff81360ae8      jnbe  0xffff87ff81360b12
            0xffff87ff81360aea      ret
            0xffff87ff81360aeb      nop   dword [rax+rax*1], eax
            0xffff87ff81360af0      add   byte [rdi], bl
            0xffff87ff81360af2      add   byte [rax], r8b
            0xffff87ff81360af5      nop
            0xffff87ff81360af6      mov   rax, qword [rdi+0x08]
            0xffff87ff81360afa      mov   rax, qword [rax+0x70]
            0xffff87ff81360afe      invalid
            0xffff87ff81360aff      invalid
            0xffff87ff81360b00      shl   byte [rbx+rsi*2+0x48], 0x83
            0xffff87ff81360b05      cmp   byte [rax], al
            0xffff87ff81360b07      jz    0xffff87ff81360b76
            0xffff87ff81360b09      push  rbx
            0xffff87ff81360b0a      mov   rbx, rdi
            0xffff87ff81360b0d      mov   rdi, qword [rdi+0x08]
            0xffff87ff81360b11      test  dil, 0x01                    ; 1
            0xffff87ff81360b15      jnz   0xffff87ff81360bde
            0xffff87ff81360b1b      add   byte [rax+0x66df8948], dl
            0xffff87ff81360b21      nop
            0xffff87ff81360b22      call  0xffff87ff8134fec0
            0xffff87ff81360b27      mov   rax, qword [rbx+0x08]
            0xffff87ff81360b2b      test  al, 0x01                     ; 1
            0xffff87ff81360b2d      jnz   0xffff87ff81360bd5
            0xffff87ff81360b33      nop
            0xffff87ff81360b35      mov   rax, rbx
            0xffff87ff81360b38      test  byte [rax+0x18], 0x01
            0xffff87ff81360b3c      jz    0xffff87ff81360b43
            0xffff87ff81360b3e      btr   qword [rbx], 0x11
            0xffff87ff81360b43      mov   rax, qword [rbx+0x08]
            0xffff87ff81360b47      mov   qword [rbx+0x18], 0x00
            0xffff87ff81360b4f      mov   rdi, rbx
            0xffff87ff81360b52      mov   rax, qword [rax+0x70]
            0xffff87ff81360b56      mov   rax, qword [rax]
            0xffff87ff81360b59      call  rax
            0xffff87ff81360b5b      nop   dword [rax], eax
            0xffff87ff81360b5e      mov   rdx, qword [rbx+0x08]
            0xffff87ff81360b62      mov   eax, dword [rdx+0x60]
            0xffff87ff81360b65      sub   eax, 0x01
            0xffff87ff81360b68      cmp   eax, 0x01                    ; 1
            0xffff87ff81360b6b      jbe   0xffff87ff81360bc2
            0xffff87ff81360b6d      mov   dword [rbx+0x34], 0x01
            0xffff87ff81360b74      add   bl, al
            0xffff87ff81360b76      ud2
            0xffff87ff81360b78      ret
            0xffff87ff81360b79      mov   rdi, rbx
            0xffff87ff81360b7c      test  ebx, 0xfff
            0xffff87ff81360b82      jnz   0xffff87ff81360b20
            0xffff87ff81360b84      mov   rax, qword [rbx]
            0xffff87ff81360b87      test  al, 0x40                     ; 64
            0xffff87ff81360b89      jz    0xffff87ff81360b20
            0xffff87ff81360b8b      mov   rax, qword [rbx+0x48]
            0xffff87ff81360b8f      lea   rdi, qword [rax-0x01]
            0xffff87ff81360b93      test  al, 0x01                     ; 1
            0xffff87ff81360b95      cmovz rdi, rbx
            0xffff87ff81360b99      jmp   0xffff87ff81360b20
            0xffff87ff81360b9b      mov   rax, rbx
            0xffff87ff81360b9e      test  ebx, 0xfff
            0xffff87ff81360ba4      add   byte [rdx-0x7cec74b8], dl
            0xffff87ff81360baa      loop  0xffff87ff81360bec
            0xffff87ff81360bac      jz    0xffff87ff81360b38
            0xffff87ff81360bae      mov   rdx, qword [rbx+0x48]
            0xffff87ff81360bb2      lea   rax, qword [rdx-0x01]
            0xffff87ff81360bb6      and   edx, 0x01
            0xffff87ff81360bb9      cmovz rax, rbx
            0xffff87ff81360bbd      jmp   0xffff87ff81360b38
            0xffff87ff81360bc2      test  rdx, rdx
            0xffff87ff81360bc5      jz    0xffff87ff81360b74
            0xffff87ff81360bc7      mov   rax, qword [rdx+0x30]
            0xffff87ff81360bcb      test  al, 0x03                     ; 3
            0xffff87ff81360bcd      jnz   0xffff87ff81360be7
            0xffff87ff81360bcf      dec   qword gs:[rax]
            0xffff87ff81360bd3      pop   rbx
            0xffff87ff81360bd4      ret
            0xffff87ff81360bd5      sub   rax, 0x01
            0xffff87ff81360bd9      jmp   0xffff87ff81360b38
            0xffff87ff81360bde      sub   rdi, 0x01
            0xffff87ff81360be2      jmp   0xffff87ff81360b20
            0xffff87ff81360be7      mov   rax, qword [rdx+0x38]
            0xffff87ff81360beb      lock  sub qword [rax], 0x01
            0xffff87ff81360bf0      jnz   0xffff87ff81360bd3
            0xffff87ff81360bf2      mov   rax, qword [rdx+0x38]
            0xffff87ff81360bf6      lea   rdi, qword [rdx+0x30]
            0xffff87ff81360bfa      mov   rax, qword [rax+0x08]
            0xffff87ff81360bfe      call  rax
            0xffff87ff81360c00      nop   dword [rax], eax
            0xffff87ff81360c03      jmp   0xffff87ff81360bd3
            0xffff87ff81360c05      int3
            0xffff87ff81360c06      int3
            0xffff87ff81360c07      int3
            0xffff87ff81360c08      int3
            0xffff87ff81360c09      int3
            0xffff87ff81360c0a      int3
            0xffff87ff81360c0b      int3
            0xffff87ff81360c0c      int3
            0xffff87ff81360c0d      int3
            0xffff87ff81360c0e      int3
            0xffff87ff81360c0f      int3
            0xffff87ff81360c10      nop   dword [rax+rax*1], eax
            0xffff87ff81360c15      nop
            0xffff87ff81360c16      jmp   0xffff87ff812dc810
            0xffff87ff81360c1b      nop   dword [rax+rax*1], eax
            0xffff87ff81360c20      nop   dword [rax+rax*1], eax
            0xffff87ff81360c25      add   byte [rax-0x7d], cl
            0xffff87ff81360c28      invalid
            0xffff87ff81360c29      adc   cl, ch
            0xffff87ff81360c2b      invalid
            0xffff87ff81360c2c      nop
            0xffff87ff81360c2d      invalid
            0xffff87ff81360c2e      call  qword [rax+0x441f0f]
            0xffff87ff81360c34      add   byte [rax+0x4820468b], dl
            0xffff87ff81360c3a      mov   ecx, edi
            0xffff87ff81360c3c      mov   rdi, rdx
            0xffff87ff81360c3f      mov   rdx, qword [rcx+0x40]
            0xffff87ff81360c43      cmp   eax, 0x02                    ; 2
            0xffff87ff81360c46      jz    0xffff87ff81360c8a
            0xffff87ff81360c48      jnbe  0xffff87ff81360c61
            0xffff87ff81360c4a      test  eax, eax
            0xffff87ff81360c4c      jz    0xffff87ff81360ca1
            0xffff87ff81360c4e      mov   rdx, qword [rdx+0x58]
            0xffff87ff81360c52      lea   rsi, qword [0xffff87ff82286ed5]
            0xffff87ff81360c59      call  0xffff87ff81400920
            0xffff87ff81360c5e      cdqe
            0xffff87ff81360c60      ret
            0xffff87ff81360c61      cmp   eax, 0x03                    ; 3
            0xffff87ff81360c64      jnz   0xffff87ff81360c79
            0xffff87ff81360c66      mov   rdx, qword [rdx+0x60]
            0xffff87ff81360c6a      lea   rsi, qword [0xffff87ff82286ed5]
            0xffff87ff81360c71      call  0xffff87ff81400920
            0xffff87ff81360c76      cdqe
            0xffff87ff81360c78      ret
            0xffff87ff81360c79      xor   edx, edx
            0xffff87ff81360c7b      lea   rsi, qword [0xffff87ff82286ed5]
            0xffff87ff81360c82      call  0xffff87ff81400920
            0xffff87ff81360c87      cdqe
            0xffff87ff81360c89      ret
            0xffff87ff81360c8a      mov   rdx, qword [rdx+0x58]
            0xffff87ff81360c8e      lea   rsi, qword [0xffff87ff82286ed5]
            0xffff87ff81360c95      shl   rdx, 0x0f
            0xffff87ff81360c99      call  0xffff87ff81400920
            0xffff87ff81360c9e      cdqe
            0xffff87ff81360ca0      ret
            0xffff87ff81360ca1      mov   rdx, qword [rdx+0x18]
            0xffff87ff81360ca5      lea   rsi, qword [0xffff87ff82286ed5]
            0xffff87ff81360cac      call  0xffff87ff81400920
            0xffff87ff81360cb1      cdqe
            0xffff87ff81360cb3      ret
            0xffff87ff81360cb4      nop   word [rax+rax*1], ax
            0xffff87ff81360cbf      nop
            0xffff87ff81360cc0      nop   dword [rax+rax*1], eax
            0xffff87ff81360cc5      nop
            0xffff87ff81360cc6      test  rdi, rdi
            0xffff87ff81360cc9      jz    0xffff87ff81360d69
            0xffff87ff81360ccf      add   byte [rbx+0x2a4fd93d], al
            0xffff87ff81360cd5      add   al, byte [rax]
            0xffff87ff81360cd7      jz    0xffff87ff81360d76
            0xffff87ff81360cdd      add   byte [rbp+rdx*2+0x48], dl
            0xffff87ff81360ce1      mov   ebp, esi
            0xffff87ff81360ce3      push  rbx
            0xffff87ff81360ce4      sub   rsp, 0x08
            0xffff87ff81360ce8      test  rsi, rsi
            0xffff87ff81360ceb      jz    0xffff87ff81360d62
            0xffff87ff81360ced      cmp   byte [rsi], 0x00
            0xffff87ff81360cf0      jz    0xffff87ff81360d62
            0xffff87ff81360cf2      mov   r12, rdi
            0xffff87ff81360cf5      mov   rdi, qword [0xffff87ff8234fba8]
            0xffff87ff81360cfc      invalid
            0xffff87ff81360cfd      invalid
            0xffff87ff81360cfe      invalid
            0xffff87ff81360cff      invalid
            0xffff87ff81360d00      add   byte [rsi+0xdc0], bh
            0xffff87ff81360d06      call  0xffff87ff812dbff0
            0xffff87ff81360d0b      mov   rbx, rax
            0xffff87ff81360d0e      test  rax, rax
            0xffff87ff81360d11      jz    0xffff87ff81360d6f
            0xffff87ff81360d13      mov   qword [rax+0x40], r12
            0xffff87ff81360d17      mov   r8, rbp
            0xffff87ff81360d1a      mov   rdx, qword [0xffff87ff83605cb0]
            0xffff87ff81360d21      lea   rcx, qword [0xffff87ff82254544]
            0xffff87ff81360d28      lea   rsi, qword [0xffff87ff822ad840]
            0xffff87ff81360d2f      mov   rdi, rax
            0xffff87ff81360d32      call  0xffff87ff81cdd290
            0xffff87ff81360d37      test  eax, eax
            0xffff87ff81360d39      jnz   0xffff87ff81360d49
            0xffff87ff81360d3b      mov   qword [r12+0x68], rbx
            0xffff87ff81360d40      add   rsp, 0x08
            0xffff87ff81360d44      pop   rbx
            0xffff87ff81360d45      pop   rbp
            0xffff87ff81360d46      pop   r12
            0xffff87ff81360d48      ret
            0xffff87ff81360d49      mov   rdi, rbx
            0xffff87ff81360d4c      mov   dword [rsp+0x04], eax
            0xffff87ff81360d50      call  0xffff87ff81cdc840
            0xffff87ff81360d55      mov   eax, dword [rsp+0x04]
            0xffff87ff81360d59      add   rsp, 0x08
            0xffff87ff81360d5d      pop   rbx
            0xffff87ff81360d5e      pop   rbp
            0xffff87ff81360d5f      pop   r12
            0xffff87ff81360d61      ret
            0xffff87ff81360d62      mov   eax, 0xffffffed              ; 4294967277
            0xffff87ff81360d67      jmp   0xffff87ff81360d40
            0xffff87ff81360d69      mov   eax, 0xffffffea              ; 4294967274
            0xffff87ff81360d6e      ret
            0xffff87ff81360d6f      mov   eax, 0xfffffff4              ; 4294967284
            0xffff87ff81360d74      jmp   0xffff87ff81360d40
            0xffff87ff81360d76      mov   eax, 0xffffffed              ; 4294967277
            0xffff87ff81360d7b      ret
            0xffff87ff81360d7c      nop   dword [rax], eax
            0xffff87ff81360d80      nop   dword [rax+rax*1], eax
            0xffff87ff81360d85      nop
            0xffff87ff81360d86      push  r15
            0xffff87ff81360d88      mov   r15, 0xffffffffffffffea
            0xffff87ff81360d8f      push  r14
            0xffff87ff81360d91      push  r13
            0xffff87ff81360d93      push  r12
            0xffff87ff81360d95      push  rbp
            0xffff87ff81360d96      push  rbx
            0xffff87ff81360d97      sub   rsp, 0x40
            0xffff87ff81360d9b      mov   rbp, qword [rdi+0x90]
            0xffff87ff81360da2      add   byte [rbx+0x88a7], cl
            0xffff87ff81360da8      add   byte [rcx+0x48042474], cl
            0xffff87ff81360dae      shr   ebp, 0x0c
            0xffff87ff81360db1      shr   r12, 0x0c
            0xffff87ff81360db5      add   rbp, 0x01
            0xffff87ff81360db9      mov   rax, qword gs:[0xffff880000020b70]
            0xffff87ff81360dc1      mov   qword [rsp+0x38], rax
            0xffff87ff81360dc6      xor   eax, eax
            0xffff87ff81360dc8      cmp   r12, rbp
            0xffff87ff81360dcb      jnb   0xffff87ff81360de0
            0xffff87ff81360dcd      mov   r13, rbp
            0xffff87ff81360dd0      sub   r13, r12
            0xffff87ff81360dd3      mov   rax, r13
            0xffff87ff81360dd6      or    rax, r12
            0xffff87ff81360dd9      test  eax, 0x1ff                   ; 511
            0xffff87ff81360dde      jz    0xffff87ff81360e05
            0xffff87ff81360de0      mov   rax, qword [rsp+0x38]
            0xffff87ff81360de5      sub   rax, qword gs:[0xffff880000020b70]
            0xffff87ff81360ded      jnz   0xffff87ff8136115f
            0xffff87ff81360df3      add   byte [rbx-0x76b3bf3c], al
            0xffff87ff81360df9      clc
            0xffff87ff81360dfa      pop   rbx
            0xffff87ff81360dfb      pop   rbp
            0xffff87ff81360dfc      pop   r12
            0xffff87ff81360dfe      pop   r13
            0xffff87ff81360e00      pop   r14
            0xffff87ff81360e02      pop   r15
            0xffff87ff81360e04      ret
            0xffff87ff81360e05      mov   rbx, rdi
            0xffff87ff81360e08      mov   rdi, qword [0xffff87ff8234fbd8]
            0xffff87ff81360e0f      mov   r14, rdx
            0xffff87ff81360e12      mov   esi, 0xdc0                   ; 3520
            0xffff87ff81360e17      mov   edx, 0x78                    ; 'x' ; 120
            0xffff87ff81360e1c      add   bh, cl
            0xffff87ff81360e1e      mov   cl, 0xf7                     ; 247
            0xffff87ff81360e20      dec   dword [rcx-0x77]
            0xffff87ff81360e23      invalid
            0xffff87ff81360e24      test  rax, rax
            0xffff87ff81360e27      jz    0xffff87ff81361164
            0xffff87ff81360e2d      add   cl, al
            0xffff87ff81360e2f      in    eax, dx
            0xffff87ff81360e30      or    dword [rax-0x77], ecx
            0xffff87ff81360e33      sbb   byte [rcx-0x73], cl
            0xffff87ff81360e36      jnle  0xffff87ff81360e70
            0xffff87ff81360e38      lea   rdx, qword [0xffff87ff83605cb0]
            0xffff87ff81360e3f      mov   qword [rax+0x08], r12
            0xffff87ff81360e43      lea   rsi, qword [0xffff87ff821f5685]
            0xffff87ff81360e4a      mov   qword [rax+0x10], rbp
            0xffff87ff81360e4e      mov   qword [rax+0x18], r13
            0xffff87ff81360e52      mov   eax, dword [rsp+0x04]
            0xffff87ff81360e56      mov   dword [r15+0x74], eax
            0xffff87ff81360e5a      call  0xffff87ff81147790
            0xffff87ff81360e5f      mov   rax, qword [r15+0x18]
            0xffff87ff81360e63      mov   esi, 0xdc0                   ; 3520
            0xffff87ff81360e68      mov   qword [r15+0x28], 0x00
            0xffff87ff81360e70      mov   qword [r15+0x30], 0x00
            0xffff87ff81360e78      lea   rdi, qword [rax+0x3f]
            0xffff87ff81360e7c      shr   rdi, 0x06
            0xffff87ff81360e80      shl   rdi, 0x03
            0xffff87ff81360e84      call  0xffff87ff812dc640
            0xffff87ff81360e89      mov   qword [r15+0x20], rax
            0xffff87ff81360e8d      test  rax, rax
            0xffff87ff81360e90      jz    0xffff87ff81361170
            0xffff87ff81360e96      add   byte [rdi+0x163], bh
            0xffff87ff81360e9c      add   byte [rax], al
            0xffff87ff81360e9e      add   byte [rax+0x313d0b48], al
            0xffff87ff81360ea4      test  byte [rcx+rax*1+0x48], ch
            0xffff87ff81360ea8      and   edi, dword [0xffff87ff82b72f70]
            0xffff87ff81360eae      mov   qword [rsp+0x20], 0x00
            0xffff87ff81360eb7      mov   qword [rsp+0x28], 0x00
            0xffff87ff81360ec0      mov   qword [rsp+0x30], 0x00
            0xffff87ff81360ec9      call  0xffff87ff81002df0
            0xffff87ff81360ece      cmp   dword [rbx+0x60], 0x03
            0xffff87ff81360ed2      mov   qword [rsp+0x28], rax
            0xffff87ff81360ed7      mov   qword [rsp+0x30], rbx
            0xffff87ff81360edc      jz    0xffff87ff81360f07
            0xffff87ff81360ede      mov   rbx, 0xffffffffffffffea
            0xffff87ff81360ee5      mov   rdi, qword [r15+0x20]
            0xffff87ff81360ee9      call  0xffff87ff812dc810
            0xffff87ff81360eee      lea   rdi, qword [r15+0x28]
            0xffff87ff81360ef2      call  0xffff87ff81cfbbb0
            0xffff87ff81360ef7      mov   rdi, r15
            0xffff87ff81360efa      mov   r15, rbx
            0xffff87ff81360efd      invalid
            0xffff87ff81360efe      invalid
            0xffff87ff81360eff      invalid
            0xffff87ff81360f00      idiv  edi
            0xffff87ff81360f02      jmp   0xffff87ff81360de0
            0xffff87ff81360f07      cmp   dword [rbx+0x80], 0x01
            0xffff87ff81360f0e      jnz   0xffff87ff81360ede
            0xffff87ff81360f10      cmp   qword [rbx+0x68], 0x00
            0xffff87ff81360f15      jnz   0xffff87ff81360ede
            0xffff87ff81360f17      test  byte [rbx+0x64], 0x01
            0xffff87ff81360f1b      jz    0xffff87ff81360f22
            0xffff87ff81360f1d      test  rbx, rbx
            0xffff87ff81360f20      jnz   0xffff87ff81360ede
            0xffff87ff81360f22      mov   rdi, qword [rbx+0x88]
            0xffff87ff81360f29      add   bh, al
            0xffff87ff81360f2b      invalid
            0xffff87ff81360f2c      call  far fword [rdi]
            0xffff87ff81360f2e      add   byte [rbp-0x53], dh
            0xffff87ff81360f31      mov   rax, qword [rbx+0x90]
            0xffff87ff81360f38      add   byte [rbp+0x29480170], cl
            0xffff87ff81360f3e      invalid
            0xffff87ff81360f3f      test  esi, 0x1fffff
            0xffff87ff81360f45      jnz   0xffff87ff81360ede
            0xffff87ff81360f47      xor   ecx, ecx
            0xffff87ff81360f49      mov   edx, 0x200                   ; 512
            0xffff87ff81360f4e      call  0xffff87ff810e77f0
            0xffff87ff81360f53      cmp   eax, 0x01                    ; 1
            0xffff87ff81360f56      jz    0xffff87ff81360f61
            0xffff87ff81360f58      mov   rbx, 0xfffffffffffffffa
            0xffff87ff81360f5f      jmp   0xffff87ff81360ee5
            0xffff87ff81360f61      mov   dword [rbx+0x40], 0x00
            0xffff87ff81360f68      lea   rdi, qword [rbx+0x48]
            0xffff87ff81360f6c      mov   rax, qword [rbx+0x88]
            0xffff87ff81360f73      lea   rdx, qword [0xffff87ff83605cb0]
            0xffff87ff81360f7a      lea   rsi, qword [0xffff87ff821c015a]
            0xffff87ff81360f81      lea   r13, qword [rbx+0x30]
            0xffff87ff81360f85      mov   r12, qword [rbx+0x90]
            0xffff87ff81360f8c      add   byte [rcx-0x17f7dbbc], cl
            0xffff87ff81360f92      sbb   ch, byte [rbx-0x23]
            0xffff87ff81360f95      push  qword [rcx]
            0xffff87ff81360f97      sar   byte [rcx+0xcc0], cl
            0xffff87ff81360f9d      mov   rdi, r13
            0xffff87ff81360fa0      lea   rsi, qword [0xffff87ff81360c20]
            0xffff87ff81360fa7      call  0xffff87ff817135d0
            0xffff87ff81360fac      test  eax, eax
            0xffff87ff81360fae      jz    0xffff87ff81360fd1
            0xffff87ff81360fb0      movsxd rbx, eax
            0xffff87ff81360fb3      cmp   rbx, 0xfffffffffffff000
            0xffff87ff81360fba      jnbe  0xffff87ff81360ee5
            0xffff87ff81360fc0      test  r14, r14
            0xffff87ff81360fc3      jz    0xffff87ff81360de0
            0xffff87ff81360fc9      mov   qword [r14], rbx
            0xffff87ff81360fcc      jmp   0xffff87ff81360de0
            0xffff87ff81360fd1      or    dword [rbx+0x64], 0x02
            0xffff87ff81360fd5      mov   rax, qword [rsp+0x08]
            0xffff87ff81360fda      mov   rdi, rbx
            0xffff87ff81360fdd      shr   rax, 0x0c
            0xffff87ff81360fe1      mov   rbp, rax
            0xffff87ff81360fe4      mov   qword [rsp+0x10], rax
            0xffff87ff81360fe9      call  0xffff87ff81360910
            0xffff87ff81360fee      mov   rdi, rbp
            0xffff87ff81360ff1      call  0xffff87ff81360960
            0xffff87ff81360ff6      test  al, al
            0xffff87ff81360ff8      jnz   0xffff87ff81361158
            0xffff87ff81360ffe      invalid
            0xffff87ff81360fff      invalid
            0xffff87ff81361000      out   0x48, eax
            0xffff87ff81361002      shr   edi, 0x0c
            0xffff87ff81361005      call  0xffff87ff81360960
            0xffff87ff8136100a      test  al, al
            0xffff87ff8136100c      jnz   0xffff87ff81361158
            0xffff87ff81361012      lea   rax, qword [rbx+0x88]
            0xffff87ff81361019      mov   rsi, rbx
            0xffff87ff8136101c      mov   rdi, rax
            0xffff87ff8136101f      mov   qword [rsp+0x18], rax
            0xffff87ff81361024      call  0xffff87ff81360980
            0xffff87ff81361029      mov   ebp, eax
            0xffff87ff8136102b      test  eax, eax
            0xffff87ff8136102d      jnz   0xffff87ff81361129
            0xffff87ff81361033      add   byte [rbx+0x9083], cl
            0xffff87ff81361039      add   byte [rax-0x75], cl
            0xffff87ff8136103c      push  rsp
            0xffff87ff8136103d      and   al, 0x10                     ; 16
            0xffff87ff8136103f      xor   ecx, ecx
            0xffff87ff81361041      xor   edi, edi
            0xffff87ff81361043      lea   rsi, qword [rsp+0x28]
            0xffff87ff81361048      lea   r8, qword [rax+0x01]
            0xffff87ff8136104c      sub   r8, qword [rbx+0x88]
            0xffff87ff81361053      add   byte [rax-0x76002e45], cl
            0xffff87ff81361059      invalid
            0xffff87ff8136105a      test  eax, eax
            0xffff87ff8136105c      jnz   0xffff87ff8136111f
            0xffff87ff81361062      mov   rax, qword [rbx+0x90]
            0xffff87ff81361069      add   byte [rcx], al
            0xffff87ff8136106b      add   byte [rax], al
            0xffff87ff8136106d      add   byte [rbp-0x16], bh
            0xffff87ff81361073      mov   rdi, qword [rbx+0x88]
            0xffff87ff8136107a      add   byte [rbp+0x29480170], cl
            0xffff87ff81361080      invalid
            0xffff87ff81361081      call  0xffff87ff8131b200
            0xffff87ff81361086      test  al, al
            0xffff87ff81361088      jz    0xffff87ff813610fc
            0xffff87ff8136108a      call  0xffff87ff8131abf0
            0xffff87ff8136108f      mov   rbp, qword [rsp+0x08]
            0xffff87ff81361094      mov   rcx, qword [0xffff87ff836030d8]
            0xffff87ff8136109b      shr   r12, 0x1b
            0xffff87ff8136109f      shr   rbp, 0x1b
            0xffff87ff813610a3      cmp   r12, rbp
            0xffff87ff813610a6      jb    0xffff87ff813611a2
            0xffff87ff813610ac      cmp   rbp, 0x7ffff
            0xffff87ff813610b3      jnbe  0xffff87ff81361199
            0xffff87ff813610b9      add   byte [rbp-0x287bf037], al
            0xffff87ff813610bf      add   byte [rax], al
            0xffff87ff813610c1      add   byte [rax], al
            0xffff87ff813610c3      mov   eax, ebp
            0xffff87ff813610c5      shr   rax, 0x07
            0xffff87ff813610c9      mov   rax, qword [rcx+rax*8]
            0xffff87ff813610cd      test  rax, rax
            0xffff87ff813610d0      jz    0xffff87ff81361199
            0xffff87ff813610d6      mov   rdx, rbp
            0xffff87ff813610d9      and   edx, 0x7f                    ; 127
            0xffff87ff813610dc      shl   rdx, 0x05
            0xffff87ff813610e0      add   rax, rdx
            0xffff87ff813610e3      jz    0xffff87ff8136117c
            0xffff87ff813610e9      add   byte [rax], al
            0xffff87ff813610eb      or    byte [rdi], cl
            0xffff87ff813610ed      test  byte [rdx-0x43000000], cl
            0xffff87ff813610f3      invalid
            0xffff87ff813610f4      invalid
            0xffff87ff813610f5      invalid
            0xffff87ff813610f6      invalid
            0xffff87ff813610f7      call  0xffff87ff8131ac10
            0xffff87ff813610fc      invalid
            0xffff87ff813610fd      invalid
            0xffff87ff813610fe      invalid
            0xffff87ff813610ff      nop
            0xffff87ff81361100      add   byte [rax], al
            0xffff87ff81361102      add   byte [rax-0x75], cl
            0xffff87ff81361105      jz    0xffff87ff8136112b
            0xffff87ff81361107      adc   byte [rcx+0x01], bh
            0xffff87ff8136110d      add   bh, bh
            0xffff87ff8136110f      lea   rdx, qword [rax+0x01]
            0xffff87ff81361113      sub   rdx, qword [rbx+0x88]
            0xffff87ff8136111a      call  0xffff87ff8107cd20
            0xffff87ff8136111f      mov   rdi, qword [rsp+0x18]
            0xffff87ff81361124      call  0xffff87ff81360930
            0xffff87ff81361129      xor   esi, esi
            0xffff87ff8136112b      mov   rdi, r13
            0xffff87ff8136112e      call  0xffff87ff81713d20
            0xffff87ff81361133      lea   rdi, qword [rbx+0x40]
            0xffff87ff81361137      call  0xffff87ff81d0d510
            0xffff87ff8136113c      mov   rdi, r13
            0xffff87ff8136113f      call  0xffff87ff81713c80
            0xffff87ff81361144      and   dword [rbx+0x64], 0xfffffffd ; [0xfffffffd:4]=-1 ; 4294967293
            0xffff87ff81361148      mov   rdi, rbx
            0xffff87ff8136114b      movsxd rbx, ebp
            0xffff87ff8136114e      call  0xffff87ff813608f0
            0xffff87ff81361153      jmp   0xffff87ff81360fb3
            0xffff87ff81361158      mov   ebp, 0xfffffff4              ; 4294967284
            0xffff87ff8136115d      jmp   0xffff87ff81361129
            0xffff87ff8136115f      call  0xffff87ff81d051b0
            0xffff87ff81361164      mov   r15, 0xfffffffffffffff4
            0xffff87ff8136116b      jmp   0xffff87ff81360de0
            0xffff87ff81361170      mov   rbx, 0xfffffffffffffff4
            0xffff87ff81361177      jmp   0xffff87ff81360eee
            0xffff87ff8136117c      add   rbp, 0x01
            0xffff87ff81361180      cmp   r12, rbp
            0xffff87ff81361183      jb    0xffff87ff813611a2
            0xffff87ff81361185      mov   rax, rbp
            0xffff87ff81361188      shr   rax, 0x07
            0xffff87ff8136118c      cmp   rbp, 0x00
            0xffff87ff81361193      jnz   0xffff87ff813610c9
            0xffff87ff81361199      add   rbp, 0x01
            0xffff87ff8136119d      jmp   0xffff87ff813610a3
            0xffff87ff813611a2      mov   rax, qword [rbx+0x90]
            0xffff87ff813611a9      mov   edi, dword [rsp+0x04]
            0xffff87ff813611ad      lea   rcx, qword [rsp+0x20]
            0xffff87ff813611b2      mov   rsi, qword [rbx+0x88]
            0xffff87ff813611b9      lea   rdx, qword [rax+0x01]
            0xffff87ff813611bd      sub   rdx, rsi
            0xffff87ff813611c0      call  0xffff87ff81072690
            0xffff87ff813611c5      mov   ebp, eax
            0xffff87ff813611c7      test  eax, eax
            0xffff87ff813611c9      jnz   0xffff87ff813610f7
            0xffff87ff813611cf      call  0xffff87ff8131ac10
            0xffff87ff813611d4      mov   rax, qword [0xffff87ff8234c5c8]
            0xffff87ff813611db      add   rax, qword [rbx+0x88]
            0xffff87ff813611e2      add   byte [rcx-0x236163d], cl
            0xffff87ff813611e8      invalid
            0xffff87ff813611e9      jmp   qword [rsi+0x0f]             ; 0xf ; 15
            0xffff87ff813611ec      invalid
            0xffff87ff813611ed      add   byte [rax], r8b
            0xffff87ff813611f0      nop   dword [rax+rax*1], eax
            0xffff87ff813611f5      add   byte [rax-0x7b], cl
            0xffff87ff813611f8      dec   dword [rdi]
            0xffff87ff813611fa      test  byte [rcx], bh
            0xffff87ff813611fc      add   al, 0x00
            0xffff87ff813611fe      invalid
            0xffff87ff813611ff      invalid
            0xffff87ff81361200      test  edx, edx
            0xffff87ff81361202      jz    0xffff87ff8136162e
            0xffff87ff81361208      add   byte [rdi+0x41], dl
            0xffff87ff8136120b      push  rsi
            0xffff87ff8136120c      push  r13
            0xffff87ff8136120e      push  r12
            0xffff87ff81361210      push  rbp
            0xffff87ff81361211      push  rbx
            0xffff87ff81361212      mov   rbx, rsi
            0xffff87ff81361215      sub   rsp, 0x38
            0xffff87ff81361219      mov   rax, qword [rdi+0x08]
            0xffff87ff8136121d      cmp   rsi, rax
            0xffff87ff81361220      jb    0xffff87ff81361614
            0xffff87ff81361226      add   rdx, rsi
            0xffff87ff81361229      jb    0xffff87ff81361614
            0xffff87ff8136122f      add   byte [rcx], bh
            0xffff87ff81361231      push  rdi
            0xffff87ff81361232      adc   byte [rdi], cl
            0xffff87ff81361234      invalid
            0xffff87ff81361235      fild  dword [rbx]
            0xffff87ff81361237      add   byte [rax], al
            0xffff87ff81361239      sub   rdx, 0x01
            0xffff87ff8136123d      sub   rbx, rax
            0xffff87ff81361240      sub   rdx, rax
            0xffff87ff81361243      shr   rbx, 0x09
            0xffff87ff81361247      shr   rdx, 0x09
            0xffff87ff8136124b      mov   r13, rdx
            0xffff87ff8136124e      mov   rcx, qword gs:[0xffff880000031f80]
            0xffff87ff81361256      cmp   rdx, rbx
            0xffff87ff81361259      jb    0xffff87ff8136156b
            0xffff87ff8136125f      add   byte [rcx+0x4918244c], cl
            0xffff87ff81361265      mov   esi, edi
            0xffff87ff81361267      mov   r15, rbx
            0xffff87ff8136126a      mov   r11, r15
            0xffff87ff8136126d      mov   rax, qword [r14+0x20]
            0xffff87ff81361271      shr   r11, 0x06
            0xffff87ff81361275      lea   rbx, qword [r11*8]
            0xffff87ff8136127d      add   rax, rbx
            0xffff87ff81361280      mov   rax, qword [rax]
            0xffff87ff81361283      mov   ebp, 0x01
            0xffff87ff81361288      add   byte [rcx-0x1a2cb707], cl
            0xffff87ff8136128e      test  rax, rbp
            0xffff87ff81361291      jnz   0xffff87ff8136145c
            0xffff87ff81361297      add   byte [rbp-0x76b3c79a], cl
            0xffff87ff8136129d      out   0xe8, eax
            0xffff87ff8136129f      insd
            0xffff87ff813612a0      fstp  dword [rdx+0x468b4900]
            0xffff87ff813612a6      and   byte [rax+0x01], cl
            0xffff87ff813612a9      fmul  dword [rax-0x75]
            0xffff87ff813612ac      add   byte [rax-0x7b], cl
            0xffff87ff813612af      invalid
            0xffff87ff813612b0      jnz   0xffff87ff81361454
            0xffff87ff813612b6      cmp   byte [r14+0x70], 0x00
            0xffff87ff813612bb      jnz   0xffff87ff81361471
            0xffff87ff813612c1      lea   rax, qword [r14+0x28]
            0xffff87ff813612c5      mov   rsi, r15
            0xffff87ff813612c8      mov   rdi, rax
            0xffff87ff813612cb      mov   qword [rsp], rax
            0xffff87ff813612cf      call  0xffff87ff81cfbcc0
            0xffff87ff813612d4      test  rax, rax
            0xffff87ff813612d7      jnz   0xffff87ff8136157f
            0xffff87ff813612dd      mov   rax, qword [r14+0x08]
            0xffff87ff813612e1      mov   rdi, qword [rsp]
            0xffff87ff813612e5      mov   qword [rsp+0x10], rax
            0xffff87ff813612ea      mov   rax, qword [rsp+0x18]
            0xffff87ff813612ef      mov   esi, dword [rax+0x2c]
            0xffff87ff813612f2      or    dword [rax+0x2c], 0x80000    ; [0x80000:4]=-1
            0xffff87ff813612f9      and   esi, 0x80000
            0xffff87ff813612ff      invalid
            0xffff87ff81361300      jz    0xffff87ff81361326
            0xffff87ff81361302      or    al, 0xe8                     ; 232
            0xffff87ff81361304      pop   rax
            0xffff87ff81361305      invalid
            0xffff87ff81361306      fwait
            0xffff87ff81361307      add   byte [rax-0x75], cl
            0xffff87ff8136130a      cmp   al, 0x24                     ; '$' ; 36
            0xffff87ff8136130c      mov   rsi, r15
            0xffff87ff8136130f      xor   edx, edx
            0xffff87ff81361311      mov   r8d, 0xcc0                   ; 3264
            0xffff87ff81361317      mov   ecx, 0x406                   ; 1030
            0xffff87ff8136131c      call  0xffff87ff81cfcbc0
            0xffff87ff81361321      mov   rdi, qword [rsp]
            0xffff87ff81361325      mov   rsi, rax
            0xffff87ff81361328      call  0xffff87ff81d12a00
            0xffff87ff8136132d      nop
            0xffff87ff8136132e      mov   rax, rsi
            0xffff87ff81361331      and   eax, 0x03
            0xffff87ff81361334      cmp   rax, 0x02                    ; 2
            0xffff87ff81361338      jnz   0xffff87ff81361347
            0xffff87ff8136133a      cmp   rsi, 0xffffffffffffc005
            0xffff87ff81361341      jnbe  0xffff87ff8136161f
            0xffff87ff81361347      mov   rdi, qword [0xffff87ff8234fbb8]
            0xffff87ff8136134e      mov   esi, 0xdc0                   ; 3520
            0xffff87ff81361353      mov   edx, 0x80008
            0xffff87ff81361358      call  0xffff87ff812dbff0
            0xffff87ff8136135d      mov   qword [rsp+0x28], rax
            0xffff87ff81361362      mov   rsi, rax
            0xffff87ff81361365      test  rax, rax
            0xffff87ff81361368      jz    0xffff87ff81361640
            0xffff87ff8136136e      mov   rcx, qword [rsp+0x10]
            0xffff87ff81361373      mov   rax, r15
            0xffff87ff81361376      shl   rax, 0x09
            0xffff87ff8136137a      add   rcx, rax
            0xffff87ff8136137d      mov   qword [rsi], rcx
            0xffff87ff81361380      mov   qword [rsp+0x10], rcx
            0xffff87ff81361385      call  0xffff87ff8131abf0
            0xffff87ff8136138a      mov   rax, qword [r14]
            0xffff87ff8136138d      mov   edi, dword [r14+0x74]
            0xffff87ff81361391      mov   qword [rsp+0x20], rax
            0xffff87ff81361396      test  edi, edi
            0xffff87ff81361398      js    0xffff87ff81361573
            0xffff87ff8136139e      movsxd rax, edi
            0xffff87ff813613a1      mov   rdx, qword [rsp+0x20]
            0xffff87ff813613a6      mov   rsi, qword [rsp+0x10]
            0xffff87ff813613ab      lea   rcx, qword [0xffff87ff82b72fe0]
            0xffff87ff813613b2      mov   rax, qword [rcx+rax*8]
            0xffff87ff813613b6      mov   qword [rsp+0x30], rax
            0xffff87ff813613bb      call  0xffff87ff813357f0
            0xffff87ff813613c0      test  eax, eax
            0xffff87ff813613c2      jz    0xffff87ff81361491
            0xffff87ff813613c8      add   byte [rsp+0x10], al
            0xffff87ff813613cc      mov   rbx, r15
            0xffff87ff813613cf      mov   r15, r14
            0xffff87ff813613d2      call  0xffff87ff8131ac10
            0xffff87ff813613d7      mov   r9d, dword [rsp+0x10]
            0xffff87ff813613dc      mov   rdi, qword [rsp+0x28]
            0xffff87ff813613e1      mov   dword [rsp+0x10], r9d
            0xffff87ff813613e6      call  0xffff87ff812dc810
            0xffff87ff813613eb      mov   r9d, dword [rsp+0x10]
            0xffff87ff813613f0      mov   r14, qword [rsp]
            0xffff87ff813613f4      mov   dword [rsp+0x10], r9d
            0xffff87ff813613f9      mov   rdi, r14
            0xffff87ff813613fc      invalid
            0xffff87ff813613fd      pop   rdi
            0xffff87ff813613fe      invalid
            0xffff87ff813613ff      fwait
            0xffff87ff81361400      add   byte [rcx+rcx*4-0x09], cl
            0xffff87ff81361404      xor   r8d, r8d
            0xffff87ff81361407      xor   ecx, ecx
            0xffff87ff81361409      mov   edx, 0x406                   ; 1030
            0xffff87ff8136140e      mov   rsi, rbx
            0xffff87ff81361411      call  0xffff87ff81cfcbc0
            0xffff87ff81361416      mov   rdi, r14
            0xffff87ff81361419      call  0xffff87ff81d12a00
            0xffff87ff8136141e      nop
            0xffff87ff8136141f      mov   r9d, dword [rsp+0x10]
            0xffff87ff81361424      mov   rdx, qword gs:[0xffff880000031f80]
            0xffff87ff8136142c      mov   eax, dword [rdx+0x2c]
            0xffff87ff8136142f      mov   esi, dword [rsp+0x0c]
            0xffff87ff81361433      mov   dword [rsp], r9d
            0xffff87ff81361437      and   eax, 0xfff7ffff
            0xffff87ff8136143c      or    eax, esi
            0xffff87ff8136143e      mov   dword [rdx+0x2c], eax
            0xffff87ff81361441      lock  inc qword [r15+0x60]
            0xffff87ff81361446      mov   rdi, r12
            0xffff87ff81361449      call  0xffff87ff81d0db90
            0xffff87ff8136144e      mov   r9d, dword [rsp]
            0xffff87ff81361452      jmp   0xffff87ff8136147f
            0xffff87ff81361454      mov   rdi, r12
            0xffff87ff81361457      call  0xffff87ff81d0db90
            0xffff87ff8136145c      lea   rax, qword [r15+0x01]
            0xffff87ff81361460      cmp   r13, r15
            0xffff87ff81361463      jz    0xffff87ff8136156b
            0xffff87ff81361469      add   byte [rcx-0x2061639], cl
            0xffff87ff8136146f      invalid
            0xffff87ff81361470      dec   dword [rcx+rcx*4-0x19]
            0xffff87ff81361474      call  0xffff87ff81d0db90
            0xffff87ff81361479      mov   r9d, 0xfffffffa              ; 4294967290
            0xffff87ff8136147f      add   rsp, 0x38
            0xffff87ff81361483      mov   eax, r9d
            0xffff87ff81361486      pop   rbx
            0xffff87ff81361487      pop   rbp
            0xffff87ff81361488      pop   r12
            0xffff87ff8136148a      pop   r13
            0xffff87ff8136148c      pop   r14
            0xffff87ff8136148e      pop   r15
            0xffff87ff81361490      ret
            0xffff87ff81361491      mov   rdi, qword [rsp+0x30]
            0xffff87ff81361496      mov   rsi, qword [rsp+0x10]
            0xffff87ff8136149b      mov   r8d, 0x01
            0xffff87ff813614a1      add   cl, cl
            0xffff87ff813614a3      mov   edx, 0x200                   ; 512
            0xffff87ff813614a8      add   rdi, 0x1800
            0xffff87ff813614af      mov   qword [rsp+0x30], rdi
            0xffff87ff813614b4      call  0xffff87ff81d09280
            0xffff87ff813614b9      mov   rcx, qword [rsp+0x20]
            0xffff87ff813614be      mov   rsi, qword [rsp+0x10]
            0xffff87ff813614c3      mov   edx, 0x200                   ; 512
            0xffff87ff813614c8      mov   rdi, qword [rsp+0x30]
            0xffff87ff813614cd      call  0xffff87ff81d08b10
            0xffff87ff813614d2      mov   rdx, qword [rsp+0x28]
            0xffff87ff813614d7      mov   rdi, qword [rsp]
            0xffff87ff813614db      mov   rsi, r15
            0xffff87ff813614de      mov   ecx, 0x800                   ; 2048
            0xffff87ff813614e3      call  0xffff87ff81cfcb80
            0xffff87ff813614e8      mov   rdx, rax
            0xffff87ff813614eb      and   edx, 0x03
            0xffff87ff813614ee      cmp   rdx, 0x02                    ; 2
            0xffff87ff813614f2      jnz   0xffff87ff81361500
            0xffff87ff813614f4      cmp   rax, 0xffffffffffffc005
            0xffff87ff813614fa      jnbe  0xffff87ff81361594
            0xffff87ff81361500      add   byte [rbx+0x428b4816], cl
            0xffff87ff81361506      xor   byte [rax-0xb7af0fd], ch
            0xffff87ff8136150c      add   byte [rax], al
            0xffff87ff8136150e      add   byte [rbp+0x48], ah
            0xffff87ff81361511      add   dword [rax], 0x200           ; [0x200:4]=-1 ; 512
            0xffff87ff81361517      add   byte [rbx-0x41efdb84], cl
            0xffff87ff8136151d      add   dword [rax], eax
            0xffff87ff8136151f      add   byte [rax], al
            0xffff87ff81361521      add   byte [rdx-0x170002bb], bl
            0xffff87ff81361527      in    eax, 0x96
            0xffff87ff81361529      sti
            0xffff87ff8136152a      dec   dword [rbx+0x650c2474]
            0xffff87ff81361530      mov   rdx, qword [0xffff880000031f80]
            0xffff87ff81361537      mov   eax, dword [rdx+0x2c]
            0xffff87ff8136153a      and   eax, 0xfff7ffff
            0xffff87ff8136153f      or    eax, esi
            0xffff87ff81361541      mov   dword [rdx+0x2c], eax
            0xffff87ff81361544      add   rbx, qword [r14+0x20]
            0xffff87ff81361548      mov   rax, qword [rbx]
            0xffff87ff8136154b      or    rbp, rax
            0xffff87ff8136154e      mov   qword [rbx], rbp
            0xffff87ff81361551      lock  inc qword [r14+0x58]
            0xffff87ff81361556      mov   rdi, r12
            0xffff87ff81361559      call  0xffff87ff81d0db90
            0xffff87ff8136155e      lea   rax, qword [r15+0x01]
            0xffff87ff81361562      cmp   r13, r15
            0xffff87ff81361565      jnz   0xffff87ff81361469
            0xffff87ff8136156b      xor   r9d, r9d
            0xffff87ff8136156e      jmp   0xffff87ff8136147f
            0xffff87ff81361573      mov   edi, dword gs:[0xffff88000002fbc0]
            0xffff87ff8136157a      jmp   0xffff87ff8136139e
            0xffff87ff8136157f      ud2
            0xffff87ff81361581      mov   rdi, r12
            0xffff87ff81361584      call  0xffff87ff81d0db90
            0xffff87ff81361589      mov   r9d, 0xfffffffb              ; 4294967291
            0xffff87ff8136158f      jmp   0xffff87ff8136147f
            0xffff87ff81361594      mov   r11, rax
            0xffff87ff81361597      mov   rbx, r15
            0xffff87ff8136159a      mov   r15, r14
            0xffff87ff8136159d      sar   r11, 0x02
            0xffff87ff813615a1      mov   dword [rsp+0x18], r11d
            0xffff87ff813615a6      ud2
            0xffff87ff813615a8      mov   r14, qword [rsp+0x10]
            0xffff87ff813615ad      mov   rax, r14
            0xffff87ff813615b0      mov   rsi, r14
            0xffff87ff813615b3      shl   rax, 0x06
            0xffff87ff813615b7      add   rax, qword [0xffff87ff8234c5b8]
            0xffff87ff813615be      mov   rax, qword [rax]
            0xffff87ff813615c1      mov   rdx, rax
            0xffff87ff813615c4      shr   rax, 0x37
            0xffff87ff813615c8      and   eax, 0x07
            0xffff87ff813615cb      shr   rdx, 0x3a
            0xffff87ff813615cf      lea   rdi, qword [rax+rax*2]
            0xffff87ff813615d3      lea   rax, qword [0xffff87ff82b72fe0]
            0xffff87ff813615da      shl   rdi, 0x09
            0xffff87ff813615de      add   rdi, qword [rax+rdx*8]
            0xffff87ff813615e2      mov   edx, 0x200                   ; 512
            0xffff87ff813615e7      add   byte [rdx+rdi*2], al
            0xffff87ff813615ea      invalid
            0xffff87ff813615eb      add   byte [rcx+rcx*4-0x09], cl
            0xffff87ff813615ef      call  0xffff87ff81335b40
            0xffff87ff813615f4      call  0xffff87ff8131ac10
            0xffff87ff813615f9      mov   r9d, dword [rsp+0x18]
            0xffff87ff813615fe      invalid
            0xffff87ff813615ff      invalid
            0xffff87ff81361600      std
            0xffff87ff81361601      invalid
            0xffff87ff81361602      dec   dword [rax-0x75]
            0xffff87ff81361605      cmp   al, sil
            0xffff87ff81361608      add   qword [rax], 0x200           ; [0x200:8]=-1 ; 512
            0xffff87ff8136160f      jmp   0xffff87ff81361517
            0xffff87ff81361614      mov   r9d, 0xffffffde              ; 4294967262

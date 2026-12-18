            0xffff87ff81874730      nop   dword [rax+rax*1], eax
            0xffff87ff81874735      add   byte [rbp+0x48], dl
            0xffff87ff81874738      mov   ebp, esp
            0xffff87ff8187473a      push  r15
            0xffff87ff8187473c      push  r14
            0xffff87ff8187473e      push  r13
            0xffff87ff81874740      mov   r13, rsi
            0xffff87ff81874743      push  r12
            0xffff87ff81874745      mov   r12, rdi
            0xffff87ff81874748      push  rbx
            0xffff87ff81874749      sub   rsp, 0x38
            0xffff87ff8187474d      mov   rdi, qword [rdi+0x40]
            0xffff87ff81874751      mov   rax, qword gs:[0xffff880000020b70]
            0xffff87ff81874759      mov   qword [rsp+0x30], rax
            0xffff87ff8187475e      xor   eax, eax
            0xffff87ff81874760      call  0xffff87ff81868920
            0xffff87ff81874765      mov   edx, 0xdc0                   ; 3520
            0xffff87ff8187476a      mov   esi, 0x128                   ; 296
            0xffff87ff8187476f      mov   rdi, r12
            0xffff87ff81874772      mov   r15, rax
            0xffff87ff81874775      mov   eax, dword [r12+0x280]
            0xffff87ff8187477d      mov   dword [rsp+0x10], eax
            0xffff87ff81874781      call  0xffff87ff81840bb0
            0xffff87ff81874786      test  rax, rax
        ┌─< 0xffff87ff81874789      jz    0xffff87ff81874bfd
        │   0xffff87ff8187478f      mov   edx, 0x2000
        │   0xffff87ff81874794      mov   rsi, r13
        │   0xffff87ff81874797      mov   rdi, r12
        │   0xffff87ff8187479a      mov   rbx, rax
        │   0xffff87ff8187479d      call  0xffff87ff8186c070
        │   0xffff87ff818747a2      mov   ecx, eax
        │   0xffff87ff818747a4      test  eax, eax
       ┌──< 0xffff87ff818747a6      jz    0xffff87ff818747cc
      ┌───> 0xffff87ff818747a8      mov   rax, qword [rsp+0x30]
      ╎││   0xffff87ff818747ad      sub   rax, qword gs:[0xffff880000020b70]
     ┌────< 0xffff87ff818747b5      jnz   0xffff87ff81874daa
     │╎││   0xffff87ff818747bb      add   rsp, 0x38
     │╎││   0xffff87ff818747bf      mov   eax, ecx
     │╎││   0xffff87ff818747c1      pop   rbx
     │╎││   0xffff87ff818747c2      pop   r12
     │╎││   0xffff87ff818747c4      pop   r13
     │╎││   0xffff87ff818747c6      pop   r14
     │╎││   0xffff87ff818747c8      pop   r15
     │╎││   0xffff87ff818747ca      pop   rbp
     │╎││   0xffff87ff818747cb      ret
     │╎└──> 0xffff87ff818747cc      mov   rdi, r12
     │╎ │   0xffff87ff818747cf      call  0xffff87ff81872490
     │╎ │   0xffff87ff818747d4      test  al, al
     │╎┌──< 0xffff87ff818747d6      jz    0xffff87ff81874ab3
     │╎││   0xffff87ff818747dc      mov   rdi, r12
     │╎││   0xffff87ff818747df      call  0xffff87ff818724b0
     │╎││   0xffff87ff818747e4      lea   rsi, qword [rbx+0x88]
     │╎││   0xffff87ff818747eb      mov   rdi, rax
     │╎││   0xffff87ff818747ee      mov   qword [rsp], rax
     │╎││   0xffff87ff818747f2      call  0xffff87ff81873080
     │╎││   0xffff87ff818747f7      mov   ecx, eax
     │╎││   0xffff87ff818747f9      test  eax, eax
     │└───< 0xffff87ff818747fb      jnz   0xffff87ff818747a8
     │ ││   0xffff87ff818747fd      mov   rsi, r13
     │ ││   0xffff87ff81874800      mov   rdi, r12
     │ ││   0xffff87ff81874803      call  0xffff87ff8186c080
     │ ││   0xffff87ff81874808      mov   qword [r12+0x78], rbx
     │ ││   0xffff87ff8187480d      mov   rdi, r15
     │ ││   0xffff87ff81874810      mov   rax, qword [r13+0x300]
     │ ││   0xffff87ff81874817      mov   rdx, qword [r13+0x2f8]
     │ ││   0xffff87ff8187481e      add   rax, 0x01
     │ ││   0xffff87ff81874822      sub   rax, rdx
     │ ││   0xffff87ff81874825      mov   qword [rbx], rdx
     │ ││   0xffff87ff81874828      mov   qword [rbx+0x20], rax
     │ ││   0xffff87ff8187482c      invalid
     │ ││   0xffff87ff8187482d      invalid
     │ ││   0xffff87ff8187482e      invalid
     │ ││   0xffff87ff8187482f      invalid
     │ ││   0xffff87ff81874830      dec   dword [rcx-0x7af3dbbc]
     │ ││   0xffff87ff81874836      ror   byte [rdi], 0x88
     │ ││   0xffff87ff81874839      invalid
     │ ││   0xffff87ff8187483a      add   al, 0x00
     │ ││   0xffff87ff8187483c      add   byte [rbp-0x75], cl
     │ ││   0xffff87ff8187483f      pop   r8
     │ ││   0xffff87ff81874841      test  r8, r8
     │ ││   0xffff87ff81874844      jnz   0xffff87ff8187484a
     │ ││   0xffff87ff81874846      mov   r8, qword [r13+0x08]
     │ ││   0xffff87ff8187484a      mov   rax, qword [r13+0x300]
     │ ││   0xffff87ff81874851      mov   rdx, qword [r13+0x2f8]
     │ ││   0xffff87ff81874858      lea   rsi, qword [0xffff87ff82ba0480]
     │ ││   0xffff87ff8187485f      mov   rdi, r12
     │ ││   0xffff87ff81874862      lea   rcx, qword [rax+0x01]
     │ ││   0xffff87ff81874866      sub   rcx, rdx
     │ ││   0xffff87ff81874869      call  0xffff87ff810e7f40
     │ ││   0xffff87ff8187486e      test  rax, rax
     │ ││   0xffff87ff81874871      jz    0xffff87ff81874d8a
     │ ││   0xffff87ff81874877      mov   edi, dword [rsp+0x10]
     │ ││   0xffff87ff8187487b      lea   rsi, qword [0xffff87ff83684960]
     │ ││   0xffff87ff81874882      call  0xffff87ff816debf0
     │ ││   0xffff87ff81874887      mov   r14, rax
     │ ││   0xffff87ff8187488a      test  rax, rax
     │ ││   0xffff87ff8187488d      jz    0xffff87ff81874bfd
     │ ││   0xffff87ff81874893      mov   rax, qword [rax+0x50]
     │ ││   0xffff87ff81874897      mov   qword [rbx+0x80], r14
     │ ││   0xffff87ff8187489e      mov   rdi, r12
     │ ││   0xffff87ff818748a1      mov   qword [rbx+0x100], rbx
     │ ││   0xffff87ff818748a8      mov   qword [rsp+0x18], rax
     │ ││   0xffff87ff818748ad      mov   rax, 0x00
     │ ││   0xffff87ff818748b7      mov   qword [rbx+0x10], rax
     │ ││   0xffff87ff818748bb      call  0xffff87ff81872490
     │ ││   0xffff87ff818748c0      test  al, al
     │ ││   0xffff87ff818748c2      jz    0xffff87ff81874ac0
     │ ││   0xffff87ff818748c8      lea   rax, qword [0xffff87ff8231f2e0]
     │ ││   0xffff87ff818748cf      lea   rsi, qword [rbx+0x88]
     │ ││   0xffff87ff818748d6      mov   rdi, r12
     │ ││   0xffff87ff818748d9      mov   dword [rbx+0xe8], 0x00
     │ ││   0xffff87ff818748e3      mov   qword [rbx+0xf8], rax
     │ ││   0xffff87ff818748ea      add   byte [rcx], dl
     │ ││   0xffff87ff818748ec      mov   ebp, 0x8b48ffae
     │ ││   0xffff87ff818748f1      mov   ebx, 0x110                   ; 272
     │ ││   0xffff87ff818748f6      mov   rdx, qword [rbx+0x118]
     │ ││   0xffff87ff818748fd      mov   rcx, rax
     │ ││   0xffff87ff81874900      mov   rax, qword [rsp]
     │ ││   0xffff87ff81874904      mov   qword [rsp+0x28], rdx
     │ ││   0xffff87ff81874909      mov   rax, qword [rax+0x300]
     │ ││   0xffff87ff81874910      mov   rsi, qword [rax+0x38]
     │ ││   0xffff87ff81874914      mov   rax, qword [r13+0x300]
     │ ││   0xffff87ff8187491b      bts   qword [rbx+0x10], 0x3c
     │ ││   0xffff87ff81874921      sub   rax, qword [r13+0x2f8]
     │ ││   0xffff87ff81874928      add   byte [rbx+0x118], al
     │ ││   0xffff87ff8187492e      invalid
     │ ││   0xffff87ff8187492f      invalid
     │ ││   0xffff87ff81874930      jnb   0xffff87ff8187493a
     │ ││   0xffff87ff81874932      add   eax, edi
     │ ││   0xffff87ff81874934      add   rsi, rdi
     │ ││   0xffff87ff81874937      mov   dword [rbx+0x28], eax
     │ ││   0xffff87ff8187493a      mov   qword [rsp+0x20], rsi
     │ ││   0xffff87ff8187493f      cmp   rcx, 0xfffffffffffff000
     │ ││   0xffff87ff81874946      jnbe  0xffff87ff81874a9a
     │ ││   0xffff87ff8187494c      mov   eax, dword [rsp+0x0c]
     │ ││   0xffff87ff81874950      mov   qword [rbx+0x18], rcx
     │ ││   0xffff87ff81874954      xor   edx, edx
     │ ││   0xffff87ff81874956      mov   esi, 0x01
     │ ││   0xffff87ff8187495b      mov   rdi, qword [rsp+0x18]
     │ ││   0xffff87ff81874960      test  eax, eax
     │ ││   0xffff87ff81874962      setnz dl
     │ ││   0xffff87ff81874965      call  0xffff87ff816cb3a0
     │ ││   0xffff87ff8187496a      mov   rdi, qword [rsp+0x18]
     │ ││   0xffff87ff8187496f      mov   esi, 0x1000
     │ ││   0xffff87ff81874974      call  0xffff87ff816caf70
     │ ││   0xffff87ff81874979      mov   rdi, r13
     │ ││   0xffff87ff8187497c      call  0xffff87ff8186b6a0
     │ ││   0xffff87ff81874981      mov   rdi, qword [rsp+0x18]
     │ ││   0xffff87ff81874986      mov   esi, eax
     │ ││   0xffff87ff81874988      call  0xffff87ff816caf30
     │ ││   0xffff87ff8187498d      mov   rdi, qword [rsp+0x18]
     │ ││   0xffff87ff81874992      mov   esi, 0xffffffff              ; -1
     │ ││   0xffff87ff81874997      call  0xffff87ff816cb180
     │ ││   0xffff87ff8187499c      mov   rsi, qword [rsp+0x18]
     │ ││   0xffff87ff818749a1      mov   edi, 0x06
     │ ││   0xffff87ff818749a6      call  0xffff87ff816c5b50
     │ ││   0xffff87ff818749ab      mov   rsi, qword [rsp+0x18]
     │ ││   0xffff87ff818749b0      mov   edi, 0x0b                    ; 0xb ; 11
     │ ││   0xffff87ff818749b5      add   byte [rsi-0x9001aef], dl
     │ ││   0xffff87ff818749bb      invalid
     │ ││   0xffff87ff818749bc      invalid
     │ ││   0xffff87ff818749bd      adc   byte [rdi], cl
     │ ││   0xffff87ff818749bf      test  ebp, eax
     │ ││   0xffff87ff818749c1      add   al, byte [rax]
     │ ││   0xffff87ff818749c3      add   byte [rax-0x73], cl
     │ ││   0xffff87ff818749c6      add   eax, 0xaaa995
     │ ││   0xffff87ff818749cb      mov   qword [r14+0x58], rbx
     │ ││   0xffff87ff818749cf      mov   rdi, r13
     │ ││   0xffff87ff818749d2      lea   r13, qword [rbx+0x38]
     │ ││   0xffff87ff818749d6      mov   qword [r14+0x48], rax
     │ ││   0xffff87ff818749da      lea   rax, qword [r14+0x0c]
     │ ││   0xffff87ff818749de      mov   rsi, rax
     │ ││   0xffff87ff818749e1      mov   qword [rsp+0x18], rax
     │ ││   0xffff87ff818749e6      call  0xffff87ff8186b9b0
     │ ││   0xffff87ff818749eb      mov   eax, dword [rbx+0x28]
     │ ││   0xffff87ff818749ee      mov   rsi, qword [rbx+0x20]
     │ ││   0xffff87ff818749f2      mov   rdi, r14
     │ ││   0xffff87ff818749f5      sub   rsi, qword [rbx+0x08]
     │ ││   0xffff87ff818749f9      sub   rsi, rax
     │ ││   0xffff87ff818749fc      shr   rsi, 0x09
     │ ││   0xffff87ff81874a00      call  0xffff87ff816dce70
     │ ││   0xffff87ff81874a05      mov   rsi, r13
     │ ││   0xffff87ff81874a08      mov   rdi, r12
     │ ││   0xffff87ff81874a0b      call  0xffff87ff816dfbc0
     │ ││   0xffff87ff81874a10      test  eax, eax
     │ ││   0xffff87ff81874a12      jnz   0xffff87ff81874bfd
     │ ││   0xffff87ff81874a18      mov   rsi, r13
     │ ││   0xffff87ff81874a1b      lea   rdx, qword [rsp+0x20]
     │ ││   0xffff87ff81874a20      mov   rdi, r15
     │ ││   0xffff87ff81874a23      call  0xffff87ff81870f90
     │ ││   0xffff87ff81874a28      mov   qword [r14+0x200], r13
     │ ││   0xffff87ff81874a2f      invalid
     │ ││   0xffff87ff81874a30      lea   esi, qword [0xffff87ff8231f340]
     │ ││   0xffff87ff81874a36      mov   rdi, rbx
     │ ││   0xffff87ff81874a39      call  0xffff87ff81878480
     │ ││   0xffff87ff81874a3e      mov   r13, rax
     │ ││   0xffff87ff81874a41      mov   ecx, eax
     │ ││   0xffff87ff81874a43      cmp   rax, 0xfffffffffffff000
     │ ││   0xffff87ff81874a49      jnbe  0xffff87ff81874a9a
     │ ││   0xffff87ff81874a4b      mov   rdi, rax
     │ ││   0xffff87ff81874a4e      call  0xffff87ff81878230
     │ ││   0xffff87ff81874a53      mov   rdi, r13
     │ ││   0xffff87ff81874a56      call  0xffff87ff81878240
     │ ││   0xffff87ff81874a5b      add   byte [rcx+0x3e6de8ff], cl
     │ ││   0xffff87ff81874a61      invalid
     │ ││   0xffff87ff81874a62      inc   dword [rax+rax*8+0x24e850f]
     │ ││   0xffff87ff81874a69      add   byte [rax], al
     │ ││   0xffff87ff81874a6b      mov   rsi, r14
     │ ││   0xffff87ff81874a6e      mov   rdi, r13
     │ ││   0xffff87ff81874a71      call  0xffff87ff81878770
     │ ││   0xffff87ff81874a76      mov   ecx, eax
     │ ││   0xffff87ff81874a78      test  eax, eax
     │ ││   0xffff87ff81874a7a      jz    0xffff87ff81874b54
     │ ││   0xffff87ff81874a80      mov   rdi, qword [rbx+0x78]
     │ ││   0xffff87ff81874a84      mov   dword [rsp+0x18], ecx
     │ ││   0xffff87ff81874a88      call  0xffff87ff81878850
     │ ││   0xffff87ff81874a8d      add   byte [rbx+0x2ae8787b], cl
     │ ││   0xffff87ff81874a93      cmp   eax, dword [rax]
     │ ││   0xffff87ff81874a95      add   byte [rbx+0x4818244c], cl
     │ ││   0xffff87ff81874a9b      mov   edi, dword [rbx+0x80]
     │ ││   0xffff87ff81874aa1      add   byte [rsp+0x18], cl
     │ ││   0xffff87ff81874aa5      call  0xffff87ff816dd800
     │ ││   0xffff87ff81874aaa      mov   ecx, dword [rsp+0x18]
     │ ││   0xffff87ff81874aae      jmp   0xffff87ff818747a8
     │ └──> 0xffff87ff81874ab3      mov   qword [rsp], 0x00
     │  │   0xffff87ff81874abb      jmp   0xffff87ff818747fd
     │  │   0xffff87ff81874ac0      mov   rdi, r12
     │  │   0xffff87ff81874ac3      call  0xffff87ff8186bf60
     │  │   0xffff87ff81874ac8      test  al, al
     │  │   0xffff87ff81874aca      jz    0xffff87ff81874c07
     │  │   0xffff87ff81874ad0      mov   rax, qword [r13+0x300]
     │  │   0xffff87ff81874ad7      add   byte [rbx+0x2f895], cl
     │  │   0xffff87ff81874add      add   bh, al
     │  │   0xffff87ff81874adf      or    dword [rax], 0x01
     │  │   0xffff87ff81874ae2      add   byte [rax], al
     │  │   0xffff87ff81874ae4      add   dword [rax], eax
     │  │   0xffff87ff81874ae6      add   byte [rax], al
     │  │   0xffff87ff81874ae8      mov   dword [rbx+0xe8], 0x03
     │  │   0xffff87ff81874af2      mov   qword [rbx+0x118], rax
     │  │   0xffff87ff81874af9      add   byte [rbp-0x55581ffb], cl
     │  │   0xffff87ff81874aff      add   byte [rax-0x77], cl
     │  │   0xffff87ff81874b02      xchg  ebx, eax
     │  │   0xffff87ff81874b03      adc   byte [rcx], al
     │  │   0xffff87ff81874b05      add   byte [rax], al
     │  │   0xffff87ff81874b07      mov   qword [rbx+0xf8], rax
     │  │   0xffff87ff81874b0e      mov   rax, qword [r15+0x318]
     │  │   0xffff87ff81874b15      test  al, 0x20                     ; 32
     │  │   0xffff87ff81874b17      jnz   0xffff87ff81874d00
     │  │   0xffff87ff81874b1d      mov   rdx, qword [rbx+0x120]
     │  │   0xffff87ff81874b24      test  rdx, rdx
     │  │   0xffff87ff81874b27      jz    0xffff87ff81874d64
     │  │   0xffff87ff81874b2d      invalid
     │  │   0xffff87ff81874b2e      invalid
     │  │   0xffff87ff81874b2f      invalid
     │  │   0xffff87ff81874b30      sbb   byte [rax-0x75], cl
     │  │   0xffff87ff81874b33      adc   dword [rax], 0x01
     │  │   0xffff87ff81874b36      add   byte [rax], al
     │  │   0xffff87ff81874b38      mov   rdx, qword [rbx+0x118]
     │  │   0xffff87ff81874b3f      bts   qword [rbx+0x10], 0x3c
     │  │   0xffff87ff81874b45      mov   qword [rsp+0x20], rax
     │  │   0xffff87ff81874b4a      mov   qword [rsp+0x28], rdx
     │  │   0xffff87ff81874b4f      jmp   0xffff87ff8187493f
     │  │   0xffff87ff81874b54      mov   rdi, r15
     │  │   0xffff87ff81874b57      call  0xffff87ff81869260
     │  │   0xffff87ff81874b5c      xor   esi, esi
     │  │   0xffff87ff81874b5e      mov   rdi, r13
     │  │   0xffff87ff81874b61      test  eax, eax
     │  │   0xffff87ff81874b63      setnz sil
     │  │   0xffff87ff81874b67      call  0xffff87ff81878710
     │  │   0xffff87ff81874b6c      mov   qword [rbx+0x78], r13
     │  │   0xffff87ff81874b70      mov   rsi, r14
     │  │   0xffff87ff81874b73      mov   rdi, r12
     │  │   0xffff87ff81874b76      lea   rdx, qword [0xffff87ff82c565c0]
     │  │   0xffff87ff81874b7d      call  0xffff87ff816dde70
     │  │   0xffff87ff81874b82      mov   ecx, eax
     │  │   0xffff87ff81874b84      test  eax, eax
     │  │   0xffff87ff81874b86      jnz   0xffff87ff81874ce7
     │  │   0xffff87ff81874b8c      mov   rdi, qword [rbx+0x120]
     │  │   0xffff87ff81874b93      test  rdi, rdi
     │  │   0xffff87ff81874b96      jz    0xffff87ff81874baa
     │  │   0xffff87ff81874b98      mov   rsi, qword [rsp+0x18]
     │  │   0xffff87ff81874b9d      call  0xffff87ff81360cc0
     │  │   0xffff87ff81874ba2      test  eax, eax
     │  │   0xffff87ff81874ba4      jnz   0xffff87ff81874cc6
     │  │   0xffff87ff81874baa      lea   rcx, qword [0xffff87ff82258015]
     │  │   0xffff87ff81874bb1      mov   rdx, rbx
     │  │   0xffff87ff81874bb4      lea   rsi, qword [0xffff87ff81873bf0]
     │  │   0xffff87ff81874bbb      mov   rdi, r12
     │  │   0xffff87ff81874bbe      call  0xffff87ff818409f0
     │  │   0xffff87ff81874bc3      test  eax, eax
     │  │   0xffff87ff81874bc5      jz    0xffff87ff81874c3b
     │  │   0xffff87ff81874bc7      mov   rdi, qword [rbx+0x80]
     │  │   0xffff87ff81874bce      call  0xffff87ff81878320
     │  │   0xffff87ff81874bd3      mov   rdi, qword [rbx+0x78]
     │  │   0xffff87ff81874bd7      call  0xffff87ff81878850
     │  │   0xffff87ff81874bdc      mov   rdi, qword [rbx+0x78]
     │  │   0xffff87ff81874be0      call  0xffff87ff818785c0
     │  │   0xffff87ff81874be5      mov   rdi, qword [rbx+0x80]
     │  │   0xffff87ff81874bec      call  0xffff87ff816dd9d0
     │  │   0xffff87ff81874bf1      mov   rdi, qword [rbx+0x80]
     │  │   0xffff87ff81874bf8      call  0xffff87ff816dd800
     │  └─> 0xffff87ff81874bfd      mov   ecx, 0xfffffff4              ; 4294967284
     │      0xffff87ff81874c02      jmp   0xffff87ff818747a8
     │      0xffff87ff81874c07      mov   rdx, qword [rbx+0x20]
     │      0xffff87ff81874c0b      mov   rsi, qword [rbx]
     │      0xffff87ff81874c0e      mov   ecx, 0x01
     │      0xffff87ff81874c13      mov   rdi, r12
     │      0xffff87ff81874c16      call  0xffff87ff812aa460
     │      0xffff87ff81874c1b      mov   rdx, qword [r13+0x2f8]
     │      0xffff87ff81874c22      add   byte [rcx-0x7a74b63f], cl
     │      0xffff87ff81874c28      add   byte [rbx], al
     │      0xffff87ff81874c2a      add   byte [rax], al
     │      0xffff87ff81874c2c      invalid
     │      0xffff87ff81874c2d      invalid
     │      0xffff87ff81874c2e      push  rsp
     │      0xffff87ff81874c2f      invalid
     │      0xffff87ff81874c30      and   byte [rax-0x77], cl
     │      0xffff87ff81874c33      and   al, 0x28                     ; 40
     │      0xffff87ff81874c36      jmp   0xffff87ff8187493f
     │      0xffff87ff81874c3b      mov   rdi, r14
     │      0xffff87ff81874c3e      mov   dword [rsp+0x18], eax
     │      0xffff87ff81874c42      call  0xffff87ff81864c90
     │      0xffff87ff81874c47      mov   rax, qword [r14+0x40]
     │      0xffff87ff81874c4b      xor   edx, edx
     │      0xffff87ff81874c4d      lea   rsi, qword [0xffff87ff822385b4]
     │      0xffff87ff81874c54      mov   rdi, qword [rax+0xf8]
     │      0xffff87ff81874c5b      add   al, ah
     │      0xffff87ff81874c5d      invalid
     │      0xffff87ff81874c5e      mov   eax, 0x244c8bff
     │      0xffff87ff81874c63      sbb   byte [rax-0x7b], cl
     │      0xffff87ff81874c66      ror   byte [rax-0x77], 0x43
     │      0xffff87ff81874c6a      xor   byte [rdi], cl
     │      0xffff87ff81874c6c      test  dword [rdi], esi
     │      0xffff87ff81874c6e      sti
     │      0xffff87ff81874c6f      invalid
     │      0xffff87ff81874c70      dec   dword [rax-0x73]
     │      0xffff87ff81874c73      xor   eax, 0x9e2a98
     │      0xffff87ff81874c78      mov   rdi, r12
     │      0xffff87ff81874c7b      call  0xffff87ff81835080
     │      0xffff87ff81874c80      mov   ecx, dword [rsp+0x18]
     │      0xffff87ff81874c84      jmp   0xffff87ff818747a8
     │      0xffff87ff81874c89      mov   rsi, qword [rsp+0x18]
     │      0xffff87ff81874c8e      mov   edi, 0x13                    ; 19
     │      0xffff87ff81874c93      call  0xffff87ff816c5b50
     │      0xffff87ff81874c98      jmp   0xffff87ff818749c4
     │      0xffff87ff81874c9d      lea   rsi, qword [0xffff87ff82258050]
     │      0xffff87ff81874ca4      mov   rdi, r12
     │      0xffff87ff81874ca7      call  0xffff87ff81835080
     │      0xffff87ff81874cac      mov   dword [rsp+0x0c], 0x00
     │      0xffff87ff81874cb4      add   byte [rbx+rdi*8-0x76b30001], al
     │      0xffff87ff81874cbb      out   dx, eax
     │      0xffff87ff81874cbc      call  0xffff87ff81878220
     │      0xffff87ff81874cc1      jmp   0xffff87ff81874a6b
     │      0xffff87ff81874cc6      mov   edx, eax
     │      0xffff87ff81874cc8      lea   rsi, qword [0xffff87ff82258080]
     │      0xffff87ff81874ccf      mov   rdi, r12
     │      0xffff87ff81874cd2      mov   dword [rsp+0x18], eax
     │      0xffff87ff81874cd6      call  0xffff87ff81835080
     │      0xffff87ff81874cdb      mov   rdi, r14
     │      0xffff87ff81874cde      call  0xffff87ff816dd9d0
     │      0xffff87ff81874ce3      mov   ecx, dword [rsp+0x18]
     │      0xffff87ff81874ce7      mov   rdi, qword [rbx+0x80]
     │      0xffff87ff81874cee      mov   dword [rsp+0x18], ecx
     │      0xffff87ff81874cf2      call  0xffff87ff81878320
     │      0xffff87ff81874cf7      mov   ecx, dword [rsp+0x18]
     │      0xffff87ff81874cfb      jmp   0xffff87ff81874a80
     │      0xffff87ff81874d00      mov   esi, dword [rsp+0x10]
     │      0xffff87ff81874d04      lea   rdx, qword [rbx+0x18]
     │      0xffff87ff81874d08      lea   rdi, qword [rbx+0x88]
     │      0xffff87ff81874d0f      call  0xffff87ff81360d80
     │      0xffff87ff81874d14      mov   rdx, rax
     │      0xffff87ff81874d17      cmp   rax, 0xfffffffffffff000
     │      0xffff87ff81874d1d      jnbe  0xffff87ff81874d7b
     │      0xffff87ff81874d1f      lea   rcx, qword [0xffff87ff82258003]
     │      0xffff87ff81874d26      lea   rsi, qword [0xffff87ff81873dc0]
     │      0xffff87ff81874d2d      mov   rdi, r12
     │      0xffff87ff81874d30      mov   qword [rsp+0x10], rax
     │      0xffff87ff81874d35      call  0xffff87ff818409f0
     │      0xffff87ff81874d3a      mov   rdx, qword [rsp+0x10]
     │      0xffff87ff81874d3f      test  eax, eax
     │      0xffff87ff81874d41      jz    0xffff87ff81874d58
     │      0xffff87ff81874d43      mov   rdi, rdx
     │      0xffff87ff81874d46      mov   dword [rsp+0x18], eax
     │      0xffff87ff81874d4a      call  0xffff87ff81361660
     │      0xffff87ff81874d4f      mov   ecx, dword [rsp+0x18]
     │      0xffff87ff81874d53      jmp   0xffff87ff81874a9a
     │      0xffff87ff81874d58      mov   qword [rbx+0x120], rdx
     │      0xffff87ff81874d5f      jmp   0xffff87ff81874b24
     │      0xffff87ff81874d64      lea   rsi, qword [rbx+0x88]
     │      0xffff87ff81874d6b      mov   rdi, r12
     │      0xffff87ff81874d6e      call  0xffff87ff81360600
     │      0xffff87ff81874d73      mov   rcx, rax
     │      0xffff87ff81874d76      jmp   0xffff87ff81874b31
     │      0xffff87ff81874d7b      mov   ecx, eax
     │      0xffff87ff81874d7d      test  eax, eax
     │      0xffff87ff81874d7f      jz    0xffff87ff81874b1d
     │      0xffff87ff81874d85      jmp   0xffff87ff81874a9a
     │      0xffff87ff81874d8a      lea   rdx, qword [r13+0x2f8]
     │      0xffff87ff81874d91      lea   rsi, qword [0xffff87ff82257c5d]
     │      0xffff87ff81874d98      mov   rdi, r12
     │      0xffff87ff81874d9b      call  0xffff87ff81835080
     │      0xffff87ff81874da0      mov   ecx, 0xfffffff0              ; 4294967280
     │      0xffff87ff81874da5      jmp   0xffff87ff818747a8
     └────> 0xffff87ff81874daa      call  0xffff87ff81d051b0
            0xffff87ff81874daf      nop
            0xffff87ff81874db0      nop   dword [rax+rax*1], eax
            0xffff87ff81874db5      add   byte [rbp+0x53], dl
            0xffff87ff81874db8      mov   rbx, rdi
            0xffff87ff81874dbb      call  0xffff87ff8186d990
            0xffff87ff81874dc0      mov   rbp, rax
            0xffff87ff81874dc3      cmp   rax, 0xfffffffffffff000
            0xffff87ff81874dc9      jnbe  0xffff87ff81874df7
            0xffff87ff81874dcb      mov   rdi, rbx
            0xffff87ff81874dce      call  0xffff87ff81871cd0
            0xffff87ff81874dd3      test  al, al
            0xffff87ff81874dd5      jnz   0xffff87ff81874e49
            0xffff87ff81874dd7      mov   rdi, rbx
            0xffff87ff81874dda      call  0xffff87ff81872490
            0xffff87ff81874ddf      test  al, al
            0xffff87ff81874de1      jnz   0xffff87ff81874e3c
            0xffff87ff81874de3      mov   edx, 0x2000
            0xffff87ff81874de8      add   byte [rcx-0x2076b712], cl
            0xffff87ff81874dee      call  0xffff87ff8186c070
            0xffff87ff81874df3      test  eax, eax
            0xffff87ff81874df5      jz    0xffff87ff81874dfa
            0xffff87ff81874df7      pop   rbx
            0xffff87ff81874df8      pop   rbp
            0xffff87ff81874df9      ret
            0xffff87ff81874dfa      mov   rsi, rbp
            0xffff87ff81874dfd      mov   rdi, rbx
            0xffff87ff81874e00      call  0xffff87ff81872300
            0xffff87ff81874e05      test  eax, eax
            0xffff87ff81874e07      jz    0xffff87ff81874e53
            0xffff87ff81874e09      mov   rsi, rbp
            0xffff87ff81874e0c      mov   rdi, rbx
            0xffff87ff81874e0f      call  0xffff87ff818736c0
            0xffff87ff81874e14      test  eax, eax
            0xffff87ff81874e16      jz    0xffff87ff81874e53
            0xffff87ff81874e18      cmp   eax, 0xffffffa1              ; 4294967201
            0xffff87ff81874e1b      jz    0xffff87ff81874e5a
            0xffff87ff81874e1d      mov   rsi, rbp
            0xffff87ff81874e20      mov   rdi, rbx
            0xffff87ff81874e23      call  0xffff87ff818739c0
            0xffff87ff81874e28      test  eax, eax
            0xffff87ff81874e2a      jz    0xffff87ff81874e53
            0xffff87ff81874e2c      cmp   eax, 0xffffffa1              ; 4294967201
            0xffff87ff81874e2f      invalid
            0xffff87ff81874e30      sub   dword [rax-0x77], ecx
            0xffff87ff81874e33      out   dx, al
            0xffff87ff81874e34      mov   rdi, rbx
            0xffff87ff81874e37      call  0xffff87ff8186c080
            0xffff87ff81874e3c      mov   rsi, rbp
            0xffff87ff81874e3f      mov   rdi, rbx
            0xffff87ff81874e42      pop   rbx
            0xffff87ff81874e43      pop   rbp
            0xffff87ff81874e44      jmp   0xffff87ff81874730
            0xffff87ff81874e49      mov   rdi, rbp
            0xffff87ff81874e4c      pop   rbx
            0xffff87ff81874e4d      pop   rbp
            0xffff87ff81874e4e      jmp   0xffff87ff81876480
            0xffff87ff81874e53      mov   eax, 0xfffffffa              ; 4294967290
            0xffff87ff81874e58      jmp   0xffff87ff81874df7
            0xffff87ff81874e5a      mov   eax, 0xffffffa1              ; 4294967201
            0xffff87ff81874e5f      jmp   0xffff87ff81874df7
            0xffff87ff81874e61      nop   word [rax+rax*1], ax
            0xffff87ff81874e6c      nop   dword [rax], eax
            0xffff87ff81874e70      nop   dword [rax+rax*1], eax
            0xffff87ff81874e75      nop
            0xffff87ff81874e76      push  r14
            0xffff87ff81874e78      shl   rsi, 0x0c
            0xffff87ff81874e7c      push  r13
            0xffff87ff81874e7e      push  r12
            0xffff87ff81874e80      mov   r12d, ecx
            0xffff87ff81874e83      push  rbp
            0xffff87ff81874e84      mov   rbp, rdi
            0xffff87ff81874e87      push  rbx
            0xffff87ff81874e88      mov   rbx, rdx
            0xffff87ff81874e8b      sub   rsp, 0x18
            0xffff87ff81874e8f      mov   r13, qword [rdi+0x08]
            0xffff87ff81874e93      mov   rax, qword gs:[0xffff880000020b70]
            0xffff87ff81874e9b      mov   qword [rsp+0x10], rax
            0xffff87ff81874ea0      xor   eax, eax
            0xffff87ff81874ea2      add   r13, rsi
            0xffff87ff81874ea5      test  r8, r8
            0xffff87ff81874ea8      jz    0xffff87ff81874eb4
            0xffff87ff81874eaa      mov   rax, qword [rdi+0x18]
            0xffff87ff81874eae      add   rax, r13
            0xffff87ff81874eb1      mov   qword [r8], rax
            0xffff87ff81874eb4      test  r9, r9
            0xffff87ff81874eb7      jz    0xffff87ff81874ed8
            0xffff87ff81874eb9      mov   rdx, 0xfff0000000000000
            0xffff87ff81874ec3      mov   rax, qword [rbp]
            0xffff87ff81874ec7      and   rdx, qword [rbp+0x10]
            0xffff87ff81874ecb      add   rax, r13
            0xffff87ff81874ece      shr   rax, 0x0c
            0xffff87ff81874ed2      or    rax, rdx
            0xffff87ff81874ed5      mov   qword [r9], rax
            0xffff87ff81874ed8      mov   edx, dword [rbp+0x40]
            0xffff87ff81874edb      test  edx, edx
            0xffff87ff81874edd      jnz   0xffff87ff81874f0c
            0xffff87ff81874edf      mov   edx, dword [rbp+0x28]
            0xffff87ff81874ee2      mov   rax, qword [rbp+0x20]
            0xffff87ff81874ee6      sub   rax, rdx
            0xffff87ff81874ee9      sub   rax, r13
            0xffff87ff81874eec      shr   rax, 0x0c
            0xffff87ff81874ef0      mov   rdx, qword [rsp+0x10]
            0xffff87ff81874ef5      sub   rdx, qword gs:[0xffff880000020b70]
            0xffff87ff81874efd      jnz   0xffff87ff81874f6d
            0xffff87ff81874eff      add   rsp, 0x18
            0xffff87ff81874f03      pop   rbx
            0xffff87ff81874f04      pop   rbp
            0xffff87ff81874f05      pop   r12
            0xffff87ff81874f07      pop   r13
            0xffff87ff81874f09      pop   r14
            0xffff87ff81874f0b      ret
            0xffff87ff81874f0c      shr   rsi, 0x09
            0xffff87ff81874f10      lea   rcx, qword [rsp+0x08]
            0xffff87ff81874f15      lea   rdi, qword [rbp+0x38]
            0xffff87ff81874f19      lea   r8, qword [rsp+0x04]
            0xffff87ff81874f1e      lea   edx, qword [rbx*8]
            0xffff87ff81874f25      mov   r14, rsi
            0xffff87ff81874f28      call  0xffff87ff816df3e0
            0xffff87ff81874f2d      test  eax, eax
            0xffff87ff81874f2f      invalid
            0xffff87ff81874f30      invalid
            0xffff87ff81874f31      cmp   r12d, 0x01                   ; 1
            0xffff87ff81874f35      jnz   0xffff87ff81874f64
            0xffff87ff81874f37      mov   rax, qword [rsp+0x08]
            0xffff87ff81874f3c      mov   edx, 0x01
            0xffff87ff81874f41      sub   rax, r14
            0xffff87ff81874f44      shl   rax, 0x09
            0xffff87ff81874f48      add   rax, 0xfff
            0xffff87ff81874f4e      add   cl, al
            0xffff87ff81874f50      call  0xffff87ffc5969761
            0xffff87ff81874f55      ret   0x98eb
            0xffff87ff81874f58      mov   eax, dword [rbp+0x40]
            0xffff87ff81874f5b      test  eax, eax
            0xffff87ff81874f5d      jz    0xffff87ff81874edf
            0xffff87ff81874f5f      mov   rax, rbx
            0xffff87ff81874f62      jmp   0xffff87ff81874ef0
            0xffff87ff81874f64      mov   rax, 0xffffffffffffff7b
            0xffff87ff81874f6b      jmp   0xffff87ff81874ef0
            0xffff87ff81874f6d      call  0xffff87ff81d051b0
            0xffff87ff81874f72      nop   word [rax+rax*1], ax
            0xffff87ff81874f7d      nop   dword [rax], eax
            0xffff87ff81874f80      nop   dword [rax+rax*1], eax
            0xffff87ff81874f85      nop
            0xffff87ff81874f86      push  r15
            0xffff87ff81874f88      mov   r15, r8
            0xffff87ff81874f8b      push  r14
            0xffff87ff81874f8d      mov   r14d, ecx
            0xffff87ff81874f90      push  r13
            0xffff87ff81874f92      push  r12
            0xffff87ff81874f94      mov   r12, r9
            0xffff87ff81874f97      push  rbp
            0xffff87ff81874f98      mov   rbp, rdx
            0xffff87ff81874f9b      push  rbx
            0xffff87ff81874f9c      mov   rbx, rsi
            0xffff87ff81874f9f      call  0xffff87ff81878440
            0xffff87ff81874fa4      mov   rsi, rbx
            0xffff87ff81874fa7      mov   r9, r12
            0xffff87ff81874faa      mov   r8, r15
            0xffff87ff81874fad      mov   ecx, r14d
            0xffff87ff81874fb0      mov   rdx, rbp
            0xffff87ff81874fb3      mov   rdi, rax
            0xffff87ff81874fb6      mov   r13, rax
            0xffff87ff81874fb9      call  0xffff87ff81874e70
            0xffff87ff81874fbe      mov   rbx, rax
            0xffff87ff81874fc1      test  rax, rax
            0xffff87ff81874fc4      jle   0xffff87ff81874ffd
            0xffff87ff81874fc6      test  r12, r12
            0xffff87ff81874fc9      jz    0xffff87ff81874ffd
            0xffff87ff81874fcb      mov   rdi, qword [r13+0x120]
            0xffff87ff81874fd2      test  rdi, rdi
            0xffff87ff81874fd5      jz    0xffff87ff81874ffd
            0xffff87ff81874fd7      mov   rsi, 0xfffffffffffff         ; 4503599627370495
            0xffff87ff81874fe1      cmp   rbp, rax
            0xffff87ff81874fe4      mov   rdx, rbp
            0xffff87ff81874fe7      cmovnle rdx, rax
            0xffff87ff81874feb      and   rsi, qword [r12]
            0xffff87ff81874fef      call  0xffff87ff813611f0
            0xffff87ff81874ff4      movsxd rdx, eax
            0xffff87ff81874ff7      test  eax, eax
            0xffff87ff81874ff9      cmovnz rbx, rdx
            0xffff87ff81874ffd      mov   rax, rbx
            0xffff87ff81875000      pop   rbx
            0xffff87ff81875001      pop   rbp
            0xffff87ff81875002      pop   r12
            0xffff87ff81875004      pop   r13
            0xffff87ff81875006      pop   r14
            0xffff87ff81875008      pop   r15
            0xffff87ff8187500a      ret
            0xffff87ff8187500b      int3
            0xffff87ff8187500c      int3
            0xffff87ff8187500d      int3
            0xffff87ff8187500e      int3
            0xffff87ff8187500f      int3
            0xffff87ff81875010      nop   dword [rax+rax*1], eax
            0xffff87ff81875015      nop
            0xffff87ff81875016      movzx eax, word [0xffff87ff822567f4]


/tmp/user/text4k.bin:     file format binary


Disassembly of section .data:

0000000000000000 <.data>:
       0:	fc                   	cld    
       1:	0f 01 15 a0 2b 26 03 	lgdt   [rip+0x3262ba0]        # 0x3262ba8
       8:	b8 10 00 00 00       	mov    eax,0x10
       d:	8e d8                	mov    ds,eax
       f:	8e c0                	mov    es,eax
      11:	8e d0                	mov    ss,eax
      13:	bf 60 1b 26 03       	mov    edi,0x3261b60
      18:	89 de                	mov    esi,ebx
      1a:	8b 0d 10 14 34 03    	mov    ecx,DWORD PTR [rip+0x3341410]        # 0x3341430
      20:	c1 e9 02             	shr    ecx,0x2
      23:	f3 a5                	rep movs DWORD PTR es:[rdi],DWORD PTR ds:[rsi]
      25:	bc d0 6b 26 03       	mov    esp,0x3266bd0
      2a:	0f 20 e0             	mov    rax,cr4
      2d:	83 c8 20             	or     eax,0x20
      30:	0f 22 e0             	mov    cr4,rax
      33:	b9 80 00 00 c0       	mov    ecx,0xc0000080
      38:	0f 32                	rdmsr  
      3a:	0f ba e8 08          	bts    eax,0x8
      3e:	0f 30                	wrmsr  
      40:	b8 00 00 a1 02       	mov    eax,0x2a10000
      45:	0f 22 d8             	mov    cr3,rax
      48:	b8 01 00 00 80       	mov    eax,0x80000001
      4d:	0f 22 c0             	mov    cr0,rax
      50:	ea                   	(bad)  
      51:	57                   	push   rdi
      52:	00 00                	add    BYTE PTR [rax],al
      54:	01 08                	add    DWORD PTR [rax],ecx
      56:	00 b9 01 01 00 c0    	add    BYTE PTR [rcx-0x3ffffeff],bh
      5c:	48 c7 c0 00 30 1b 83 	mov    rax,0xffffffff831b3000
      63:	99                   	cdq    
      64:	0f 30                	wrmsr  
      66:	48 8d 3d 93 ff ff ff 	lea    rdi,[rip+0xffffffffffffff93]        # 0x0
      6d:	e8 9e 86 1f 02       	call   0x21f8710
      72:	48 b8 7e 00 00 81 ff 	movabs rax,0xffffffff8100007e
      79:	ff ff ff 
      7c:	ff e0                	jmp    rax
      7e:	e8 ed 86 1f 02       	call   0x21f8770
      83:	48 c7 c6 a0 1b 26 03 	mov    rsi,0x3261ba0
      8a:	48 c7 c0 a0 00 00 01 	mov    rax,0x10000a0
      91:	ff e0                	jmp    rax
      93:	cc                   	int3   
      94:	cc                   	int3   
      95:	cc                   	int3   
      96:	cc                   	int3   
      97:	cc                   	int3   
      98:	cc                   	int3   
      99:	cc                   	int3   
      9a:	cc                   	int3   
      9b:	cc                   	int3   
      9c:	cc                   	int3   
      9d:	cc                   	int3   
      9e:	cc                   	int3   
      9f:	cc                   	int3   
      a0:	49 89 f7             	mov    r15,rsi
      a3:	48 8d 25 ae 3e a0 01 	lea    rsp,[rip+0x1a03eae]        # 0x1a03f58
      aa:	b9 01 01 00 c0       	mov    ecx,0xc0000101
      af:	48 ba 00 30 1b 83 ff 	movabs rdx,0xffffffff831b3000
      b6:	ff ff ff 
      b9:	48 b8 00 00 00 00 00 	movabs rax,0x0
      c0:	00 00 00 
      c3:	48 29 c2             	sub    rdx,rax
      c6:	48 89 15 b3 dc 34 01 	mov    QWORD PTR [rip+0x134dcb3],rdx        # 0x134dd80
      cd:	89 d0                	mov    eax,edx
      cf:	48 c1 ea 20          	shr    rdx,0x20
      d3:	0f 30                	wrmsr  
      d5:	48 8b 15 a4 dc 34 01 	mov    rdx,QWORD PTR [rip+0x134dca4]        # 0x134dd80
      dc:	65 48 89 15 a4 99 01 	mov    QWORD PTR gs:[rip+0x7f0199a4],rdx        # 0x7f019a88
      e3:	7f 
      e4:	48 8d 3d 15 ff ff ff 	lea    rdi,[rip+0xffffffffffffff15]        # 0x0
      eb:	e8 90 10 00 00       	call   0x1180
      f0:	48 ba 00 30 1b 83 ff 	movabs rdx,0xffffffff831b3000
      f7:	ff ff ff 
      fa:	48 b8 00 00 00 00 00 	movabs rax,0x0
     101:	00 00 00 
     104:	48 29 c2             	sub    rdx,rax
     107:	48 89 15 72 dc 34 01 	mov    QWORD PTR [rip+0x134dc72],rdx        # 0x134dd80
     10e:	65 48 89 15 72 99 01 	mov    QWORD PTR gs:[rip+0x7f019972],rdx        # 0x7f019a88
     115:	7f 
     116:	e8 05 0f 00 00       	call   0x1020
     11b:	6a 10                	push   0x10
     11d:	48 8d 05 03 00 00 00 	lea    rax,[rip+0x3]        # 0x127
     124:	50                   	push   rax
     125:	48 cb                	retfq  
     127:	4c 89 ff             	mov    rdi,r15
     12a:	e8 21 1a 00 00       	call   0x1b50
     12f:	e8 dc 01 00 00       	call   0x310
     134:	48 8d 3d c5 fe ff ff 	lea    rdi,[rip+0xfffffffffffffec5]        # 0x0
     13b:	4c 89 fe             	mov    rsi,r15
     13e:	e8 ad 0b 00 00       	call   0xcf0
     143:	48 8b 3d 66 c4 34 01 	mov    rdi,QWORD PTR [rip+0x134c466]        # 0x134c5b0
     14a:	48 b9 00 e0 26 83 ff 	movabs rcx,0xffffffff8326e000
     151:	ff ff ff 
     154:	48 29 f9             	sub    rcx,rdi
     157:	48 01 c8             	add    rax,rcx
     15a:	eb 2a                	jmp    0x186
     15c:	0f 1f 40 00          	nop    DWORD PTR [rax+0x0]
     160:	e8 ab 01 00 00       	call   0x310
     165:	4d 31 ff             	xor    r15,r15
     168:	48 8b 05 69 91 a2 01 	mov    rax,QWORD PTR [rip+0x1a29169]        # 0x1a292d8
     16f:	48 8b 3d 3a c4 34 01 	mov    rdi,QWORD PTR [rip+0x134c43a]        # 0x134c5b0
     176:	48 b9 00 00 a1 82 ff 	movabs rcx,0xffffffff82a10000
     17d:	ff ff ff 
     180:	48 29 f9             	sub    rcx,rdi
     183:	48 01 c8             	add    rax,rcx
     186:	0f 20 e1             	mov    rcx,cr4
     189:	83 e1 40             	and    ecx,0x40
     18c:	81 c9 a0 00 00 00    	or     ecx,0xa0
     192:	0f 22 e1             	mov    cr4,rcx
     195:	48 03 05 74 7e a1 01 	add    rax,QWORD PTR [rip+0x1a17e74]        # 0x1a18010
     19c:	48 89 c7             	mov    rdi,rax
     19f:	e8 6c 02 00 00       	call   0x410
     1a4:	0f 22 d8             	mov    cr3,rax
     1a7:	0f 20 e1             	mov    rcx,cr4
     1aa:	48 89 c8             	mov    rax,rcx
     1ad:	48 81 f1 80 00 00 00 	xor    rcx,0x80
     1b4:	0f 22 e1             	mov    cr4,rcx
     1b7:	0f 22 e0             	mov    cr4,rax
     1ba:	48 b8 c6 01 00 81 ff 	movabs rax,0xffffffff810001c6
     1c1:	ff ff ff 
     1c4:	ff e0                	jmp    rax
     1c6:	8b 0d 34 7e a1 01    	mov    ecx,DWORD PTR [rip+0x1a17e34]        # 0x1a18000
     1cc:	f7 c1 00 00 00 80    	test   ecx,0x80000000
     1d2:	75 08                	jne    0x1dc
     1d4:	81 e1 ff ff ff 00    	and    ecx,0xffffff
     1da:	eb 63                	jmp    0x23f
     1dc:	b9 1b 00 00 00       	mov    ecx,0x1b
     1e1:	0f 32                	rdmsr  
     1e3:	a9 00 04 00 00       	test   eax,0x400
     1e8:	75 24                	jne    0x20e
     1ea:	83 3d ef 18 5c 02 00 	cmp    DWORD PTR [rip+0x25c18ef],0x0        # 0x25c1ae0
     1f1:	74 09                	je     0x1fc
     1f3:	0d 00 04 00 00       	or     eax,0x400
     1f8:	0f 30                	wrmsr  
     1fa:	eb 12                	jmp    0x20e
     1fc:	48 8b 0d 1d e3 34 01 	mov    rcx,QWORD PTR [rip+0x134e31d]        # 0x134e520
     203:	48 83 c1 20          	add    rcx,0x20
     207:	8b 01                	mov    eax,DWORD PTR [rcx]
     209:	c1 e8 18             	shr    eax,0x18
     20c:	eb 07                	jmp    0x215
     20e:	b9 02 08 00 00       	mov    ecx,0x802
     213:	0f 32                	rdmsr  
     215:	48 31 c9             	xor    rcx,rcx
     218:	48 8d 1d 81 87 a1 01 	lea    rbx,[rip+0x1a18781]        # 0x1a189a0
     21f:	3b 04 8b             	cmp    eax,DWORD PTR [rbx+rcx*4]
     222:	74 1b                	je     0x23f
     224:	ff c1                	inc    ecx
     226:	3b 0d 04 32 b7 01    	cmp    ecx,DWORD PTR [rip+0x1b73204]        # 0x1b73430
     22c:	72 f1                	jb     0x21f
     22e:	48 8b 05 c3 0f b2 01 	mov    rax,QWORD PTR [rip+0x1b20fc3]        # 0x1b211f8
     235:	c7 00 00 00 00 00    	mov    DWORD PTR [rax],0x0
     23b:	fa                   	cli    
     23c:	f4                   	hlt    
     23d:	eb fc                	jmp    0x23b
     23f:	48 8d 15 3a db 34 01 	lea    rdx,[rip+0x134db3a]        # 0x134dd80
     246:	48 8b 14 ca          	mov    rdx,QWORD PTR [rdx+rcx*8]
     24a:	48 8d 05 2f 1d 03 7f 	lea    rax,[rip+0x7f031d2f]        # 0x7f031f80
     251:	48 8b 04 02          	mov    rax,QWORD PTR [rdx+rax*1]
     255:	48 8b a0 d8 0b 00 00 	mov    rsp,QWORD PTR [rax+0xbd8]
     25c:	48 8b 05 95 0f b2 01 	mov    rax,QWORD PTR [rip+0x1b20f95]        # 0x1b211f8
     263:	48 85 c0             	test   rax,rax
     266:	74 06                	je     0x26e
     268:	c7 00 00 00 00 00    	mov    DWORD PTR [rax],0x0
     26e:	48 83 ec 10          	sub    rsp,0x10
     272:	66 c7 04 24 7f 00    	mov    WORD PTR [rsp],0x7f
     278:	48 8d 05 81 9d 00 7f 	lea    rax,[rip+0x7f009d81]        # 0x7f00a000
     27f:	48 01 d0             	add    rax,rdx
     282:	48 89 44 24 02       	mov    QWORD PTR [rsp+0x2],rax
     287:	0f 01 14 24          	lgdt   [rsp]
     28b:	48 83 c4 10          	add    rsp,0x10
     28f:	31 c0                	xor    eax,eax
     291:	8e d8                	mov    ds,eax
     293:	8e d0                	mov    ss,eax
     295:	8e c0                	mov    es,eax
     297:	8e e0                	mov    fs,eax
     299:	8e e8                	mov    gs,eax
     29b:	b9 01 01 00 c0       	mov    ecx,0xc0000101
     2a0:	89 d0                	mov    eax,edx
     2a2:	48 c1 ea 20          	shr    rdx,0x20
     2a6:	0f 30                	wrmsr  
     2a8:	e8 63 9d 02 00       	call   0x2a010
     2ad:	b8 01 00 00 80       	mov    eax,0x80000001
     2b2:	0f a2                	cpuid  
     2b4:	89 d7                	mov    edi,edx
     2b6:	b9 80 00 00 c0       	mov    ecx,0xc0000080
     2bb:	0f 32                	rdmsr  
     2bd:	89 c2                	mov    edx,eax
     2bf:	0f ba e8 00          	bts    eax,0x0
     2c3:	0f ba e7 14          	bt     edi,0x14
     2c7:	73 0d                	jae    0x2d6
     2c9:	0f ba e8 0b          	bts    eax,0xb
     2cd:	48 0f ba 2d 52 7d a1 	bts    QWORD PTR [rip+0x1a17d52],0x3f        # 0x1a18028
     2d4:	01 3f 
     2d6:	39 d0                	cmp    eax,edx
     2d8:	74 04                	je     0x2de
     2da:	31 d2                	xor    edx,edx
     2dc:	0f 30                	wrmsr  
     2de:	b8 33 00 05 80       	mov    eax,0x80050033
     2e3:	0f 22 c0             	mov    cr0,rax
     2e6:	6a 00                	push   0x0
     2e8:	9d                   	popf   
     2e9:	4c 89 ff             	mov    rdi,r15
     2ec:	48 b8 05 03 00 81 ff 	movabs rax,0xffffffff81000305
     2f3:	ff ff ff 
     2f6:	50                   	push   rax
     2f7:	31 ed                	xor    ebp,ebp
     2f9:	48 8b 05 e8 0e b2 01 	mov    rax,QWORD PTR [rip+0x1b20ee8]        # 0x1b211e8
     300:	6a 10                	push   0x10
     302:	50                   	push   rax
     303:	48 cb                	retfq  
     305:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     30c:	00 00 00 00 
     310:	9c                   	pushf  
     311:	6a 00                	push   0x0
     313:	9d                   	popf   
     314:	b8 00 00 00 00       	mov    eax,0x0
     319:	0f a2                	cpuid  
     31b:	83 f8 01             	cmp    eax,0x1
     31e:	0f 82 d2 00 00 00    	jb     0x3f6
     324:	66 31 ff             	xor    di,di
     327:	81 fb 41 75 74 68    	cmp    ebx,0x68747541
     32d:	75 16                	jne    0x345
     32f:	81 fa 65 6e 74 69    	cmp    edx,0x69746e65
     335:	75 0e                	jne    0x345
     337:	81 f9 63 41 4d 44    	cmp    ecx,0x444d4163
     33d:	75 06                	jne    0x345
     33f:	66 bf 01 00          	mov    di,0x1
     343:	eb 4d                	jmp    0x392
     345:	81 fb 47 65 6e 75    	cmp    ebx,0x756e6547
     34b:	75 45                	jne    0x392
     34d:	81 fa 69 6e 65 49    	cmp    edx,0x49656e69
     353:	75 3d                	jne    0x392
     355:	81 f9 6e 74 65 6c    	cmp    ecx,0x6c65746e
     35b:	75 35                	jne    0x392
     35d:	b8 01 00 00 00       	mov    eax,0x1
     362:	0f a2                	cpuid  
     364:	89 c1                	mov    ecx,eax
     366:	25 00 0f f0 0f       	and    eax,0xff00f00
     36b:	c1 e8 08             	shr    eax,0x8
     36e:	83 f8 06             	cmp    eax,0x6
     371:	77 10                	ja     0x383
     373:	72 1d                	jb     0x392
     375:	81 e1 f0 00 0f 00    	and    ecx,0xf00f0
     37b:	c1 e9 04             	shr    ecx,0x4
     37e:	83 f9 0d             	cmp    ecx,0xd
     381:	72 0f                	jb     0x392
     383:	b9 a0 01 00 00       	mov    ecx,0x1a0
     388:	0f 32                	rdmsr  
     38a:	0f ba f2 02          	btr    edx,0x2
     38e:	73 02                	jae    0x392
     390:	0f 30                	wrmsr  
     392:	b8 01 00 00 00       	mov    eax,0x1
     397:	0f a2                	cpuid  
     399:	81 e2 61 81 00 07    	and    edx,0x7008161
     39f:	81 f2 61 81 00 07    	xor    edx,0x7008161
     3a5:	75 4f                	jne    0x3f6
     3a7:	b8 00 00 00 80       	mov    eax,0x80000000
     3ac:	0f a2                	cpuid  
     3ae:	3d 01 00 00 80       	cmp    eax,0x80000001
     3b3:	72 41                	jb     0x3f6
     3b5:	b8 01 00 00 80       	mov    eax,0x80000001
     3ba:	0f a2                	cpuid  
     3bc:	81 e2 00 00 00 20    	and    edx,0x20000000
     3c2:	81 f2 00 00 00 20    	xor    edx,0x20000000
     3c8:	75 2c                	jne    0x3f6
     3ca:	b8 01 00 00 00       	mov    eax,0x1
     3cf:	0f a2                	cpuid  
     3d1:	81 e2 00 00 00 06    	and    edx,0x6000000
     3d7:	81 fa 00 00 00 06    	cmp    edx,0x6000000
     3dd:	74 1e                	je     0x3fd
     3df:	66 85 ff             	test   di,di
     3e2:	74 12                	je     0x3f6
     3e4:	b9 15 00 01 c0       	mov    ecx,0xc0010015
     3e9:	0f 32                	rdmsr  
     3eb:	0f ba f0 0f          	btr    eax,0xf
     3ef:	0f 30                	wrmsr  
     3f1:	66 31 ff             	xor    di,di
     3f4:	eb d4                	jmp    0x3ca
     3f6:	9d                   	popf   
     3f7:	b8 01 00 00 00       	mov    eax,0x1
     3fc:	c3                   	ret    
     3fd:	9d                   	popf   
     3fe:	31 c0                	xor    eax,eax
     400:	c3                   	ret    
     401:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     408:	00 00 00 00 
     40c:	0f 1f 40 00          	nop    DWORD PTR [rax+0x0]
     410:	48 8b 35 c1 8e a2 01 	mov    rsi,QWORD PTR [rip+0x1a28ec1]        # 0x1a292d8
     417:	48 85 f6             	test   rsi,rsi
     41a:	74 4b                	je     0x467
     41c:	48 8b 35 ad 8e a2 01 	mov    rsi,QWORD PTR [rip+0x1a28ead]        # 0x1a292d0
     423:	48 85 f6             	test   rsi,rsi
     426:	74 3f                	je     0x467
     428:	0f 20 e6             	mov    rsi,cr4
     42b:	48 89 f2             	mov    rdx,rsi
     42e:	48 81 e2 7f ff ff ff 	and    rdx,0xffffffffffffff7f
     435:	0f 22 e2             	mov    cr4,rdx
     438:	48 0f c7 f2          	rdrand rdx
     43c:	73 fa                	jae    0x438
     43e:	48 89 15 83 8e a2 01 	mov    QWORD PTR [rip+0x1a28e83],rdx        # 0x1a292c8
     445:	0f 20 d9             	mov    rcx,cr3
     448:	0f 22 df             	mov    cr3,rdi
     44b:	48 39 15 76 8e a2 01 	cmp    QWORD PTR [rip+0x1a28e76],rdx        # 0x1a292c8
     452:	0f 22 d9             	mov    cr3,rcx
     455:	0f 22 e6             	mov    cr4,rsi
     458:	74 0d                	je     0x467
     45a:	48 31 e4             	xor    rsp,rsp
     45d:	48 81 ec 00 10 00 00 	sub    rsp,0x1000
     464:	f4                   	hlt    
     465:	eb fd                	jmp    0x464
     467:	48 89 f8             	mov    rax,rdi
     46a:	c3                   	ret    
     46b:	0f 1f 44 00 00       	nop    DWORD PTR [rax+rax*1+0x0]
     470:	65 48 8b 0d 08 1b 03 	mov    rcx,QWORD PTR gs:[rip+0x7f031b08]        # 0x7f031f80
     477:	7f 
     478:	48 8b a1 d8 0b 00 00 	mov    rsp,QWORD PTR [rcx+0xbd8]
     47f:	e9 68 fe ff ff       	jmp    0x2ec
     484:	57                   	push   rdi
     485:	56                   	push   rsi
     486:	52                   	push   rdx
     487:	51                   	push   rcx
     488:	50                   	push   rax
     489:	41 50                	push   r8
     48b:	41 51                	push   r9
     48d:	41 52                	push   r10
     48f:	41 53                	push   r11
     491:	53                   	push   rbx
     492:	55                   	push   rbp
     493:	41 54                	push   r12
     495:	41 55                	push   r13
     497:	41 56                	push   r14
     499:	41 57                	push   r15
     49b:	31 f6                	xor    esi,esi
     49d:	31 d2                	xor    edx,edx
     49f:	31 c9                	xor    ecx,ecx
     4a1:	45 31 c0             	xor    r8d,r8d
     4a4:	45 31 c9             	xor    r9d,r9d
     4a7:	45 31 d2             	xor    r10d,r10d
     4aa:	45 31 db             	xor    r11d,r11d
     4ad:	31 db                	xor    ebx,ebx
     4af:	31 ed                	xor    ebp,ebp
     4b1:	45 31 e4             	xor    r12d,r12d
     4b4:	45 31 ed             	xor    r13d,r13d
     4b7:	45 31 f6             	xor    r14d,r14d
     4ba:	45 31 ff             	xor    r15d,r15d
     4bd:	48 89 e7             	mov    rdi,rsp
     4c0:	48 8b 74 24 78       	mov    rsi,QWORD PTR [rsp+0x78]
     4c5:	48 8b 05 24 0d b2 01 	mov    rax,QWORD PTR [rip+0x1b20d24]        # 0x1b211f0
     4cc:	ff d0                	call   rax
     4ce:	41 5f                	pop    r15
     4d0:	41 5e                	pop    r14
     4d2:	41 5d                	pop    r13
     4d4:	41 5c                	pop    r12
     4d6:	5d                   	pop    rbp
     4d7:	5b                   	pop    rbx
     4d8:	41 5b                	pop    r11
     4da:	41 5a                	pop    r10
     4dc:	41 59                	pop    r9
     4de:	41 58                	pop    r8
     4e0:	58                   	pop    rax
     4e1:	59                   	pop    rcx
     4e2:	5a                   	pop    rdx
     4e3:	5e                   	pop    rsi
     4e4:	5f                   	pop    rdi
     4e5:	48 83 c4 08          	add    rsp,0x8
     4e9:	48 cf                	iretq  
     4eb:	cc                   	int3   
     4ec:	cc                   	int3   
     4ed:	cc                   	int3   
     4ee:	cc                   	int3   
     4ef:	cc                   	int3   
     4f0:	89 f8                	mov    eax,edi
     4f2:	89 f6                	mov    esi,esi
     4f4:	b9 30 01 01 c0       	mov    ecx,0xc0010130
     4f9:	31 d2                	xor    edx,edx
     4fb:	48 c1 e0 0c          	shl    rax,0xc
     4ff:	48 c1 e6 10          	shl    rsi,0x10
     503:	48 09 f0             	or     rax,rsi
     506:	80 cc 01             	or     ah,0x1
     509:	0f 30                	wrmsr  
     50b:	f3 0f 01 d9          	vmgexit 
     50f:	f4                   	hlt    
     510:	eb fd                	jmp    0x50f
     512:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     519:	00 00 00 00 
     51d:	0f 1f 00             	nop    DWORD PTR [rax]
     520:	41 56                	push   r14
     522:	48 c1 e2 0c          	shl    rdx,0xc
     526:	48 81 e7 00 f0 ff ff 	and    rdi,0xfffffffffffff000
     52d:	41 55                	push   r13
     52f:	41 54                	push   r12
     531:	55                   	push   rbp
     532:	53                   	push   rbx
     533:	48 89 f3             	mov    rbx,rsi
     536:	48 81 e3 00 f0 ff ff 	and    rbx,0xfffffffffffff000
     53d:	4c 8d 14 1a          	lea    r10,[rdx+rbx*1]
     541:	4c 39 d3             	cmp    rbx,r10
     544:	0f 83 af 00 00 00    	jae    0x5f9
     54a:	41 89 c9             	mov    r9d,ecx
     54d:	49 89 fe             	mov    r14,rdi
     550:	49 89 fc             	mov    r12,rdi
     553:	48 89 de             	mov    rsi,rbx
     556:	4c 89 cd             	mov    rbp,r9
     559:	49 29 de             	sub    r14,rbx
     55c:	45 31 db             	xor    r11d,r11d
     55f:	41 b8 30 01 01 c0    	mov    r8d,0xc0010130
     565:	48 b8 00 00 00 00 00 	movabs rax,0xf0000000000000
     56c:	00 f0 00 
     56f:	48 c1 e5 34          	shl    rbp,0x34
     573:	49 bd 00 f0 ff ff ff 	movabs r13,0xffffffffff000
     57a:	ff 0f 00 
     57d:	48 21 c5             	and    rbp,rax
     580:	4a 8d 3c 36          	lea    rdi,[rsi+r14*1]
     584:	41 83 f9 02          	cmp    r9d,0x2
     588:	75 1b                	jne    0x5a5
     58a:	48 89 f8             	mov    rax,rdi
     58d:	44 89 d9             	mov    ecx,r11d
     590:	44 89 da             	mov    edx,r11d
     593:	f2 0f 01 ff          	pvalidate 
     597:	0f 82 9d 00 00 00    	jb     0x63a
     59d:	85 c0                	test   eax,eax
     59f:	0f 85 9a 00 00 00    	jne    0x63f
     5a5:	48 89 f2             	mov    rdx,rsi
     5a8:	44 89 c1             	mov    ecx,r8d
     5ab:	4c 21 ea             	and    rdx,r13
     5ae:	48 09 ea             	or     rdx,rbp
     5b1:	48 89 d0             	mov    rax,rdx
     5b4:	48 c1 ea 20          	shr    rdx,0x20
     5b8:	48 83 c8 14          	or     rax,0x14
     5bc:	0f 30                	wrmsr  
     5be:	f3 0f 01 d9          	vmgexit 
     5c2:	0f 32                	rdmsr  
     5c4:	48 89 d1             	mov    rcx,rdx
     5c7:	48 c1 e1 20          	shl    rcx,0x20
     5cb:	48 09 c1             	or     rcx,rax
     5ce:	25 ff 0f 00 00       	and    eax,0xfff
     5d3:	48 83 f8 15          	cmp    rax,0x15
     5d7:	0f 85 81 00 00 00    	jne    0x65e
     5dd:	48 c1 e9 20          	shr    rcx,0x20
     5e1:	0f 85 96 00 00 00    	jne    0x67d
     5e7:	41 83 f9 01          	cmp    r9d,0x1
     5eb:	74 15                	je     0x602
     5ed:	48 81 c6 00 10 00 00 	add    rsi,0x1000
     5f4:	4c 39 d6             	cmp    rsi,r10
     5f7:	72 87                	jb     0x580
     5f9:	5b                   	pop    rbx
     5fa:	5d                   	pop    rbp
     5fb:	41 5c                	pop    r12
     5fd:	41 5d                	pop    r13
     5ff:	41 5e                	pop    r14
     601:	c3                   	ret    
     602:	31 c9                	xor    ecx,ecx
     604:	ba 01 00 00 00       	mov    edx,0x1
     609:	48 89 f8             	mov    rax,rdi
     60c:	f2 0f 01 ff          	pvalidate 
     610:	89 c2                	mov    edx,eax
     612:	0f 82 9e 00 00 00    	jb     0x6b6
     618:	85 c0                	test   eax,eax
     61a:	0f 85 9b 00 00 00    	jne    0x6bb
     620:	48 81 c6 00 10 00 00 	add    rsi,0x1000
     627:	4c 39 d6             	cmp    rsi,r10
     62a:	73 cd                	jae    0x5f9
     62c:	4c 89 e7             	mov    rdi,r12
     62f:	48 29 df             	sub    rdi,rbx
     632:	48 01 f7             	add    rdi,rsi
     635:	e9 6b ff ff ff       	jmp    0x5a5
     63a:	b8 ff 00 00 00       	mov    eax,0xff
     63f:	89 c2                	mov    edx,eax
     641:	48 8d 3d 20 40 1c 01 	lea    rdi,[rip+0x11c4020]        # 0x11c4668
     648:	e8 c3 e9 0d 00       	call   0xdf010
     64d:	0f 0b                	ud2    
     64f:	be 01 00 00 00       	mov    esi,0x1
     654:	bf 01 00 00 00       	mov    edi,0x1
     659:	e8 92 fe ff ff       	call   0x4f0
     65e:	89 c6                	mov    esi,eax
     660:	48 8d 3d f1 40 1c 01 	lea    rdi,[rip+0x11c40f1]        # 0x11c4758
     667:	e8 a4 e9 0d 00       	call   0xdf010
     66c:	0f 0b                	ud2    
     66e:	be 01 00 00 00       	mov    esi,0x1
     673:	bf 01 00 00 00       	mov    edi,0x1
     678:	e8 73 fe ff ff       	call   0x4f0
     67d:	41 83 f9 01          	cmp    r9d,0x1
     681:	48 8d 15 3d 46 1c 01 	lea    rdx,[rip+0x11c463d]        # 0x11c4cc5
     688:	48 8d 05 3e 46 1c 01 	lea    rax,[rip+0x11c463e]        # 0x11c4ccd
     68f:	48 0f 44 c2          	cmove  rax,rdx
     693:	48 8d 3d de 40 1c 01 	lea    rdi,[rip+0x11c40de]        # 0x11c4778
     69a:	48 89 f2             	mov    rdx,rsi
     69d:	48 89 c6             	mov    rsi,rax
     6a0:	e8 6b e9 0d 00       	call   0xdf010
     6a5:	0f 0b                	ud2    
     6a7:	be 01 00 00 00       	mov    esi,0x1
     6ac:	bf 01 00 00 00       	mov    edi,0x1
     6b1:	e8 3a fe ff ff       	call   0x4f0
     6b6:	ba ff 00 00 00       	mov    edx,0xff
     6bb:	48 8d 3d a6 3f 1c 01 	lea    rdi,[rip+0x11c3fa6]        # 0x11c4668
     6c2:	e8 49 e9 0d 00       	call   0xdf010
     6c7:	0f 0b                	ud2    
     6c9:	eb 84                	jmp    0x64f
     6cb:	0f 1f 44 00 00       	nop    DWORD PTR [rax+rax*1+0x0]
     6d0:	53                   	push   rbx
     6d1:	49 89 f8             	mov    r8,rdi
     6d4:	48 83 ec 20          	sub    rsp,0x20
     6d8:	8b 3d a2 e5 34 01    	mov    edi,DWORD PTR [rip+0x134e5a2]        # 0x134ec80
     6de:	65 48 8b 05 8a 04 02 	mov    rax,QWORD PTR gs:[rip+0x7f02048a]        # 0x7f020b70
     6e5:	7f 
     6e6:	48 89 44 24 18       	mov    QWORD PTR [rsp+0x18],rax
     6eb:	31 c0                	xor    eax,eax
     6ed:	85 ff                	test   edi,edi
     6ef:	0f 84 a9 03 00 00    	je     0xa9e
     6f5:	8b 02                	mov    eax,DWORD PTR [rdx]
     6f7:	49 89 f1             	mov    r9,rsi
     6fa:	be 90 a8 95 e1       	mov    esi,0xe195a890
     6ff:	31 c9                	xor    ecx,ecx
     701:	48 89 d3             	mov    rbx,rdx
     704:	48 8d 15 85 e5 34 01 	lea    rdx,[rip+0x134e585]        # 0x134ec90
     70b:	48 0f a3 c6          	bt     rsi,rax
     70f:	41 0f 92 c2          	setb   r10b
     713:	8b 32                	mov    esi,DWORD PTR [rdx]
     715:	39 c6                	cmp    esi,eax
     717:	0f 85 47 01 00 00    	jne    0x864
     71d:	83 f8 1f             	cmp    eax,0x1f
     720:	0f 87 25 01 00 00    	ja     0x84b
     726:	83 f8 03             	cmp    eax,0x3
     729:	76 09                	jbe    0x734
     72b:	45 84 d2             	test   r10b,r10b
     72e:	0f 85 22 01 00 00    	jne    0x856
     734:	83 fe 0d             	cmp    esi,0xd
     737:	75 23                	jne    0x75c
     739:	83 7a 04 01          	cmp    DWORD PTR [rdx+0x4],0x1
     73d:	77 1d                	ja     0x75c
     73f:	48 8b 72 08          	mov    rsi,QWORD PTR [rdx+0x8]
     743:	48 83 e6 fd          	and    rsi,0xfffffffffffffffd
     747:	48 83 fe 01          	cmp    rsi,0x1
     74b:	0f 85 13 01 00 00    	jne    0x864
     751:	48 83 7a 10 00       	cmp    QWORD PTR [rdx+0x10],0x0
     756:	0f 85 08 01 00 00    	jne    0x864
     75c:	48 63 c9             	movsxd rcx,ecx
     75f:	48 8d 35 1a e5 34 01 	lea    rsi,[rip+0x134e51a]        # 0x134ec80
     766:	48 8d 14 49          	lea    rdx,[rcx+rcx*2]
     76a:	48 c1 e2 04          	shl    rdx,0x4
     76e:	48 01 f2             	add    rdx,rsi
     771:	44 8b 52 28          	mov    r10d,DWORD PTR [rdx+0x28]
     775:	44 89 53 08          	mov    DWORD PTR [rbx+0x8],r10d
     779:	8b 52 2c             	mov    edx,DWORD PTR [rdx+0x2c]
     77c:	89 53 0c             	mov    DWORD PTR [rbx+0xc],edx
     77f:	48 8d 54 49 03       	lea    rdx,[rcx+rcx*2+0x3]
     784:	48 c1 e2 04          	shl    rdx,0x4
     788:	48 01 f2             	add    rdx,rsi
     78b:	8b 0a                	mov    ecx,DWORD PTR [rdx]
     78d:	89 4b 10             	mov    DWORD PTR [rbx+0x10],ecx
     790:	8b 52 04             	mov    edx,DWORD PTR [rdx+0x4]
     793:	89 53 14             	mov    DWORD PTR [rbx+0x14],edx
     796:	48 8b 13             	mov    rdx,QWORD PTR [rbx]
     799:	48 89 14 24          	mov    QWORD PTR [rsp],rdx
     79d:	48 8b 53 08          	mov    rdx,QWORD PTR [rbx+0x8]
     7a1:	48 89 54 24 08       	mov    QWORD PTR [rsp+0x8],rdx
     7a6:	48 8b 53 10          	mov    rdx,QWORD PTR [rbx+0x10]
     7aa:	48 89 54 24 10       	mov    QWORD PTR [rsp+0x10],rdx
     7af:	83 f8 0b             	cmp    eax,0xb
     7b2:	0f 84 16 02 00 00    	je     0x9ce
     7b8:	83 f8 0b             	cmp    eax,0xb
     7bb:	76 61                	jbe    0x81e
     7bd:	83 f8 0d             	cmp    eax,0xd
     7c0:	0f 84 63 01 00 00    	je     0x929
     7c6:	3d 1e 00 00 80       	cmp    eax,0x8000001e
     7cb:	75 36                	jne    0x803
     7cd:	4d 85 c0             	test   r8,r8
     7d0:	0f 84 2b 02 00 00    	je     0xa01
     7d6:	48 89 e2             	mov    rdx,rsp
     7d9:	4c 89 ce             	mov    rsi,r9
     7dc:	4c 89 c7             	mov    rdi,r8
     7df:	e8 1c d1 06 00       	call   0x6d900
     7e4:	85 c0                	test   eax,eax
     7e6:	0f 85 c1 02 00 00    	jne    0xaad
     7ec:	8b 44 24 08          	mov    eax,DWORD PTR [rsp+0x8]
     7f0:	89 43 08             	mov    DWORD PTR [rbx+0x8],eax
     7f3:	0f b6 44 24 0c       	movzx  eax,BYTE PTR [rsp+0xc]
     7f8:	88 43 0c             	mov    BYTE PTR [rbx+0xc],al
     7fb:	0f b6 44 24 10       	movzx  eax,BYTE PTR [rsp+0x10]
     800:	88 43 10             	mov    BYTE PTR [rbx+0x10],al
     803:	31 c0                	xor    eax,eax
     805:	48 8b 54 24 18       	mov    rdx,QWORD PTR [rsp+0x18]
     80a:	65 48 2b 15 5e 03 02 	sub    rdx,QWORD PTR gs:[rip+0x7f02035e]        # 0x7f020b70
     811:	7f 
     812:	0f 85 90 02 00 00    	jne    0xaa8
     818:	48 83 c4 20          	add    rsp,0x20
     81c:	5b                   	pop    rbx
     81d:	c3                   	ret    
     81e:	83 f8 01             	cmp    eax,0x1
     821:	0f 84 ad 00 00 00    	je     0x8d4
     827:	83 f8 07             	cmp    eax,0x7
     82a:	75 d7                	jne    0x803
     82c:	8b 43 10             	mov    eax,DWORD PTR [rbx+0x10]
     82f:	83 e0 ef             	and    eax,0xffffffef
     832:	89 43 10             	mov    DWORD PTR [rbx+0x10],eax
     835:	0f 20 e1             	mov    rcx,cr4
     838:	89 c2                	mov    edx,eax
     83a:	83 ca 10             	or     edx,0x10
     83d:	f7 c1 00 00 40 00    	test   ecx,0x400000
     843:	0f 45 c2             	cmovne eax,edx
     846:	89 43 10             	mov    DWORD PTR [rbx+0x10],eax
     849:	eb b8                	jmp    0x803
     84b:	3d 1d 00 00 80       	cmp    eax,0x8000001d
     850:	0f 85 de fe ff ff    	jne    0x734
     856:	44 8b 5b 04          	mov    r11d,DWORD PTR [rbx+0x4]
     85a:	44 39 5a 04          	cmp    DWORD PTR [rdx+0x4],r11d
     85e:	0f 84 d0 fe ff ff    	je     0x734
     864:	83 c1 01             	add    ecx,0x1
     867:	48 83 c2 30          	add    rdx,0x30
     86b:	39 f9                	cmp    ecx,edi
     86d:	0f 85 a0 fe ff ff    	jne    0x713
     873:	39 05 ef e3 34 01    	cmp    DWORD PTR [rip+0x134e3ef],eax        # 0x134ec68
     879:	48 c7 43 08 00 00 00 	mov    QWORD PTR [rbx+0x8],0x0
     880:	00 
     881:	48 c7 43 10 00 00 00 	mov    QWORD PTR [rbx+0x10],0x0
     888:	00 
     889:	0f 83 07 ff ff ff    	jae    0x796
     88f:	3d ff ff ff 3f       	cmp    eax,0x3fffffff
     894:	0f 86 69 ff ff ff    	jbe    0x803
     89a:	39 05 c4 e3 34 01    	cmp    DWORD PTR [rip+0x134e3c4],eax        # 0x134ec64
     8a0:	73 14                	jae    0x8b6
     8a2:	85 c0                	test   eax,eax
     8a4:	0f 89 59 ff ff ff    	jns    0x803
     8aa:	39 05 b0 e3 34 01    	cmp    DWORD PTR [rip+0x134e3b0],eax        # 0x134ec60
     8b0:	0f 82 4d ff ff ff    	jb     0x803
     8b6:	48 c7 44 24 08 00 00 	mov    QWORD PTR [rsp+0x8],0x0
     8bd:	00 00 
     8bf:	48 8b 13             	mov    rdx,QWORD PTR [rbx]
     8c2:	48 c7 44 24 10 00 00 	mov    QWORD PTR [rsp+0x10],0x0
     8c9:	00 00 
     8cb:	48 89 14 24          	mov    QWORD PTR [rsp],rdx
     8cf:	e9 e4 fe ff ff       	jmp    0x7b8
     8d4:	4d 85 c0             	test   r8,r8
     8d7:	0f 84 9e 01 00 00    	je     0xa7b
     8dd:	48 89 e2             	mov    rdx,rsp
     8e0:	4c 89 ce             	mov    rsi,r9
     8e3:	4c 89 c7             	mov    rdi,r8
     8e6:	e8 15 d0 06 00       	call   0x6d900
     8eb:	85 c0                	test   eax,eax
     8ed:	0f 85 ba 01 00 00    	jne    0xaad
     8f3:	0f b6 44 24 0f       	movzx  eax,BYTE PTR [rsp+0xf]
     8f8:	8b 53 14             	mov    edx,DWORD PTR [rbx+0x14]
     8fb:	88 43 0f             	mov    BYTE PTR [rbx+0xf],al
     8fe:	8b 44 24 14          	mov    eax,DWORD PTR [rsp+0x14]
     902:	80 e6 fd             	and    dh,0xfd
     905:	25 00 02 00 00       	and    eax,0x200
     90a:	09 d0                	or     eax,edx
     90c:	89 43 14             	mov    DWORD PTR [rbx+0x14],eax
     90f:	0f 20 e0             	mov    rax,cr4
     912:	a9 00 00 04 00       	test   eax,0x40000
     917:	0f 84 e6 fe ff ff    	je     0x803
     91d:	81 4b 10 00 00 00 08 	or     DWORD PTR [rbx+0x10],0x8000000
     924:	e9 da fe ff ff       	jmp    0x803
     929:	8b 43 04             	mov    eax,DWORD PTR [rbx+0x4]
     92c:	83 f8 01             	cmp    eax,0x1
     92f:	0f 87 ce fe ff ff    	ja     0x803
     935:	0f 20 e2             	mov    rdx,cr4
     938:	f7 c2 00 00 04 00    	test   edx,0x40000
     93e:	0f 85 44 01 00 00    	jne    0xa88
     944:	45 31 d2             	xor    r10d,r10d
     947:	41 b8 01 00 00 00    	mov    r8d,0x1
     94d:	83 f8 01             	cmp    eax,0x1
     950:	0f 84 ce 00 00 00    	je     0xa24
     956:	89 f8                	mov    eax,edi
     958:	48 8d 15 21 e3 34 01 	lea    rdx,[rip+0x134e321]        # 0x134ec80
     95f:	41 b9 40 02 00 00    	mov    r9d,0x240
     965:	41 bb 01 00 00 00    	mov    r11d,0x1
     96b:	48 8d 34 40          	lea    rsi,[rax+rax*2]
     96f:	31 c0                	xor    eax,eax
     971:	48 c1 e6 04          	shl    rsi,0x4
     975:	48 01 d6             	add    rsi,rdx
     978:	83 7a 10 0d          	cmp    DWORD PTR [rdx+0x10],0xd
     97c:	75 2b                	jne    0x9a9
     97e:	8b 4a 14             	mov    ecx,DWORD PTR [rdx+0x14]
     981:	8d 79 fe             	lea    edi,[rcx-0x2]
     984:	83 ff 3d             	cmp    edi,0x3d
     987:	77 20                	ja     0x9a9
     989:	49 0f a3 c8          	bt     r8,rcx
     98d:	73 1a                	jae    0x9a9
     98f:	48 0f a3 c8          	bt     rax,rcx
     993:	72 14                	jb     0x9a9
     995:	4c 89 df             	mov    rdi,r11
     998:	48 d3 e7             	shl    rdi,cl
     99b:	8b 4a 28             	mov    ecx,DWORD PTR [rdx+0x28]
     99e:	48 09 f8             	or     rax,rdi
     9a1:	45 84 d2             	test   r10b,r10b
     9a4:	74 68                	je     0xa0e
     9a6:	41 01 c9             	add    r9d,ecx
     9a9:	48 83 c2 30          	add    rdx,0x30
     9ad:	48 39 f2             	cmp    rdx,rsi
     9b0:	75 c6                	jne    0x978
     9b2:	45 85 c9             	test   r9d,r9d
     9b5:	0f 94 c2             	sete   dl
     9b8:	49 83 e0 fc          	and    r8,0xfffffffffffffffc
     9bc:	49 39 c0             	cmp    r8,rax
     9bf:	75 59                	jne    0xa1a
     9c1:	84 d2                	test   dl,dl
     9c3:	75 55                	jne    0xa1a
     9c5:	44 89 4b 0c          	mov    DWORD PTR [rbx+0xc],r9d
     9c9:	e9 35 fe ff ff       	jmp    0x803
     9ce:	c7 44 24 04 00 00 00 	mov    DWORD PTR [rsp+0x4],0x0
     9d5:	00 
     9d6:	4d 85 c0             	test   r8,r8
     9d9:	0f 84 8f 00 00 00    	je     0xa6e
     9df:	48 89 e2             	mov    rdx,rsp
     9e2:	4c 89 ce             	mov    rsi,r9
     9e5:	4c 89 c7             	mov    rdi,r8
     9e8:	e8 13 cf 06 00       	call   0x6d900
     9ed:	85 c0                	test   eax,eax
     9ef:	0f 85 b8 00 00 00    	jne    0xaad
     9f5:	8b 44 24 14          	mov    eax,DWORD PTR [rsp+0x14]
     9f9:	89 43 14             	mov    DWORD PTR [rbx+0x14],eax
     9fc:	e9 02 fe ff ff       	jmp    0x803
     a01:	48 89 e7             	mov    rdi,rsp
     a04:	e8 f7 c8 06 00       	call   0x6d300
     a09:	e9 d6 fd ff ff       	jmp    0x7e4
     a0e:	03 4a 2c             	add    ecx,DWORD PTR [rdx+0x2c]
     a11:	41 39 c9             	cmp    r9d,ecx
     a14:	44 0f 42 c9          	cmovb  r9d,ecx
     a18:	eb 8f                	jmp    0x9a9
     a1a:	b8 ea ff ff ff       	mov    eax,0xffffffea
     a1f:	e9 e1 fd ff ff       	jmp    0x805
     a24:	41 b8 01 00 00 00    	mov    r8d,0x1
     a2a:	8b 73 08             	mov    esi,DWORD PTR [rbx+0x8]
     a2d:	31 c0                	xor    eax,eax
     a2f:	40 f6 c6 08          	test   sil,0x8
     a33:	74 0e                	je     0xa43
     a35:	b9 a0 0d 00 00       	mov    ecx,0xda0
     a3a:	0f 32                	rdmsr  
     a3c:	48 c1 e2 20          	shl    rdx,0x20
     a40:	48 09 d0             	or     rax,rdx
     a43:	83 e6 0a             	and    esi,0xa
     a46:	74 d2                	je     0xa1a
     a48:	49 09 c0             	or     r8,rax
     a4b:	41 ba 01 00 00 00    	mov    r10d,0x1
     a51:	8b 3d 29 e2 34 01    	mov    edi,DWORD PTR [rip+0x134e229]        # 0x134ec80
     a57:	85 ff                	test   edi,edi
     a59:	0f 85 f7 fe ff ff    	jne    0x956
     a5f:	31 d2                	xor    edx,edx
     a61:	41 b9 40 02 00 00    	mov    r9d,0x240
     a67:	31 c0                	xor    eax,eax
     a69:	e9 4a ff ff ff       	jmp    0x9b8
     a6e:	48 89 e7             	mov    rdi,rsp
     a71:	e8 8a c8 06 00       	call   0x6d300
     a76:	e9 72 ff ff ff       	jmp    0x9ed
     a7b:	48 89 e7             	mov    rdi,rsp
     a7e:	e8 7d c8 06 00       	call   0x6d300
     a83:	e9 63 fe ff ff       	jmp    0x8eb
     a88:	31 ff                	xor    edi,edi
     a8a:	e8 81 8f 06 00       	call   0x69a10
     a8f:	90                   	nop
     a90:	45 31 d2             	xor    r10d,r10d
     a93:	83 7b 04 01          	cmp    DWORD PTR [rbx+0x4],0x1
     a97:	49 89 c0             	mov    r8,rax
     a9a:	75 b5                	jne    0xa51
     a9c:	eb 8c                	jmp    0xa2a
     a9e:	b8 a1 ff ff ff       	mov    eax,0xffffffa1
     aa3:	e9 5d fd ff ff       	jmp    0x805
     aa8:	e8 03 47 d0 00       	call   0xd051b0
     aad:	e8 6e c3 06 00       	call   0x6ce20
     ab2:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     ab9:	00 00 00 00 
     abd:	0f 1f 00             	nop    DWORD PTR [rax]
     ac0:	41 54                	push   r12
     ac2:	55                   	push   rbp
     ac3:	53                   	push   rbx
     ac4:	48 83 ec 20          	sub    rsp,0x20
     ac8:	48 8b 6f 50          	mov    rbp,QWORD PTR [rdi+0x50]
     acc:	65 48 8b 05 9c 00 02 	mov    rax,QWORD PTR gs:[rip+0x7f02009c]        # 0x7f020b70
     ad3:	7f 
     ad4:	48 89 44 24 18       	mov    QWORD PTR [rsp+0x18],rax
     ad9:	48 8b 47 58          	mov    rax,QWORD PTR [rdi+0x58]
     add:	48 83 fe 72          	cmp    rsi,0x72
     ae1:	0f 85 8f 00 00 00    	jne    0xb76
     ae7:	49 89 e4             	mov    r12,rsp
     aea:	48 89 fb             	mov    rbx,rdi
     aed:	31 f6                	xor    esi,esi
     aef:	31 ff                	xor    edi,edi
     af1:	4c 89 e2             	mov    rdx,r12
     af4:	89 2c 24             	mov    DWORD PTR [rsp],ebp
     af7:	89 44 24 04          	mov    DWORD PTR [rsp+0x4],eax
     afb:	e8 d0 fb ff ff       	call   0x6d0
     b00:	85 c0                	test   eax,eax
     b02:	74 11                	je     0xb15
     b04:	83 f8 a1             	cmp    eax,0xffffffa1
     b07:	75 6d                	jne    0xb76
     b09:	4c 89 e7             	mov    rdi,r12
     b0c:	e8 ef c7 06 00       	call   0x6d300
     b11:	85 c0                	test   eax,eax
     b13:	75 61                	jne    0xb76
     b15:	8b 4c 24 0c          	mov    ecx,DWORD PTR [rsp+0xc]
     b19:	8b 54 24 08          	mov    edx,DWORD PTR [rsp+0x8]
     b1d:	48 89 4b 28          	mov    QWORD PTR [rbx+0x28],rcx
     b21:	8b 4c 24 10          	mov    ecx,DWORD PTR [rsp+0x10]
     b25:	48 89 d0             	mov    rax,rdx
     b28:	48 89 53 50          	mov    QWORD PTR [rbx+0x50],rdx
     b2c:	48 89 4b 58          	mov    QWORD PTR [rbx+0x58],rcx
     b30:	8b 4c 24 14          	mov    ecx,DWORD PTR [rsp+0x14]
     b34:	48 89 4b 60          	mov    QWORD PTR [rbx+0x60],rcx
     b38:	81 fd 00 00 00 80    	cmp    ebp,0x80000000
     b3e:	74 2c                	je     0xb6c
     b40:	81 fd 1f 00 00 80    	cmp    ebp,0x8000001f
     b46:	75 04                	jne    0xb4c
     b48:	a8 02                	test   al,0x2
     b4a:	74 2a                	je     0xb76
     b4c:	48 83 83 80 00 00 00 	add    QWORD PTR [rbx+0x80],0x2
     b53:	02 
     b54:	48 8b 44 24 18       	mov    rax,QWORD PTR [rsp+0x18]
     b59:	65 48 2b 05 0f 00 02 	sub    rax,QWORD PTR gs:[rip+0x7f02000f]        # 0x7f020b70
     b60:	7f 
     b61:	75 1c                	jne    0xb7f
     b63:	48 83 c4 20          	add    rsp,0x20
     b67:	5b                   	pop    rbx
     b68:	5d                   	pop    rbp
     b69:	41 5c                	pop    r12
     b6b:	c3                   	ret    
     b6c:	b8 1e 00 00 80       	mov    eax,0x8000001e
     b71:	48 39 d0             	cmp    rax,rdx
     b74:	72 d6                	jb     0xb4c
     b76:	31 f6                	xor    esi,esi
     b78:	31 ff                	xor    edi,edi
     b7a:	e8 71 f9 ff ff       	call   0x4f0
     b7f:	e8 2c 46 d0 00       	call   0xd051b0
     b84:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     b8b:	00 00 00 00 
     b8f:	90                   	nop
     b90:	f6 05 39 87 a2 01 04 	test   BYTE PTR [rip+0x1a28739],0x4        # 0x1a292d0
     b97:	75 01                	jne    0xb9a
     b99:	c3                   	ret    
     b9a:	b9 01 00 00 00       	mov    ecx,0x1
     b9f:	e9 7c f9 ff ff       	jmp    0x520
     ba4:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
     bab:	00 00 00 00 
     baf:	90                   	nop
     bb0:	be 02 00 00 00       	mov    esi,0x2
     bb5:	31 ff                	xor    edi,edi
     bb7:	e8 34 f9 ff ff       	call   0x4f0
     bbc:	0f 1f 40 00          	nop    DWORD PTR [rax+0x0]
     bc0:	49 89 f8             	mov    r8,rdi
     bc3:	48 85 ff             	test   rdi,rdi
     bc6:	0f 84 04 01 00 00    	je     0xcd0
     bcc:	44 8b 8f 3c 01 00 00 	mov    r9d,DWORD PTR [rdi+0x13c]
     bd3:	45 85 c9             	test   r9d,r9d
     bd6:	75 30                	jne    0xc08
     bd8:	48 8b 87 50 02 00 00 	mov    rax,QWORD PTR [rdi+0x250]
     bdf:	48 85 c0             	test   rax,rax
     be2:	75 11                	jne    0xbf5
     be4:	e9 e7 00 00 00       	jmp    0xcd0
     be9:	48 8b 00             	mov    rax,QWORD PTR [rax]
     bec:	48 85 c0             	test   rax,rax
     bef:	0f 84 de 00 00 00    	je     0xcd3
     bf5:	83 78 08 07          	cmp    DWORD PTR [rax+0x8],0x7
     bf9:	75 ee                	jne    0xbe9
     bfb:	44 8b 48 10          	mov    r9d,DWORD PTR [rax+0x10]
     bff:	4d 85 c9             	test   r9,r9
     c02:	0f 84 c8 00 00 00    	je     0xcd0
     c08:	41 81 39 41 4d 44 45 	cmp    DWORD PTR [r9],0x45444d41
     c0f:	0f 85 ce 00 00 00    	jne    0xce3
     c15:	49 8b 71 18          	mov    rsi,QWORD PTR [r9+0x18]
     c19:	48 85 f6             	test   rsi,rsi
     c1c:	0f 84 b2 00 00 00    	je     0xcd4
     c22:	41 81 79 20 ff 0f 00 	cmp    DWORD PTR [r9+0x20],0xfff
     c29:	00 
     c2a:	0f 86 a4 00 00 00    	jbe    0xcd4
     c30:	8b 16                	mov    edx,DWORD PTR [rsi]
     c32:	8d 42 ff             	lea    eax,[rdx-0x1]
     c35:	83 f8 3f             	cmp    eax,0x3f
     c38:	0f 87 96 00 00 00    	ja     0xcd4
     c3e:	48 8d 3d 3b e0 34 01 	lea    rdi,[rip+0x134e03b]        # 0x134ec80
     c45:	b9 82 01 00 00       	mov    ecx,0x182
     c4a:	48 8d 05 2f e0 34 01 	lea    rax,[rip+0x134e02f]        # 0x134ec80
     c51:	f3 48 a5             	rep movs QWORD PTR es:[rdi],QWORD PTR ds:[rsi]
     c54:	48 8d 0c 52          	lea    rcx,[rdx+rdx*2]
     c58:	31 ff                	xor    edi,edi
     c5a:	31 f6                	xor    esi,esi
     c5c:	48 c1 e1 04          	shl    rcx,0x4
     c60:	48 01 c1             	add    rcx,rax
     c63:	eb 12                	jmp    0xc77
     c65:	44 8b 50 28          	mov    r10d,DWORD PTR [rax+0x28]
     c69:	be 01 00 00 00       	mov    esi,0x1
     c6e:	48 83 c0 30          	add    rax,0x30
     c72:	48 39 c1             	cmp    rcx,rax
     c75:	74 29                	je     0xca0
     c77:	8b 50 10             	mov    edx,DWORD PTR [rax+0x10]
     c7a:	85 d2                	test   edx,edx
     c7c:	74 e7                	je     0xc65
     c7e:	81 fa 00 00 00 40    	cmp    edx,0x40000000
     c84:	74 3f                	je     0xcc5
     c86:	81 fa 00 00 00 80    	cmp    edx,0x80000000
     c8c:	75 e0                	jne    0xc6e
     c8e:	8b 50 28             	mov    edx,DWORD PTR [rax+0x28]
     c91:	48 83 c0 30          	add    rax,0x30
     c95:	89 15 c5 df 34 01    	mov    DWORD PTR [rip+0x134dfc5],edx        # 0x134ec60
     c9b:	48 39 c1             	cmp    rcx,rax
     c9e:	75 d7                	jne    0xc77
     ca0:	40 84 ff             	test   dil,dil
     ca3:	74 07                	je     0xcac
     ca5:	44 89 1d b8 df 34 01 	mov    DWORD PTR [rip+0x134dfb8],r11d        # 0x134ec64
     cac:	40 84 f6             	test   sil,sil
     caf:	74 07                	je     0xcb8
     cb1:	44 89 15 b0 df 34 01 	mov    DWORD PTR [rip+0x134dfb0],r10d        # 0x134ec68
     cb8:	45 89 88 3c 01 00 00 	mov    DWORD PTR [r8+0x13c],r9d
     cbf:	b8 01 00 00 00       	mov    eax,0x1
     cc4:	c3                   	ret    
     cc5:	44 8b 58 28          	mov    r11d,DWORD PTR [rax+0x28]
     cc9:	bf 01 00 00 00       	mov    edi,0x1
     cce:	eb 9e                	jmp    0xc6e
     cd0:	31 c0                	xor    eax,eax
     cd2:	c3                   	ret    
     cd3:	c3                   	ret    
     cd4:	be 04 00 00 00       	mov    esi,0x4
     cd9:	bf 01 00 00 00       	mov    edi,0x1
     cde:	e8 0d f8 ff ff       	call   0x4f0
     ce3:	e8 c8 fe ff ff       	call   0xbb0
     ce8:	cc                   	int3   
     ce9:	cc                   	int3   
     cea:	cc                   	int3   
     ceb:	cc                   	int3   
     cec:	cc                   	int3   
     ced:	cc                   	int3   
     cee:	cc                   	int3   
     cef:	cc                   	int3   
     cf0:	48 89 f8             	mov    rax,rdi
     cf3:	41 55                	push   r13
     cf5:	41 54                	push   r12
     cf7:	55                   	push   rbp
     cf8:	53                   	push   rbx
     cf9:	48 89 c3             	mov    rbx,rax
     cfc:	48 bf 00 00 00 81 ff 	movabs rdi,0xffffffff81000000
     d03:	ff ff ff 
     d06:	48 c1 eb 2e          	shr    rbx,0x2e
     d0a:	75 17                	jne    0xd23
     d0c:	4c 8d 80 00 00 00 80 	lea    r8,[rax-0x80000000]
     d13:	49 29 f8             	sub    r8,rdi
     d16:	4c 89 c2             	mov    rdx,r8
     d19:	81 e2 ff ff 1f 00    	and    edx,0x1fffff
     d1f:	74 04                	je     0xd25
     d21:	eb fe                	jmp    0xd21
     d23:	eb fe                	jmp    0xd23
     d25:	4c 8b 25 ac 85 a2 01 	mov    r12,QWORD PTR [rip+0x1a285ac]        # 0x1a292d8
     d2c:	48 89 f9             	mov    rcx,rdi
     d2f:	4c 8d 0d ca 32 a1 01 	lea    r9,[rip+0x1a132ca]        # 0x1a14000
     d36:	48 89 f5             	mov    rbp,rsi
     d39:	48 c1 e9 27          	shr    rcx,0x27
     d3d:	48 8d 35 bc d2 26 02 	lea    rsi,[rip+0x226d2bc]        # 0x226e000
     d44:	81 e1 ff 01 00 00    	and    ecx,0x1ff
     d4a:	4f 8d 54 21 67       	lea    r10,[r9+r12*1+0x67]
     d4f:	4d 01 e0             	add    r8,r12
     d52:	4c 01 05 9f 42 a1 01 	add    QWORD PTR [rip+0x1a1429f],r8        # 0x1a14ff8
     d59:	4c 89 14 ce          	mov    QWORD PTR [rsi+rcx*8],r10
     d5d:	4c 8b 15 8c 42 a1 01 	mov    r10,QWORD PTR [rip+0x1a1428c]        # 0x1a14ff0
     d64:	48 89 f9             	mov    rcx,rdi
     d67:	48 c1 e9 1e          	shr    rcx,0x1e
     d6b:	4d 01 c2             	add    r10,r8
     d6e:	81 e1 ff 01 00 00    	and    ecx,0x1ff
     d74:	4c 89 15 75 42 a1 01 	mov    QWORD PTR [rip+0x1a14275],r10        # 0x1a14ff0
     d7b:	48 81 f9 fe 01 00 00 	cmp    rcx,0x1fe
     d82:	74 26                	je     0xdaa
     d84:	4d 89 14 c9          	mov    QWORD PTR [r9+rcx*8],r10
     d88:	4c 8b 15 69 42 a1 01 	mov    r10,QWORD PTR [rip+0x1a14269]        # 0x1a14ff8
     d8f:	4d 89 54 c9 08       	mov    QWORD PTR [r9+rcx*8+0x8],r10
     d94:	48 c7 05 51 42 a1 01 	mov    QWORD PTR [rip+0x1a14251],0x0        # 0x1a14ff0
     d9b:	00 00 00 00 
     d9f:	48 c7 05 4e 42 a1 01 	mov    QWORD PTR [rip+0x1a1424e],0x0        # 0x1a14ff8
     da6:	00 00 00 00 
     daa:	49 89 f9             	mov    r9,rdi
     dad:	b9 00 00 00 80       	mov    ecx,0x80000000
     db2:	4c 8d 1d 47 f2 26 02 	lea    r11,[rip+0x226f247]        # 0x2270000
     db9:	4c 01 05 10 62 a1 01 	add    QWORD PTR [rip+0x1a16210],r8        # 0x1a16fd0
     dc0:	49 81 e1 00 00 00 c0 	and    r9,0xffffffffc0000000
     dc7:	4c 89 0d e2 b7 34 01 	mov    QWORD PTR [rip+0x134b7e2],r9        # 0x134c5b0
     dce:	49 01 c9             	add    r9,rcx
     dd1:	8b 0d 2d f2 2a 02    	mov    ecx,DWORD PTR [rip+0x22af22d]        # 0x22b0004
     dd7:	4c 01 0d c2 84 a1 01 	add    QWORD PTR [rip+0x1a184c2],r9        # 0x1a192a0
     dde:	49 89 ca             	mov    r10,rcx
     de1:	48 c1 e1 0c          	shl    rcx,0xc
     de5:	41 8d 5a 02          	lea    ebx,[r10+0x2]
     de9:	4c 01 d9             	add    rcx,r11
     dec:	89 1d 12 f2 2a 02    	mov    DWORD PTR [rip+0x22af212],ebx        # 0x22b0004
     df2:	41 8d 5a 01          	lea    ebx,[r10+0x1]
     df6:	4d 8d 54 24 63       	lea    r10,[r12+0x63]
     dfb:	48 c1 e3 0c          	shl    rbx,0xc
     dff:	4e 8d 2c 11          	lea    r13,[rcx+r10*1]
     e03:	4c 01 db             	add    rbx,r11
     e06:	49 89 c3             	mov    r11,rax
     e09:	49 c1 eb 27          	shr    r11,0x27
     e0d:	49 01 da             	add    r10,rbx
     e10:	4e 89 2c de          	mov    QWORD PTR [rsi+r11*8],r13
     e14:	4e 89 6c de 08       	mov    QWORD PTR [rsi+r11*8+0x8],r13
     e19:	48 89 c6             	mov    rsi,rax
     e1c:	48 c1 ee 1e          	shr    rsi,0x1e
     e20:	49 89 f3             	mov    r11,rsi
     e23:	83 c6 01             	add    esi,0x1
     e26:	41 81 e3 ff 01 00 00 	and    r11d,0x1ff
     e2d:	81 e6 ff 01 00 00    	and    esi,0x1ff
     e33:	4e 89 14 d9          	mov    QWORD PTR [rcx+r11*8],r10
     e37:	4c 8d 1d c1 b1 c2 02 	lea    r11,[rip+0x2c2b1c1]        # 0x2c2bfff
     e3e:	4c 89 14 f1          	mov    QWORD PTR [rcx+rsi*8],r10
     e42:	4c 8b 15 2f 21 b7 01 	mov    r10,QWORD PTR [rip+0x1b7212f]        # 0x1b72f78
     e49:	48 8d 0d b0 f1 ff ff 	lea    rcx,[rip+0xfffffffffffff1b0]        # 0x0
     e50:	49 29 cb             	sub    r11,rcx
     e53:	31 c9                	xor    ecx,ecx
     e55:	41 81 e2 e3 00 00 00 	and    r10d,0xe3
     e5c:	4d 01 e2             	add    r10,r12
     e5f:	49 01 c2             	add    r10,rax
     e62:	48 c1 e8 15          	shr    rax,0x15
     e66:	49 c1 eb 15          	shr    r11,0x15
     e6a:	48 89 c6             	mov    rsi,rax
     e6d:	74 31                	je     0xea0
     e6f:	8d 04 31             	lea    eax,[rcx+rsi*1]
     e72:	48 c1 e2 15          	shl    rdx,0x15
     e76:	83 c1 01             	add    ecx,0x1
     e79:	41 89 c5             	mov    r13d,eax
     e7c:	4c 01 d2             	add    rdx,r10
     e7f:	41 c1 fd 1f          	sar    r13d,0x1f
     e83:	41 c1 ed 17          	shr    r13d,0x17
     e87:	44 01 e8             	add    eax,r13d
     e8a:	25 ff 01 00 00       	and    eax,0x1ff
     e8f:	44 29 e8             	sub    eax,r13d
     e92:	48 98                	cdqe   
     e94:	48 89 14 c3          	mov    QWORD PTR [rbx+rax*8],rdx
     e98:	48 63 d1             	movsxd rdx,ecx
     e9b:	4c 39 da             	cmp    rdx,r11
     e9e:	72 cf                	jb     0xe6f
     ea0:	48 c1 ef 15          	shr    rdi,0x15
     ea4:	81 e7 ff 01 00 00    	and    edi,0x1ff
     eaa:	0f 84 58 01 00 00    	je     0x1008
     eb0:	48 8d 1d 49 41 a1 01 	lea    rbx,[rip+0x1a14149]        # 0x1a15000
     eb7:	48 8d 0c fd 00 00 00 	lea    rcx,[rdi*8+0x0]
     ebe:	00 
     ebf:	48 89 d8             	mov    rax,rbx
     ec2:	48 8d 14 0b          	lea    rdx,[rbx+rcx*1]
     ec6:	48 83 20 fe          	and    QWORD PTR [rax],0xfffffffffffffffe
     eca:	48 83 c0 08          	add    rax,0x8
     ece:	48 39 c2             	cmp    rdx,rax
     ed1:	75 f3                	jne    0xec6
     ed3:	48 b8 00 c0 a2 83 ff 	movabs rax,0xffffffff83a2c000
     eda:	ff ff ff 
     edd:	48 c1 e8 15          	shr    rax,0x15
     ee1:	89 fa                	mov    edx,edi
     ee3:	25 ff 01 00 00       	and    eax,0x1ff
     ee8:	48 39 f8             	cmp    rax,rdi
     eeb:	72 4f                	jb     0xf3c
     eed:	8d 42 01             	lea    eax,[rdx+0x1]
     ef0:	48 be 00 c0 a2 83 ff 	movabs rsi,0xffffffff83a2c000
     ef7:	ff ff ff 
     efa:	48 c1 ee 15          	shr    rsi,0x15
     efe:	48 98                	cdqe   
     f00:	81 e6 ff 01 00 00    	and    esi,0x1ff
     f06:	eb 0b                	jmp    0xf13
     f08:	48 89 d0             	mov    rax,rdx
     f0b:	48 8d 0c fd 00 00 00 	lea    rcx,[rdi*8+0x0]
     f12:	00 
     f13:	48 01 d9             	add    rcx,rbx
     f16:	48 8b 11             	mov    rdx,QWORD PTR [rcx]
     f19:	f6 c2 01             	test   dl,0x1
     f1c:	74 09                	je     0xf27
     f1e:	4c 01 ca             	add    rdx,r9
     f21:	4c 01 c2             	add    rdx,r8
     f24:	48 89 11             	mov    QWORD PTR [rcx],rdx
     f27:	48 8d 50 01          	lea    rdx,[rax+0x1]
     f2b:	48 89 c7             	mov    rdi,rax
     f2e:	48 39 c6             	cmp    rsi,rax
     f31:	73 d5                	jae    0xf08
     f33:	89 c2                	mov    edx,eax
     f35:	3d 00 02 00 00       	cmp    eax,0x200
     f3a:	74 2a                	je     0xf66
     f3c:	b9 ff 01 00 00       	mov    ecx,0x1ff
     f41:	48 63 f2             	movsxd rsi,edx
     f44:	29 d1                	sub    ecx,edx
     f46:	48 8d 04 f3          	lea    rax,[rbx+rsi*8]
     f4a:	48 8d 14 31          	lea    rdx,[rcx+rsi*1]
     f4e:	48 8d 0d b3 40 a1 01 	lea    rcx,[rip+0x1a140b3]        # 0x1a15008
     f55:	48 8d 14 d1          	lea    rdx,[rcx+rdx*8]
     f59:	48 83 20 fe          	and    QWORD PTR [rax],0xfffffffffffffffe
     f5d:	48 83 c0 08          	add    rax,0x8
     f61:	48 39 d0             	cmp    rax,rdx
     f64:	75 f3                	jne    0xf59
     f66:	4c 03 0d a3 70 a1 01 	add    r9,QWORD PTR [rip+0x1a170a3]        # 0x1a18010
     f6d:	48 89 ef             	mov    rdi,rbp
     f70:	4d 29 e1             	sub    r9,r12
     f73:	4b 8d 04 01          	lea    rax,[r9+r8*1]
     f77:	48 89 05 92 70 a1 01 	mov    QWORD PTR [rip+0x1a17092],rax        # 0x1a18010
     f7e:	e8 1d 06 00 00       	call   0x15a0
     f83:	48 8b 15 4e 83 a2 01 	mov    rdx,QWORD PTR [rip+0x1a2834e]        # 0x1a292d8
     f8a:	48 85 d2             	test   rdx,rdx
     f8d:	74 6f                	je     0xffe
     f8f:	48 bd 00 00 80 83 ff 	movabs rbp,0xffffffff83800000
     f96:	ff ff ff 
     f99:	49 bc 00 00 a0 83 ff 	movabs r12,0xffffffff83a00000
     fa0:	ff ff ff 
     fa3:	4c 39 e5             	cmp    rbp,r12
     fa6:	73 56                	jae    0xffe
     fa8:	48 8b 15 01 b6 34 01 	mov    rdx,QWORD PTR [rip+0x134b601]        # 0x134c5b0
     faf:	48 89 ef             	mov    rdi,rbp
     fb2:	48 8b 05 57 70 a1 01 	mov    rax,QWORD PTR [rip+0x1a17057]        # 0x1a18010
     fb9:	48 29 d7             	sub    rdi,rdx
     fbc:	48 39 ef             	cmp    rdi,rbp
     fbf:	72 0a                	jb     0xfcb
     fc1:	48 89 d0             	mov    rax,rdx
     fc4:	48 2b 05 fd b5 34 01 	sub    rax,QWORD PTR [rip+0x134b5fd]        # 0x134c5c8
     fcb:	48 01 c7             	add    rdi,rax
     fce:	ba 00 02 00 00       	mov    edx,0x200
     fd3:	48 89 fe             	mov    rsi,rdi
     fd6:	e8 f5 fe 20 02       	call   0x2210ed0
     fdb:	48 89 e8             	mov    rax,rbp
     fde:	48 81 c5 00 00 20 00 	add    rbp,0x200000
     fe5:	48 8b 15 ec 82 a2 01 	mov    rdx,QWORD PTR [rip+0x1a282ec]        # 0x1a292d8
     fec:	48 c1 e8 12          	shr    rax,0x12
     ff0:	25 f8 0f 00 00       	and    eax,0xff8
     ff5:	48 29 14 03          	sub    QWORD PTR [rbx+rax*1],rdx
     ff9:	4c 39 e5             	cmp    rbp,r12
     ffc:	72 aa                	jb     0xfa8
     ffe:	5b                   	pop    rbx
     fff:	48                   	rex.W

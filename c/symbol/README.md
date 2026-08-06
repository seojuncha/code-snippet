Compile (without linking)

```bash
$ gcc -S main.c foo.c   # Make assembly files
$ gcc -c main.c foo.c   # Make object files
```

Check symbols with `nm`
```bash
$ nm main.o

0000000000000000 T boo
                 U foo
0000000000000000 D global
0000000000000004 d init_stat_global
000000000000000b T main
0000000000000000 b stat_global
```
Note:
- `foo` is undefined

```bash
$ nm foo.o

0000000000000000 T foo
```


Check symbol tables with `readelf`
```bash
$ readelf -sW main.o

Symbol table '.symtab' contains 9 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS main.c
     2: 0000000000000000     0 SECTION LOCAL  DEFAULT    1 .text
     3: 0000000000000000     4 OBJECT  LOCAL  DEFAULT    4 stat_global
     4: 0000000000000004     4 OBJECT  LOCAL  DEFAULT    3 init_stat_global
     5: 0000000000000000     4 OBJECT  GLOBAL DEFAULT    3 global
     6: 0000000000000000    11 FUNC    GLOBAL DEFAULT    1 boo
     7: 000000000000000b    26 FUNC    GLOBAL DEFAULT    1 main
     8: 0000000000000000     0 NOTYPE  GLOBAL DEFAULT  UND foo
```

```bash
$ readelf -sW foo.o

Symbol table '.symtab' contains 4 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS foo.c
     2: 0000000000000000     0 SECTION LOCAL  DEFAULT    1 .text
     3: 0000000000000000    11 FUNC    GLOBAL DEFAULT    1 foo
```


Linking
```bash
$ gcc main.o foo.o -o a.out
```

Check symbols for the executable file
```bash
$ nm a.out

0000000000003e00 d _DYNAMIC
0000000000003fc0 d _GLOBAL_OFFSET_TABLE_
0000000000002000 R _IO_stdin_used
                 w _ITM_deregisterTMCloneTable
                 w _ITM_registerTMCloneTable
0000000000002110 r __FRAME_END__
0000000000002004 r __GNU_EH_FRAME_HDR
0000000000004018 D __TMC_END__
000000000000038c r __abi_tag
0000000000004018 B __bss_start
                 w __cxa_finalize@GLIBC_2.2.5
0000000000004000 D __data_start
00000000000010e0 t __do_global_dtors_aux
0000000000003df8 d __do_global_dtors_aux_fini_array_entry
0000000000004008 D __dso_handle
0000000000003df0 d __frame_dummy_init_array_entry
                 w __gmon_start__
                 U __libc_start_main@GLIBC_2.34
0000000000004018 D _edata
0000000000004020 B _end
000000000000115c T _fini
0000000000001000 T _init
0000000000001040 T _start
0000000000001129 T boo
0000000000004018 b completed.0
0000000000004000 W data_start
0000000000001070 t deregister_tm_clones
000000000000114e T foo
0000000000001120 t frame_dummy
0000000000004010 D global
0000000000004014 d init_stat_global
0000000000001134 T main
00000000000010a0 t register_tm_clones
000000000000401c b stat_global
```

```bash
$ readelf -sW a.out

Symbol table '.dynsym' contains 6 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND __libc_start_main@GLIBC_2.34 (2)
     2: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_deregisterTMCloneTable
     3: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND __gmon_start__
     4: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_registerTMCloneTable
     5: 0000000000000000     0 FUNC    WEAK   DEFAULT  UND __cxa_finalize@GLIBC_2.2.5 (3)

Symbol table '.symtab' contains 41 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS Scrt1.o
     2: 000000000000038c    32 OBJECT  LOCAL  DEFAULT    4 __abi_tag
     3: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS crtstuff.c
     4: 0000000000001070     0 FUNC    LOCAL  DEFAULT   14 deregister_tm_clones
     5: 00000000000010a0     0 FUNC    LOCAL  DEFAULT   14 register_tm_clones
     6: 00000000000010e0     0 FUNC    LOCAL  DEFAULT   14 __do_global_dtors_aux
     7: 0000000000004018     1 OBJECT  LOCAL  DEFAULT   24 completed.0
     8: 0000000000003df8     0 OBJECT  LOCAL  DEFAULT   20 __do_global_dtors_aux_fini_array_entry
     9: 0000000000001120     0 FUNC    LOCAL  DEFAULT   14 frame_dummy
    10: 0000000000003df0     0 OBJECT  LOCAL  DEFAULT   19 __frame_dummy_init_array_entry
    11: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS main.c
    12: 000000000000401c     4 OBJECT  LOCAL  DEFAULT   24 stat_global
    13: 0000000000004014     4 OBJECT  LOCAL  DEFAULT   23 init_stat_global
    14: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS foo.c
    15: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS crtstuff.c
    16: 0000000000002110     0 OBJECT  LOCAL  DEFAULT   18 __FRAME_END__
    17: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS 
    18: 0000000000003e00     0 OBJECT  LOCAL  DEFAULT   21 _DYNAMIC
    19: 0000000000002004     0 NOTYPE  LOCAL  DEFAULT   17 __GNU_EH_FRAME_HDR
    20: 0000000000003fc0     0 OBJECT  LOCAL  DEFAULT   22 _GLOBAL_OFFSET_TABLE_
    21: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND __libc_start_main@GLIBC_2.34
    22: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_deregisterTMCloneTable
    23: 0000000000004000     0 NOTYPE  WEAK   DEFAULT   23 data_start
    24: 0000000000004018     0 NOTYPE  GLOBAL DEFAULT   23 _edata
    25: 000000000000115c     0 FUNC    GLOBAL HIDDEN    15 _fini
    26: 0000000000004010     4 OBJECT  GLOBAL DEFAULT   23 global
    27: 0000000000004000     0 NOTYPE  GLOBAL DEFAULT   23 __data_start
    28: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND __gmon_start__
    29: 0000000000004008     0 OBJECT  GLOBAL HIDDEN    23 __dso_handle
    30: 0000000000002000     4 OBJECT  GLOBAL DEFAULT   16 _IO_stdin_used
    31: 000000000000114e    11 FUNC    GLOBAL DEFAULT   14 foo
    32: 0000000000004020     0 NOTYPE  GLOBAL DEFAULT   24 _end
    33: 0000000000001040    38 FUNC    GLOBAL DEFAULT   14 _start
    34: 0000000000004018     0 NOTYPE  GLOBAL DEFAULT   24 __bss_start
    35: 0000000000001134    26 FUNC    GLOBAL DEFAULT   14 main
    36: 0000000000004018     0 OBJECT  GLOBAL HIDDEN    23 __TMC_END__
    37: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_registerTMCloneTable
    38: 0000000000001129    11 FUNC    GLOBAL DEFAULT   14 boo
    39: 0000000000000000     0 FUNC    WEAK   DEFAULT  UND __cxa_finalize@GLIBC_2.2.5
    40: 0000000000001000     0 FUNC    GLOBAL HIDDEN    11 _init
```


Disassembly `a.out`
```bash
$ objdump -D a.out >> a.s
```
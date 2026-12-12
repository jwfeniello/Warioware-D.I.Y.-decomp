/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MessagesEqual main_0201b7c4_usa_MessagesEqual
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" void MemCopyWrapper(int line);

#define B(p, o) (*(u8 *)((p) + (o)))
#define H(p, o) (*(u16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))

extern "C" int MessagesEqual(u8 *a, u8 *b) {
    if (a[0] != b[0] || B(a, 0x10) != B(b, 0x10))
        return 0;
    switch (a[0]) {
    case 1:
        return B(a, 4) == B(b, 4);
    case 2:
        return 1;
    case 3:
        return B(a, 4) == B(b, 4) && B(a, 5) == B(b, 5) && H(a, 6) == H(b, 6);
    case 4:
        return W(a, 4) == W(b, 4) && B(a, 8) == B(b, 8);
    case 5:
        return W(a, 4) == W(b, 4);
    case 6:
        return W(a, 4) == W(b, 4);
    case 7:
        return W(a, 4) == W(b, 4);
    case 8:
        return W(a, 4) == W(b, 4) && B(a, 8) == B(b, 8) && W(a, 0xc) == W(b, 0xc);
    case 9:
        return W(a, 4) == W(b, 4) && W(a, 8) == W(b, 8) && B(a, 0xc) == B(b, 0xc);
    case 10:
        return W(a, 4) == W(b, 4) && W(a, 8) == W(b, 8) && B(a, 0xc) == B(b, 0xc);
    default:
        MemCopyWrapper(0xc00);
        return 0;
    }
}

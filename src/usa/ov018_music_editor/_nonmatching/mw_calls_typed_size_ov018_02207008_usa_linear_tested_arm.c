/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov018_02207008 ov018_02207008_usa_linear
#define gArrangementLayout target_0220b5dc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

#define WORD(table, offset) (*(u32 *)((u32)(table) + (offset)))
/* The editor's objects keep pointers to member functions as two words: the
 * function and the adjustment to `this`. Each copy here takes a record from
 * target_0220a244 and lowers its adjustment by 0x70. */
#define THIS_ADJUST 0x70
#define COPY_CALLBACK(dst, dstOffset, srcOffset)                                                   \
    do {                                                                                           \
        u32 adjust = WORD(target_0220a244, (srcOffset) + 4);                                       \
        WORD(dst, dstOffset) = WORD(target_0220a244, srcOffset);                                   \
        WORD(dst, (dstOffset) + 4) = adjust - THIS_ADJUST;                                         \
    } while (0)

extern u8 target_0220a244[];
extern u8 target_0220a69c[];
extern u8 target_0220a71c[];
extern u8 target_0220a79c[];
extern u8 target_0220a8a4[];
extern u8 target_0220a964[];
extern u8 target_0220ac1c[];
extern u8 target_0220ad1c[];
extern u8 target_0220ae9c[];
extern u8 target_0220b09c[];
extern u8 target_0220b29c[];
extern u8 gArrangementLayout[];

/* Static initializer of overlay 18: fills the callback records of several
 * tables from target_0220a244, each with its `this` adjustment lowered by
 * 0x70. A few copies are interleaved, as in the retail code. */
void __sinit_ov018_02207008(void) {
    COPY_CALLBACK(target_0220ad1c, 0x18, 0x138);
    COPY_CALLBACK(target_0220ad1c, 0x58, 0x360);
    COPY_CALLBACK(target_0220ad1c, 0x158, 0x230);
    COPY_CALLBACK(target_0220a8a4, 0x18, 0x90);
    COPY_CALLBACK(target_0220a8a4, 0x58, 0x100);
    COPY_CALLBACK(target_0220a8a4, 0x98, 0x48);
    COPY_CALLBACK(target_0220a69c, 0x18, 0x200);
    COPY_CALLBACK(target_0220a69c, 0x58, 0x118);
    /* records 0x110 and 0x70 go to target_0220a964, 0xf0 to target_0220ac1c */
    u32 function110 = WORD(target_0220a244, 0x110);
    u32 adjust114 = WORD(target_0220a244, 0x114);
    u32 function70 = WORD(target_0220a244, 0x70);
    u32 adjust74 = WORD(target_0220a244, 0x74);
    COPY_CALLBACK(target_0220a71c, 0x18, 0x140);
    COPY_CALLBACK(target_0220a71c, 0x58, 0x80);
    COPY_CALLBACK(target_0220ac1c, 0x18, 0x98);
    WORD(target_0220a964, 0x18) = function110;
    u32 functionF0 = WORD(target_0220a244, 0xf0);
    u32 adjustF4 = WORD(target_0220a244, 0xf4);
    WORD(target_0220a964, 0x1c) = adjust114 - THIS_ADJUST;
    WORD(target_0220a964, 0x58) = function70;
    WORD(target_0220ac1c, 0x58) = functionF0;
    WORD(target_0220a964, 0x5c) = adjust74 - THIS_ADJUST;
    WORD(target_0220ac1c, 0x5c) = adjustF4 - THIS_ADJUST;
    COPY_CALLBACK(target_0220ac1c, 0x98, 0xc0);
    COPY_CALLBACK(target_0220a79c, 0x18, 0x30);
    COPY_CALLBACK(target_0220a79c, 0x58, 0x40);
    COPY_CALLBACK(gArrangementLayout, 0x618, 0xc8);
    COPY_CALLBACK(gArrangementLayout, 0x658, 0xb8);
    COPY_CALLBACK(gArrangementLayout, 0x698, 0x10);
    COPY_CALLBACK(gArrangementLayout, 0x6d8, 0x1c8);
    COPY_CALLBACK(gArrangementLayout, 0x718, 0x20);
    COPY_CALLBACK(gArrangementLayout, 0x758, 0x50);
    COPY_CALLBACK(gArrangementLayout, 0x798, 0xd0);
    COPY_CALLBACK(gArrangementLayout, 0x7d8, 0x28);
    COPY_CALLBACK(gArrangementLayout, 0x818, 0x1d0);
    COPY_CALLBACK(gArrangementLayout, 0x858, 0x268);
    COPY_CALLBACK(gArrangementLayout, 0x898, 0x8);
    COPY_CALLBACK(gArrangementLayout, 0x8d8, 0x2d8);
    COPY_CALLBACK(gArrangementLayout, 0x918, 0x58);
    COPY_CALLBACK(gArrangementLayout, 0x958, 0x18);
    COPY_CALLBACK(gArrangementLayout, 0x998, 0x0);
    COPY_CALLBACK(gArrangementLayout, 0x9d8, 0x3b0);
    COPY_CALLBACK(gArrangementLayout, 0xa18, 0x3a8);
    COPY_CALLBACK(gArrangementLayout, 0xa58, 0x3a0);
    COPY_CALLBACK(gArrangementLayout, 0xa98, 0x398);
    COPY_CALLBACK(gArrangementLayout, 0xad8, 0x390);
    COPY_CALLBACK(gArrangementLayout, 0xb18, 0x388);
    COPY_CALLBACK(gArrangementLayout, 0xb58, 0x380);
    COPY_CALLBACK(gArrangementLayout, 0xb98, 0x378);
    COPY_CALLBACK(gArrangementLayout, 0xbd8, 0x370);
    COPY_CALLBACK(gArrangementLayout, 0xc18, 0x368);
    COPY_CALLBACK(target_0220b29c, 0x18, 0x348);
    COPY_CALLBACK(target_0220b29c, 0x58, 0x340);
    COPY_CALLBACK(target_0220b29c, 0x98, 0x338);
    COPY_CALLBACK(target_0220b29c, 0xd8, 0x330);
    COPY_CALLBACK(target_0220b29c, 0x118, 0x328);
    COPY_CALLBACK(target_0220b29c, 0x198, 0x320);
    COPY_CALLBACK(target_0220b29c, 0x1d8, 0x318);
    COPY_CALLBACK(target_0220b29c, 0x218, 0x310);
    COPY_CALLBACK(target_0220ae9c, 0x18, 0x300);
    COPY_CALLBACK(target_0220ae9c, 0x58, 0x2f8);
    COPY_CALLBACK(target_0220ae9c, 0x98, 0x2f0);
    COPY_CALLBACK(target_0220ae9c, 0xd8, 0x2e8);
    COPY_CALLBACK(target_0220ae9c, 0x118, 0x2e0);
    COPY_CALLBACK(target_0220b09c, 0x18, 0x2d0);
    COPY_CALLBACK(target_0220b09c, 0x58, 0x2c8);
    COPY_CALLBACK(target_0220b09c, 0x98, 0x2c0);
    COPY_CALLBACK(target_0220b09c, 0xd8, 0x2b8);
    COPY_CALLBACK(target_0220b09c, 0x118, 0x2b0);
}

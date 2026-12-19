/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSoundGlobals main_0208c130_usa
#define ClearDtcmPair main_02092634_usa
#define ClearGlobalFlags5 main_020a2ee0_usa
#define ClearGlobalField4 main_020a5fd8_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 ClearSoundGlobals(void)
{
    *(volatile u32 *)(0x21d2940u + 8u) = 0u;
    *(volatile u32 *)0x21d2940u = 0u;
    *(volatile u32 *)(0x21d2940u + 4u) = 0u;
    return 0x21d2940u;
}

u32 ClearDtcmPair(void)
{
    *(volatile u32 *)(0x27e0060u + 4u) = 0u;
    *(volatile u32 *)0x27e0060u = 0u;
    return 0x27e0060u;
}

u32 ClearGlobalFlags5(void)
{
    *(volatile u8 *)(0x21d7b80u + 0x25u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x26u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x27u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x28u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x29u) = 0u;
    return 0x21d7b80u;
}

u32 ClearGlobalField4(void)
{
    *(volatile u32 *)(0x21dd680u + 4u) = 0u;
    return 0x21dd680u;
}

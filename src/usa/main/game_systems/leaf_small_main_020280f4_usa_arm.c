/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetUnusedSceneGlobals main_020280f4_usa
#define ResetGameMakerGlobals main_02028168_usa
#define ResetGraphicsMenuGlobals main_020281ec_usa
#define ResetArrangementGlobals main_02028250_usa
#define ResetComicHomeGlobals main_0202828c_usa
#define GetLessonProgress main_0202a4b4_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 ResetUnusedSceneGlobals(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x4cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x15cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x100u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xa4u) = 0u;
    return 0x21a2b5cu;
}

u32 ResetGameMakerGlobals(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x154u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x158u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x14cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x148u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x78u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xau) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x140u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x13cu) = 0u;
    return 0x21a2b5cu;
}

u32 ResetGraphicsMenuGlobals(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x10cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x108u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x44u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x48u) = 0u;
    return 0x21a2b5cu;
}

u32 ResetArrangementGlobals(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0xc4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xc0u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xfu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x98u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xeu) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xacu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x9cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xa0u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0x19u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xb0u) = 0u;
    return 0x21a2b5cu;
}

u32 ResetComicHomeGlobals(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0xb4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xbcu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xccu) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0x12u) = 0u;
    return 0x21a2b5cu;
}

u32 GetLessonProgress(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u8 *)(((arg0 + (arg1 + (arg1 << 1))) + arg2) + 0xa8bu);
    return v0;
}

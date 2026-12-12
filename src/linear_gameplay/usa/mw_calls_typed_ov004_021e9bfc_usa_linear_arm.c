/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneToMode15 ov004_021e9bfc_usa_linear
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define gEditLock target_021a2c24
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 CloseSceneFileAndWaitDevice(s32, s32);
extern u8 gEditLock[];
extern u8 target_021a2cd4[];
extern u8 gSaveManager[];
extern u8 target_021b5d24[];
extern u8 gSaveManagerHigh[];
extern void RequestSceneMode(u32, u32);

void ExitSceneToMode15(void * arg0) {
    CloseSceneFileAndWaitDevice(((u32)gSaveManager), ((u32)target_021b5d24));
    *(u32 *)((((u32)gSaveManagerHigh) + 0xb2c)) = ((u32)target_021b5d24);
    u32 value1 = *(u32 *)((((u32)arg0) + 0x10));
    RequestSceneMode(value1, 0xfu);
    *(u8 *)((((u32)target_021a2cd4) + 0x1c)) = 1;
    *(u32 *)(((u32)gEditLock)) = 2;
}


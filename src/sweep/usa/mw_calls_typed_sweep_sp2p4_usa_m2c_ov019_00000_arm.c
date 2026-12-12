/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameEditorScene_021de4e0 ov019_021de4e0_usa_m2c_sweep_sp2p4_natural
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define InitSceneSprite target_020322c4
#define InitSoundHandle target_02005b54
#define InitWidgetArray target_0201683c
#define ConstructPaletteResource target_02007930
#define ConstructMenuWidget target_02012a90
#define ConstructSceneRecordWidget target_02033220
#define MemFill32_0209561c target_0209561c
#define DestructImageBuffer target_01ff81fc
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ConstructResourceHandle target_0200138c
#define ClearFiveWords target_02001c34
#define InitTextStringBuffer target_0200c034
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define DestructWidgetParts_0203237c target_0203237c
#define ConstructSceneBaseControls target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 DestructImageBuffer();
 ConstructMicrogameRuntime_01ff9bc0();
 ConstructResourceHandle();
 ClearFiveWords();
 InitSoundHandle();
 ConstructPaletteResource();
 ConstructSceneControlBase();
 InitTextStringBuffer();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 ConstructListControl();
 DestructWidget_02012898();
 ConstructMenuWidget();
 InitWidgetArray();
 InitSceneSprite();
 DestructWidgetParts_0203237c();
 ConstructSceneRecordWidget();
 ConstructSceneBaseControls();
 ConstructSceneTextWidget();
 InitPromptSprite();
 MemFill32_0209561c();
 ConstructArrayElements();
extern M2C_UNK target_0220be54;
extern M2C_UNK target_0220c104;
extern M2C_UNK target_0220c164;
extern M2C_UNK target_0220c1d4;

void * ConstructMicrogameEditorScene_021de4e0(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    ConstructResourceHandle(arg0 + 0x5FEDC);
    ConstructSceneBaseControls(arg0, &target_0220be54);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220c104;
    M2C_FIELD(arg0, M2C_UNK **, 0x5FEDC) = &target_0220c1d4;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220c164;
    ConstructPaletteResource(arg0 + 0x24E8);
    ConstructPaletteResource(arg0 + 0x24F4);
    ConstructImageBuffer(arg0 + 0x2500);
    ConstructImageBuffer(arg0 + 0x2528);
    ConstructImageBuffer(arg0 + 0x2550);
    ConstructImageBuffer(arg0 + 0x2578);
    ConstructImageBuffer(arg0 + 0x25A0);
    ConstructImageBuffer(arg0 + 0x25C8);
    ConstructArrayElements(arg0 + 0x25F0, 0xF, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(arg0 + 0x2848);
    ConstructImageBuffer(arg0 + 0x2870);
    ConstructImageBuffer(arg0 + 0x2898);
    ConstructImageBuffer(arg0 + 0x28C0);
    ConstructSceneControlBase(arg0 + 0x28E8);
    ConstructSceneControlBase(arg0 + 0x28FC);
    ConstructSceneControlBase(arg0 + 0x2910);
    ConstructSceneControlBase(arg0 + 0x2924);
    ConstructSceneControlBase(arg0 + 0x2938);
    ConstructSceneControlBase(arg0 + 0x294C);
    ConstructSceneControlBase(arg0 + 0x2960);
    ConstructSceneControlBase(arg0 + 0x2974);
    ConstructSceneControlBase(arg0 + 0x2988);
    ConstructSceneControlBase(arg0 + 0x299C);
    ConstructSceneControlBase(arg0 + 0x29B0);
    ConstructSceneControlBase(arg0 + 0x29C4);
    InitSoundHandle(arg0 + 0x29D8);
    InitSoundHandle(arg0 + 0x29E0);
    InitSoundHandle(arg0 + 0x29E8);
    ConstructMenuControlBaseB(arg0 + 0x29F0);
    ConstructArrayElements(arg0 + 0x2AC8, 0x1E, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x55E8);
    ConstructArrayElements(arg0 + 0x56C0, 9, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x63B0);
    ConstructArrayElements(arg0 + 0x6488, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x6E98);
    ConstructArrayElements(arg0 + 0x6F70, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x7810);
    ConstructArrayElements(arg0 + 0x78E8, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x7BC8);
    ConstructWidget_0200dcd0(arg0 + 0x7CA0);
    ConstructWidgetList_02011758(arg0 + 0x7D68);
    ConstructArrayElements(arg0 + 0x7ED8, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x9468, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xA9F8);
    ConstructArrayElements(arg0 + 0xAAD0, 0x20, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xD8D0);
    ConstructArrayElements(arg0 + 0xD9A8, 0xC, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSceneSprite(arg0 + 0xEAE8);
    ConstructMenuControlBaseB(arg0 + 0xEC00);
    ConstructMenuControlBaseB(arg0 + 0xECD8);
    ConstructArrayElements(arg0 + 0xEDB0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xF370);
    ConstructArrayElements(arg0 + 0xF448, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSceneSprite(arg0 + 0xF5B8);
    InitSceneSprite(arg0 + 0xF6D0);
    ConstructMenuControlBaseB(arg0 + 0xF7E8);
    ConstructArrayElements(arg0 + 0xF8C0, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSceneSprite(arg0 + 0xFD10);
    ConstructMenuControlBaseB(arg0 + 0xFE28);
    ConstructArrayElements(arg0 + 0xFF00, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSceneSprite(arg0 + 0x10ED0);
    ConstructMenuControlBaseB(arg0 + 0x10FE8);
    ConstructArrayElements(arg0 + 0x110C0, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x117F0);
    ConstructArrayElements(arg0 + 0x118C8, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x11A38);
    ConstructArrayElements(arg0 + 0x11B10, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x11C80);
    ConstructArrayElements(arg0 + 0x11D58, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x12768);
    ConstructArrayElements(arg0 + 0x12840, 0x16, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x147E0);
    ConstructArrayElements(arg0 + 0x148B8, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x15438);
    ConstructArrayElements(arg0 + 0x15510, 0xD, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x167C0);
    ConstructArrayElements(arg0 + 0x16898, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x17868);
    ConstructArrayElements(arg0 + 0x17940, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x18070);
    ConstructArrayElements(arg0 + 0x18148, 4, 0x118, InitSceneSprite, DestructWidgetParts_0203237c);
    ConstructArrayElements(arg0 + 0x185A8, 0x21, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1B518);
    ConstructArrayElements(arg0 + 0x1B5F0, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1C450);
    ConstructArrayElements(arg0 + 0x1C528, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1CC58);
    ConstructArrayElements(arg0 + 0x1CD30, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1D460);
    ConstructArrayElements(arg0 + 0x1D538, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1DDD8);
    ConstructArrayElements(arg0 + 0x1DEB0, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1E5E0);
    ConstructArrayElements(arg0 + 0x1E6B8, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1EDE8);
    ConstructArrayElements(arg0 + 0x1EEC0, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSceneSprite(arg0 + 0x1F310);
    InitSceneSprite(arg0 + 0x1F428);
    ConstructMenuControlBaseB(arg0 + 0x1F540);
    ConstructArrayElements(arg0 + 0x1F618, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1F788);
    InitSceneSprite(arg0 + 0x1F860);
    ConstructArrayElements(arg0 + 0x1F978, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x20948);
    ConstructArrayElements(arg0 + 0x20A20, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x212C0, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x215A0);
    ConstructMenuControlBaseB(arg0 + 0x21678);
    ConstructMenuControlBaseB(arg0 + 0x21750);
    ConstructArrayElements(arg0 + 0x21828, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x22DB8, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x22F28);
    ConstructArrayElements(arg0 + 0x23000, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x232E0, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x24870, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x25E00, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x27390);
    ConstructArrayElements(arg0 + 0x27468, 0x28, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructSceneTextWidget(arg0 + 0x2ADE8);
    ConstructListControl(arg0 + 0x2B1D8);
    ConstructWidgetList_02011758(arg0 + 0x2B2B4);
    InitPromptSprite(arg0 + 0x2B424);
    ClearFiveWords(arg0 + 0x2B730);
    ConstructMenuWidget(arg0 + 0x2B878);
    ConstructMenuWidget(arg0 + 0x2B8F8);
    InitWidgetArray(arg0 + 0x2B978);
    InitWidgetArray(arg0 + 0x2B984);
    InitWidgetArray(arg0 + 0x2B990);
    ConstructMicrogameRuntime_01ff9bc0(arg0 + 0x2B99C);
    ConstructSceneRecordWidget(arg0 + 0x5DB80);
    ConstructSceneRecordWidget(arg0 + 0x5ED08);
    InitTextStringBuffer(arg0 + 0x5FE90);
    var_r2 = 0;
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B744) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B748) = 1;
    M2C_FIELD(arg0, s8 *, 0x2B74C) = 0;
    do {
        temp_r0 = arg0 + var_r2 + 0x2B000;
        var_r2 += 1;
        M2C_FIELD(temp_r0, s8 *, 0x74D) = 0;
    } while (var_r2 < 0xF);
    M2C_FIELD(arg0, s32 *, 0x2B75C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B760) = 0x7F;
    M2C_FIELD(arg0, s8 *, 0x2B764) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B765) = 1;
    M2C_FIELD(arg0, s32 *, 0x2B768) = -1;
    M2C_FIELD(arg0, s32 *, 0x2B76C) = 0;
    MemFill32_0209561c(arg0 + 0x2B770, 0, 0x78);
    MemFill32_0209561c(arg0 + 0x2B848, 0, 6);
    M2C_FIELD(arg0, s32 *, 0x2B7E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B7EC) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B7F0) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B7F1) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B7F2) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B7F3) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B7F4) = 4;
    M2C_FIELD(arg0, s32 *, 0x2B7F8) = 2;
    M2C_FIELD(arg0, s32 *, 0x2B7FC) = 2;
    M2C_FIELD(arg0, s16 *, 0x2B800) = 0x60;
    M2C_FIELD(arg0, s16 *, 0x2B802) = 0x40;
    M2C_FIELD(arg0, s16 *, 0x2B804) = 0x60;
    M2C_FIELD(arg0, s16 *, 0x2B806) = 0x40;
    M2C_FIELD(arg0, s32 *, 0x2B808) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B80C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B810) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B814) = -1;
    M2C_FIELD(arg0, s32 *, 0x2B818) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B81C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B820) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B828) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B82C) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B82E) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B830) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B832) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B834) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B836) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B838) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B83A) = 0;
    M2C_FIELD(arg0, s16 *, 0x2B83C) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B83E) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B850) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B854) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B858) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B85C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B860) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B864) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B868) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B86C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B870) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B874) = 0;
    return arg0;
}


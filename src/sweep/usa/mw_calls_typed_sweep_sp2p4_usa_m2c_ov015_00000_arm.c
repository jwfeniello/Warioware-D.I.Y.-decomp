/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructRuleEditorScene ov015_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define InitSoundHandle target_02005b54
#define DestructImageBufferC target_02008c44
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define InitPromptSprite target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
#define HandleEditorPromptButtonWithSelection target_021e33f8
#define UpdateRecordPlaybackClock target_021e3468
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
 ConstructResourceHandle();
 InitSoundHandle();
 ConstructSceneControlBase();
 DestructImageBufferC();
 ConstructMenuControlBaseB();
 InitCallbackWidget();
 ConstructListControl();
 InitWidgetArray();
 ConstructSceneBaseControls();
 ConstructPromptSprite();
 ConstructSceneMenuControls();
 InitPromptSprite();
 ConstructArrayElements();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_02012898();
M2C_UNK DestructWidget_020129c0();
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK HandleEditorPromptButtonWithSelection;
extern M2C_UNK UpdateRecordPlaybackClock;

void * ConstructRuleEditorScene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x21AA8);
    ConstructSceneBaseControls(arg0, &target_021e316c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &UpdateRecordPlaybackClock;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &HandleEditorPromptButtonWithSelection;
    ConstructImageBuffer(((void *)arg0) + 0x124D8);
    ConstructImageBuffer(((void *)arg0) + 0x12500);
    InitWidgetArray(((void *)arg0) + 0x12528);
    ConstructSceneControlBase(((void *)arg0) + 0x12534);
    ConstructSceneControlBase(((void *)arg0) + 0x12548);
    ConstructSceneControlBase(((void *)arg0) + 0x1255C);
    ConstructArrayElements(((void *)arg0) + 0x12570, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x12598);
    InitSoundHandle(((void *)arg0) + 0x125AC);
    InitCallbackWidget(((void *)arg0) + 0x125B4);
    ConstructArrayElements(((void *)arg0) + 0x1269C, 2, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(((void *)arg0) + 0x12984);
    ConstructArrayElements(((void *)arg0) + 0x12A5C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x1301C);
    ConstructArrayElements(((void *)arg0) + 0x130F4, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x136B4);
    ConstructArrayElements(((void *)arg0) + 0x1378C, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x13A6C);
    ConstructArrayElements(((void *)arg0) + 0x13B44, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x13E24);
    ConstructArrayElements(((void *)arg0) + 0x13EFC, 0x11, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x1576C);
    ConstructArrayElements(((void *)arg0) + 0x15844, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x15B24);
    ConstructArrayElements(((void *)arg0) + 0x15BFC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(((void *)arg0) + 0x15EDC);
    ConstructListControl(((void *)arg0) + 0x1606C);
    InitPromptSprite(((void *)arg0) + 0x16148);
    ConstructSceneMenuControls(((void *)arg0) + 0x16454);
    M2C_FIELD(arg0, s32 *, 0x124C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x124CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x124D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x124D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x21AA0) = 0;
    M2C_FIELD(arg0, s32 *, 0x21AA4) = 0;
    return arg0;
}


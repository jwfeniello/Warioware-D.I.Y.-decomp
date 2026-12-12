/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructPromptScene ov016_021de4e0_usa_m2c_stackargs_control_sweep_sp2p4_init_chain_54
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructImageBuffer target_01ff81c4
#define ConstructSceneControlBase target_02008c18
#define ConstructWidget_0200dcd0 target_0200dcd0
#define DestructImageBufferC target_02008c44
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define InitSceneControlBase target_02040814
#define InitPromptSprite target_02046ad8
#define ConstructResourceHandle target_0200138c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ** ConstructWidget_0200dcd0(M2C_UNK **);
extern M2C_UNK target_021e55fc;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK target_021e5b2c;
s32 DestructWidget_02012898(void *);
void * DestructImageBufferC(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBaseControls(void *, void *);
void * ConstructPromptSprite(void *);
void * ConstructSceneMenuControls(void *);
void * InitSceneControlBase(void *);
void * InitPromptSprite(void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void ConstructSceneControlBase(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructPromptScene(void *arg0) {
    void *outgoing_0;

    ConstructResourceHandle(arg0 + 0x17D40);
    ConstructSceneBaseControls(arg0, &target_021e55fc);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &target_021e5b2c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    ConstructImageBuffer(arg0 + 0x24E8);
    ConstructImageBuffer(arg0 + 0x2510);
    outgoing_0 = DestructImageBufferC;
    ConstructArrayElements(arg0 + 0x2538, 0xB, 0x14, ConstructSceneControlBase, outgoing_0);
    ConstructSceneControlBase(arg0 + 0x2614);
    ConstructMenuControlBaseB(arg0 + 0x2628);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x2700, 9, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x33F0);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x34C8, 0xA, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x4328);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x4400, 9, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x50F0);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x51C8, 3, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x5618);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x56F0, 3, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x5B40);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x5C18, 6, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x64B8);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x6590, 9, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x7280);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x7358, 0x10, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x8A58);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x8B30, 1, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructMenuControlBaseB(arg0 + 0x8CA0);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x8D78, 2, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructWidget_0200dcd0(arg0 + 0x9058);
    ConstructMenuControlBaseB(arg0 + 0x9120);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x91F8, 2, 0x170, ConstructWidgetList_02011758, outgoing_0);
    InitSceneControlBase(arg0 + 0x94D8);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(arg0 + 0x9794, 0x1D, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructPromptSprite(arg0 + 0xC144);
    ConstructListControl(arg0 + 0xC2D4);
    InitPromptSprite(arg0 + 0xC3B0);
    ConstructSceneMenuControls(arg0 + 0xC6F4);
    M2C_FIELD(arg0, s8 *, 0xC6DC) = M2C_FIELD(arg0, s32 *, 0xC6D8) = M2C_FIELD(arg0, s32 *, 0xC6D4) = M2C_FIELD(arg0, s32 *, 0xC6D0) = M2C_FIELD(arg0, s32 *, 0xC6CC) = M2C_FIELD(arg0, s32 *, 0xC6C8) = M2C_FIELD(arg0, s32 *, 0xC6C4) = M2C_FIELD(arg0, s32 *, 0xC6C0) = M2C_FIELD(arg0, s32 *, 0xC6BC) = M2C_FIELD(arg0, s32 *, 0x24DC) = M2C_FIELD(arg0, s32 *, 0x24D8) = M2C_FIELD(arg0, s32 *, 0x24CC) = M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC6E8) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0xC6EC) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0xC6F0) = 0x200;
    return arg0;
}


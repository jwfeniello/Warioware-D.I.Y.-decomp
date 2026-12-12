/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpToScriptRecord main_02034f8c_usa_signed_state
#define CopyRecord target_02034ca8
#define DestructImageBuffer target_01ff81fc
#define ConstructVirtualBaseWithVtt target_02002090
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define DestructImageBufferC target_02008c44
#define DestroyMemberAt20 target_0200cd04
#define IteratorAdd target_02010c90
#define EraseWidgetVectorItem target_020112ec
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define WriteRuleBits target_0202d610
#define DestructTextLabel target_0204364c
#define DestroyWidgetPanelMembers target_02043f0c
#define AllocChannelBufferAligned target_0201e23c
#define _s32_div_f target_020b3f68
#define GetTouchHistoryEntry target_02005950
#define ByteSwap16 target_02019234
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define GetEntryAt target_0201168c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define MemCopyWrapper target_0201856c
#define ClampChannelLength target_02018934
#define FreeChannelBuffers_0201a950 target_0201a950
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define ResetSlotQueue target_0201a9e8
#define CallChannelFreeCallback target_0201e2ac
#define DestroySceneWidgetResources target_02035ad4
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


M2C_UNK DestructImageBuffer();
M2C_UNK ConstructVirtualBaseWithVtt();
M2C_UNK FreeHeapLocked();
M2C_UNK OperatorDelete_02002878();
M2C_UNK DestroySoundHandle();
M2C_UNK DestructImageBufferC();
M2C_UNK DestroyMemberAt20();
M2C_UNK IteratorAdd();
M2C_UNK EraseWidgetVectorItem();
M2C_UNK DestructWidgetList_02011b80();
M2C_UNK DestructWidget_02012898();
M2C_UNK DestructWidgetList_02012908();
M2C_UNK WriteRuleBits();
M2C_UNK DestructTextLabel();
M2C_UNK DestroyWidgetPanelMembers();
extern M2C_UNK target_020c1628;
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;
extern s32 *target_021a2b34;
extern s32 target_020c97d8;
s32 * CopyRecord(s32 *, s32 *);
s32 AllocChannelBufferAligned(void *, s32);
s32 _s32_div_f(s32, s32);
u16 * GetTouchHistoryEntry(void *, s32);
u16 ByteSwap16();
u16 GetReceiveBufferSize(s32);
u16 GetSendBufferSize(s32);
void ** GetEntryAt();
void PushAnimationKeyframe(void *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(void *);
void MemCopyWrapper(s32);
void ClampChannelLength(void *, u32);
void FreeChannelBuffers_0201a950(void *);
void FreeChannelPtrIfSet_0201a9a0(s32 *, void *);
void FreeChannelPtrIfSet_0201a9c4(s32 *, void *);
void ResetSlotQueue(void *);
void CallChannelFreeCallback(void *, s32);
void DestroySceneWidgetResources();

void JumpToScriptRecord(void *arg0, s32 arg1) {
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0xD8)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
    int num=arg1;
    CopyRecord(arg0 + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
}

/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneControlBaseDeleting main_020353fc_usa_deleting
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define ConstructVirtualBaseWithVtt target_02002090
#define DestructImageBufferC target_02008c44
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define DestroySceneWidgetResources target_02035ad4
#define DestructTextLabel target_0204364c
#define DestroyWidgetPanelMembers target_02043f0c
#define OperatorDelete_02002878 target_02002878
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;
extern s32 DestructImageBuffer();
extern s32 ConstructVirtualBaseWithVtt();
extern s32 DestroySoundHandle();
extern s32 DestructImageBufferC();
extern s32 DestroyMemberAt20();
extern s32 DestructWidgetList_02011b80();
extern s32 DestructWidget_02012898();
extern s32 DestructWidgetList_02012908();
extern s32 DestroySceneWidgetResources();
extern s32 DestructTextLabel();
extern s32 DestroyWidgetPanelMembers();
extern s32 target_020c1628;

extern void OperatorDelete_02002878(void *);
void * DestructSceneControlBaseDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c1998;
    M2C_FIELD(arg0, M2C_UNK **, 0x24C8) = &target_020c1a68;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c19f8;
    DestroySceneWidgetResources(arg0);
    DestructTextLabel(((void *)arg0) + 0x23E8);
    DestructImageBufferC(((void *)arg0) + 0x238C);
    DestructImageBuffer(((void *)arg0) + 0x2364);
    DestructImageBuffer(((void *)arg0) + 0x233C);
    DestroyWidgetPanelMembers(((void *)arg0) + 0xEDC);
    DestroySoundHandle((s32) (((void *)arg0) + 0xED4));
    DestroyMemberAt20((s32) (((void *)arg0) + 0xE38));
    DestroySoundHandle((s32) (((void *)arg0) + 0xE0C));
    DestroyMemberAt20((s32) (((void *)arg0) + 0xD70));
    DestroySoundHandle((s32) (((void *)arg0) + 0xD44));
    DestroyMemberAt20((s32) (((void *)arg0) + 0xCA8));
    DestructWidget_02012898((s32) (((void *)arg0) + 0xB14));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x9A4));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x834));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x6C4));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x554));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x3E4));
    DestructWidget_02012898((s32) (((void *)arg0) + 0x274));
    DestructWidgetList_02012908(((void *)arg0) + 0x19C);
    DestroySoundHandle((s32) (((void *)arg0) + 0x128));
    DestroySoundHandle((s32) (((void *)arg0) + 0x120));
    DestructWidgetList_02011b80(((void *)arg0) + 0x38);
    ConstructVirtualBaseWithVtt((s32 **) arg0, &target_020c1628);
    OperatorDelete_02002878(arg0);
    return arg0;
}

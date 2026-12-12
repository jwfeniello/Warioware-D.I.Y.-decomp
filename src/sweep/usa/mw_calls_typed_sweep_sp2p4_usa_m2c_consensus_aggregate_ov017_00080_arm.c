/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectGridPanel_021ebf90 ov017_021ebf90_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SeekControlAnimationToEnd target_0200e360
#define ShowControlWithParams target_02012198
#define OpenEditorGridPanel target_021ebca4
#define DrawEditorObjectNameAndShow target_021ec440
#define WriteCanvasToEditTarget target_021f51f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
u32 SeekControlAnimationToEnd(void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void OpenEditorGridPanel(void *);
void DrawEditorObjectNameAndShow(void *);
void WriteCanvasToEditTarget(void *);

void OpenEditorObjectGridPanel_021ebf90(void *arg0) {
    WriteCanvasToEditTarget(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CDBC) = -1;
    OpenEditorGridPanel(arg0);
    DrawEditorObjectNameAndShow(arg0);
    SeekControlAnimationToEnd(arg0 + 0xC84);
    ShowControlWithParams(arg0 + 0x1BE28, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x1bedc) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x16;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x10;
}


/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveGraphicsEditorRecord_021f61d4 ov017_021f61d4_usa_semantic_lines
#define WriteChecksummedSaveBlock target_0202c45c_a4
#define CommitSaveWithWorkerSync target_0202c25c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

typedef unsigned int uint;
typedef int bool;
struct Data_func_ov017_021f61d4_arg0 {
    u8 padding_0[9500];
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[108712];
    u8 field_1cdcc;
    u8 field_1cdcd;
};
extern s32 CommitSaveWithWorkerSync(s32);
extern u8 target_021a2c24[];
extern u8 target_021a2c94[];
extern u8 target_021a2d24[];
extern u8 target_021cad24[];
extern void WriteChecksummedSaveBlock(s32, s32, u32 *, u32);

void SaveGraphicsEditorRecord_021f61d4(struct Data_func_ov017_021f61d4_arg0 *arg0)

{
  if (arg0->field_1cdcc != '\0') {
    if ((*(s32 *)target_021a2c24) == 3) {
      if ((*(s32 *)target_021a2c94) == 2) {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),3,(uint *)arg0->field_251c,0xe00);
      }
      else {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),2,(uint *)arg0->field_251c,0xe00);
      }
    }
    else if ((*(s32 *)target_021a2c94) == 2) {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),1,(uint *)arg0->field_251c,0xe00);
    }
    else {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),0,(uint *)arg0->field_251c,0xe00);
    }
    arg0->field_1cdcc = '\0';
    (*(s8 *)(target_021cad24+0xb08)) = '\x01';
  }
  if (arg0->field_1cdcd != '\0') {
    if ((*(s32 *)target_021a2c24) == 3) {
      if ((*(s32 *)target_021a2c94) == 2) {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),7,(uint *)arg0->field_2520,0xb000);
      }
      else {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),6,(uint *)arg0->field_2520,0xb000);
      }
    }
    else if ((*(s32 *)target_021a2c94) == 2) {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),5,(uint *)arg0->field_2520,0xb000);
    }
    else {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),4,(uint *)arg0->field_2520,0xb000);
    }
    arg0->field_1cdcd = '\0';
    (*(s8 *)(target_021cad24+0xb08)) = '\x01';
  }
  if ((*(u8 *)(target_021cad24+0xb08)) == '\0') {
    return;
  }
  CommitSaveWithWorkerSync(((u32)target_021a2d24));
  return;
}


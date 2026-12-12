/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMusicPromptButtonYes ov018_021e6358_usa_input_points
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020c975c,target_02207820;extern void ActivateButtonAndPlaySound(),AnimatePromptTextFromTable();

void HandleMusicPromptButtonYes(void *actor,void *p){struct Point {s32 x,y;} first,second;
u32 keys=M2C_FIELD(&target_020c975c,u8 *,120)?M2C_FIELD(&target_020c975c,u32 *,8):0;
if ((keys&16)||(keys&1)||(keys&32)||(keys&2048))return;
ActivateButtonAndPlaySound(actor,p,1,1,1);AnimatePromptTextFromTable(actor,p,0,0);
first.x=M2C_FIELD(&target_02207820,s32 *,288);
first.y=M2C_FIELD(&target_02207820,s32 *,292)-112;
*(struct Point*)((u8*)p+108)=first;
second.x=M2C_FIELD(&target_02207820,s32 *,280);
second.y=M2C_FIELD(&target_02207820,s32 *,284)-112;
*(struct Point*)((u8*)actor+148)=second;
}

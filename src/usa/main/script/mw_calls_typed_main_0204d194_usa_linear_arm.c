/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseScriptButton2 main_0204d194_usa_linear
#define gScriptVariables target_021cc9dc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gScriptVariables[];

void ChooseScriptButton2(void) {
    *(u32 *)(((u32)gScriptVariables)) = 0;
    *(u32 *)((((u32)gScriptVariables) + 0x4)) = 2;
}


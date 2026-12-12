/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferMenuState ov005_021f9064_usa_nested
#define SetTransferMenuAction target_021f8598
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define HideTransferPromptAndRestart target_021fbd50_a2040643304
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef struct { u32 words[2]; } GameWords2;
extern u8 target_022053a0[];
extern void SetTransferMenuAction(void *, s32);
extern void UpdateTransferEntryScrollAnimation(void *, s32);
extern void HideTransferPromptAndRestart(void *, s32, GameWords2, s32);
extern void UpdateTransferChoiceWidgets(void *, void *, s32, s32);

void ResetTransferMenuState(void * arg0) {
    struct Node_4adc { u8 prefix[368]; u8 value; };
    struct Node_4adc *member=(struct Node_4adc *)((u8 *)arg0+19164);

    UpdateTransferEntryScrollAnimation((void *)(((u32)arg0)), 0);
    UpdateTransferChoiceWidgets((void *)(((u32)arg0)), (void *)((((u32)((u8 *)member+368)))), 1, 0);
    SetTransferMenuAction((void *)(((u32)arg0)), 0);
    GameWords2 value0 = *(GameWords2 *)(((u32)target_022053a0));
    HideTransferPromptAndRestart((void *)(((u32)arg0)), 0, value0, 0);
}


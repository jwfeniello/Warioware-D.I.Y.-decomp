/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptD08 ov005_021e9638_usa_table_scans
#define ConfigureTransferPrompt target_021fff34
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_02204fa0[];
extern void ConfigureTransferPrompt();

typedef struct {
  u32 x, y;
} Coord;

void ShowTransferPromptD08(void *arg0) {
  ConfigureTransferPrompt(arg0, 1, 1,
                  *(const Coord *)((const u8 *)target_02204fa0 + 0xD08));
}

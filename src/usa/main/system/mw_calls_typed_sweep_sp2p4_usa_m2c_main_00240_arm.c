/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadFonts main_0200781c_usa_m2c_sweep_sp2p4_byte
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
#define SetRomDirectory target_0200136c
/* NAMES END */
void SetRomDirectory();
void NNS_G2dFontInitAuto();
int LoadFile();

extern char target_020bff58[];         /* "Common", the folder */
extern char target_020bff60[];         /* "LCFont_08.NFTR" */
extern char target_020bff70[];         /* "LCFont_10.NFTR" */
extern char target_020bff80[];         /* "MenuFont00_10.NFTR" */

/* The fonts of the game. `files` and `fonts` have five places; only the
 * three used here are known. fonts[2] + 0x10 is gFont. */
typedef struct FontSet {
    int files[6];                      /* 0x00 the loaded files: 0, 1 and 4 */
    int fonts[5][2];                   /* 0x18 the NNSG2dFont of each file */
} FontSet;

/* Loads the three font files and sets up a font on each. */
void LoadFonts(FontSet *set) {
    SetRomDirectory(target_020bff58);
    set->files[0] = LoadFile(target_020bff60, 0);
    set->files[1] = LoadFile(target_020bff70, 0);
    set->files[4] = LoadFile(target_020bff80, 0);
    NNS_G2dFontInitAuto(set->fonts[0], set->files[0]);
    NNS_G2dFontInitAuto(set->fonts[1], set->files[1]);
    NNS_G2dFontInitAuto(set->fonts[4], set->files[4]);
}

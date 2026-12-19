/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadFonts main_0200781c_usa_m2c_sweep_sp2p4_byte
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
#define SetRomDirectory target_0200136c
#define str_Common target_020bff58
#define str_LCFont_08_NFTR target_020bff60
#define str_LCFont_10_NFTR target_020bff70
#define str_MenuFont00_10_NFTR target_020bff80
/* NAMES END */
void SetRomDirectory();
void NNS_G2dFontInitAuto();
int LoadFile();

extern char str_Common[];         /* "Common", the folder */
extern char str_LCFont_08_NFTR[];         /* "LCFont_08.NFTR" */
extern char str_LCFont_10_NFTR[];         /* "LCFont_10.NFTR" */
extern char str_MenuFont00_10_NFTR[];         /* "MenuFont00_10.NFTR" */

/* The fonts of the game. `files` and `fonts` have five places; only the
 * three used here are known. fonts[1] is gFont. */
typedef struct FontSet {
    int files[6];                      /* 0x00 the loaded files: 0, 1 and 4 */
    int fonts[5][2];                   /* 0x18 the NNSG2dFont of each file */
} FontSet;

/* Loads the three font files and sets up a font on each. */
void LoadFonts(FontSet *set) {
    SetRomDirectory(str_Common);
    set->files[0] = LoadFile(str_LCFont_08_NFTR, 0);
    set->files[1] = LoadFile(str_LCFont_10_NFTR, 0);
    set->files[4] = LoadFile(str_MenuFont00_10_NFTR, 0);
    NNS_G2dFontInitAuto(set->fonts[0], set->files[0]);
    NNS_G2dFontInitAuto(set->fonts[1], set->files[1]);
    NNS_G2dFontInitAuto(set->fonts[4], set->files[4]);
}

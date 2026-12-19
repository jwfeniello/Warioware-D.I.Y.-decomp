/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatCaseBrand main_02042e48_usa_m2c
#define sprintf target_020ab084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CountTextCharacters target_0200b4f0
/* NAMES END */
void sprintf();
extern char target_020c20fc[];     /* "%s\n%s" */
extern char target_020c2104[];     /* "%s %s" */
extern int gMessageBank;
int CountTextCharacters();
int GetMessageString();

/* Messages 0x11 "Software", 0x12 "Music", 0x13 "Publishing". */
#define MESSAGE_COMPANY_SUFFIX 0x11

/* The company name on a package: the brand with "Software", "Music" or
 * "Publishing" for the kind of creation (enum SaveKind), on a line of its
 * own unless the brand is a single character. */
void FormatCaseBrand(int out, int brand, int kind) {
    if (CountTextCharacters(brand) > 1) {
        sprintf(out, target_020c20fc, brand, GetMessageString(&gMessageBank, kind + MESSAGE_COMPANY_SUFFIX));
        return;
    }
    sprintf(out, target_020c2104, brand, GetMessageString(&gMessageBank, kind + MESSAGE_COMPANY_SUFFIX));
}

/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferRecordArchive main_0202b44c_usa_m2c_sweep_sp2p4_natural_o2p
#define ClearBuffer100 target_0202d760
#define DoNothing_0202d8d8 target_0202d8d8
#define GetRecordStatPrimary target_0202a5a0
#define GetSaveGroupEntryValue target_0202a350
#define IsValidArchiveHeader target_0202da58
#define LoadSaveArchiveResource target_0202b670
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ClearBuffer100();
M2C_UNK DoNothing_0202d8d8();
extern s32 GetRecordStatPrimary();
s32 GetSaveGroupEntryValue();
s32 IsValidArchiveHeader();
void LoadSaveArchiveResource();

void LoadTransferRecordArchive(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r0;
    void *temp_r1;

    var_r7 = 0;
    do {
        temp_r4 = arg0 + 0x23004 + (var_r7 << 8);
        ClearBuffer100(temp_r4);
        LoadSaveArchiveResource(arg0, temp_r4, arg1, 0U, var_r7, GetSaveGroupEntryValue(arg0, arg1, 0U, var_r7), 1, 0x100, 0, arg0);
        DoNothing_0202d8d8(temp_r4);
        IsValidArchiveHeader(temp_r4);
        var_r8 = 0;
loop_2:
        temp_r0 = GetRecordStatPrimary(arg0, arg1, var_r7, var_r8);
        temp_r1 = arg0 + (var_r7 << 8) + (var_r8 * 2) + 0x23000;
        var_r8 += 1;
        M2C_FIELD(temp_r1, u16 *, 0xB4) = temp_r0;
        if (var_r8 < 0xC) {
            goto loop_2;
        }
        var_r7 += 1;
    } while (var_r7 < 0x5B);
}


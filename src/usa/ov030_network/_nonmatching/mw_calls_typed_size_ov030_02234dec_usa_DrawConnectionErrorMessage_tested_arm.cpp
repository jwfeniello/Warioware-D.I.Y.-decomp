/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawConnectionErrorMessage ov030_02234dec_usa_DrawConnectionErrorMessage
#define DrawConnectionErrorMessage_data_0224eb78 target_0224eb78
#define DrawConnectionErrorMessage_data_0224eb8a target_0224eb8a
#define DrawConnectionErrorMessage_data_0224eb88 target_0224eb88
#define DrawConnectionErrorMessage_data_022513f0 target_022513f0
#define DWCi_GetParam2_ target_0222de88
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_MSGlGet target_0222e01c
#define OS_SNPrintf target_02092cfc
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_FNTlDrawStringEx target_0224323c
#define DWCi_FNTlDrawRect target_022432e8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int target_02255748, target_022556f8;
extern u8 DrawConnectionErrorMessage_data_0224eb78[];
extern u16 DrawConnectionErrorMessage_data_0224eb8a[], DrawConnectionErrorMessage_data_0224eb88[];
extern char DrawConnectionErrorMessage_data_022513f0[];
void DWCi_GetParam2_(int, int *);
int target_0222deb0(), DWCi_FNTlFormBgEx(int, int), DWCi_MSGlGet(int, int),
    OS_SNPrintf(char *, int, char *, ...), DWCi_CMNlFontFlag();
void target_022446c8(u16 *, char *, int), DWCi_FNTlDrawStringEx(int, int, int, int, int, u16 *, int),
    DWCi_FNTlDrawRect(int, int, int, int, int, int, int, int), target_02243454(int);
}

extern "C" void DrawConnectionErrorMessage() {
    int screen;
    int y;
    int x;
    int code;
    int message;
    int text;
    u16 wide[8];
    int mode;
    char number[8];
    DWCi_GetParam2_(0, &mode);
    code = target_02255748;
    if (code >= -20099)
        message = 0;
    else if (code >= -20100)
        message = 2;
    else if (code >= -20101)
        message = 19;
    else if (code >= -20107)
        message = 2;
    else if (code >= -20108)
        message = 18;
    else if (code >= -20109)
        message = 2;
    else if (code >= -20110)
        message = 3;
    else if (code >= -20999)
        message = 2;
    else if (code >= -22999)
        message = 0;
    else if (code >= -23999)
        message = 19;
    else if (code >= -49999)
        message = 0;
    else if (code >= -50002)
        message = 7;
    else if (code >= -50003)
        message = 5;
    else if (code >= -50098)
        message = 0;
    else if (code >= -50099)
        message = mode == 2 ? 5 : 7;
    else if (code >= -51098)
        message = 0;
    else if (code >= -51099)
        message = mode == 2 ? 5 : 8;
    else if (code >= -51102)
        message = 9;
    else if (code >= -51103)
        message = 5;
    else if (code >= -51199)
        message = 0;
    else if (code >= -51299)
        message = 20;
    else if (code >= -51302)
        message = 21;
    else if (code >= -51303)
        message = 4;
    else if (code >= -51999)
        message = 0;
    else if (code >= -52002)
        message = 10;
    else if (code >= -52003)
        message = 22;
    else if (code >= -52099)
        message = 0;
    else if (code >= -52103)
        message = 11;
    else if (code >= -52199)
        message = 0;
    else if (code >= -52203)
        message = 11;
    else if (code >= -52299)
        message = 0;
    else if (code >= -52399)
        message = 2;
    else if (code >= -52999)
        message = 0;
    else if (code >= -53299)
        message = 2;
    else
        message = 0;
    screen = DWCi_FNTlFormBgEx(0, DrawConnectionErrorMessage_data_0224eb78[target_0222deb0()]);
    text = DWCi_MSGlGet(target_022556f8, message);
    OS_SNPrintf(number, 8, DrawConnectionErrorMessage_data_022513f0, -target_02255748);
    target_022446c8(wide, number, 8);
    y = DrawConnectionErrorMessage_data_0224eb8a[target_0222deb0() * 2];
    x = DrawConnectionErrorMessage_data_0224eb88[target_0222deb0() * 2];
    DWCi_FNTlDrawStringEx(screen, x, y, 2, 10, wide, 0);
    if (message)
        DWCi_FNTlDrawRect(screen, 13, 60, 230, 94, 2, DWCi_CMNlFontFlag(), text);
    target_02243454(screen);
}

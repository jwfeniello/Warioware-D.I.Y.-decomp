/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSetupWindow ov030_0223e494_usa_InitSetupWindow
#define DWCi_GXlSetWndPlane target_02243698
#define DWCi_CEINlSetExCell target_022427d8
#define DWCi_TSKlForm target_02244b80
#define DWCi_CELLlSetPosition target_02242540
#define InitSetupWindow_data_0224ef24 target_0224ef24
#define InitSetupWindow_data_0224efd8 target_0224efd8
#define InitSetupWindow_data_0224ef2e target_0224ef2e
#define window_taskMove target_0223e894
#define InitSetupWindow_data_0224ef6a target_0224ef6a
#define InitSetupWindow_data_0224ef68 target_0224ef68
#define DWCi_MSGlGetEx target_0222e034
#define DWCi_FNTlFormEx target_02242dc0
#define DWCi_CELLlForm target_0224222c
#define G2x_SetBlendBrightness_ target_020913f0
#define DWCi_FNTlDrawRect target_022432e8
#define DWCi_GXlSetWndPosition target_02243580
#define SetLayoutScroll target_0223eb30
#define DWCi_CMNlFontFlag target_0222a058
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Six {
  u8 data[6];
};
struct Window {
  void *base, *map, *extra[2], *text, *task;
  u8 pad[3];
  signed char state;
  u8 style, unused, mode;
};
extern "C" {
extern u8 InitSetupWindow_data_0224ef24[], InitSetupWindow_data_0224efd8[], target_0224efe0[],
    target_0224ef4a[], InitSetupWindow_data_0224ef2e[], target_0223e834[], window_taskMove[];
extern u16 InitSetupWindow_data_0224ef6a[], InitSetupWindow_data_0224ef68[];
extern Window *target_022557bc;
extern int target_022556f8;
void *DWCi_MSGlGetEx(int, int, int, int), *target_022438b4(int, int),
    *DWCi_CEINlSetExCell(int, int, int),
    *DWCi_FNTlFormEx(int, int, int, int, int *, int),
    *DWCi_CELLlForm(int, int, int), *DWCi_TSKlForm(int, u8 *, int, int);
void G2x_SetBlendBrightness_(void *, int, int), DWCi_CELLlSetPosition(void *, int, int, int),
    target_02242630(void *, int, int),
    DWCi_FNTlDrawRect(void *, int, int, int, int, int, int, void *),
    target_022433bc(void *, int, int, void *, int),
    DWCi_GXlSetWndPlane(int, int, int, int), DWCi_GXlSetWndPosition(int, int, void *),
    SetLayoutScroll(int);
int DWCi_CMNlFontFlag();
}
extern "C" void InitSetupWindow(int message, int style,
                                                   u8 mode, int arg, int arg2) {
  Six colors = *(Six *)(InitSetupWindow_data_0224ef24 + 4);
  void *text = DWCi_MSGlGetEx(target_022556f8, message, arg, arg2);
  target_022557bc = (Window *)target_022438b4(32, 4);
  target_022557bc->style = style;
  target_022557bc->state = -2;
  target_022557bc->mode = mode;
  G2x_SetBlendBrightness_((void *)0x4000050, 31, 0);
  target_022557bc->base = DWCi_CEINlSetExCell(0, InitSetupWindow_data_0224efd8[style], 0);
  DWCi_CELLlSetPosition(target_022557bc->base, -1, 256, 0);
  target_02242630(target_022557bc->base, -1, 0);
  for (int i = 0; i < target_0224efe0[style]; i++) {
    target_022557bc->extra[i] =
        DWCi_CEINlSetExCell(0, target_0224ef4a[style * 2 + i], 0);
    DWCi_CELLlSetPosition(target_022557bc->extra[i], -1, 256, 0);
    target_02242630(target_022557bc->extra[i], -1, 0);
  }
  int id;
  target_022557bc->text = DWCi_FNTlFormEx(0, 32, 12, 1, &id, 0);
  target_022557bc->map = DWCi_CELLlForm(0, id, 0);
  DWCi_FNTlDrawRect(target_022557bc->text, 0, 0, InitSetupWindow_data_0224ef68[style * 2],
                  InitSetupWindow_data_0224ef6a[style * 2], 2, DWCi_CMNlFontFlag(), text);
  target_022433bc(target_022557bc->text, 256, 0, target_022557bc->map, 0);
  DWCi_GXlSetWndPlane(0, 0, 31, 0);
  DWCi_GXlSetWndPlane(0, 1, 31, colors.data[target_022557bc->style]);
  DWCi_GXlSetWndPlane(0, 3, 31, 1);
  DWCi_GXlSetWndPosition(0, 1, InitSetupWindow_data_0224ef2e);
  SetLayoutScroll(192);
  *(volatile unsigned *)0x4000000 =
      (*(volatile unsigned *)0x4000000 & ~0xe000) | 0x6000;
  if (mode)
    target_022557bc->task = DWCi_TSKlForm(1, target_0223e834, 0, 120);
  else
    target_022557bc->task = DWCi_TSKlForm(1, window_taskMove, 0, 120);
}

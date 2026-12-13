/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SvlParseHttp ov030_02213e14_usa_SvlParseHttp
#define RecoveredRoutine_02212444 target_02212444
#define StrToLongBase10 target_020ad0a4
#define ParseHttpResponse target_0221214c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_022527f8;
extern int target_021de1a0;
extern char target_0224f99c[], target_0224f9a4[], target_0224f9b0[],
    target_0224f9bc[], target_0224f9c4[], target_0224f9d4[];
int ParseHttpResponse(u8 *, int);
char *target_022123ec(u8 *, char *);
void target_022137d8(char *);
int StrToLongBase10(char *);
void target_02215b6c(int, int);
int RecoveredRoutine_02212444(u8 *, char *, void *, int);
}
extern "C" int SvlParseHttp() {
  u8 *s = target_022527f8;
  char field[4];
  if (!ParseHttpResponse(s + 8, 0)) {
    target_02215b6c(16, -25101);
    return 0;
  }
  char *v = target_022123ec(s + 8, target_0224f99c);
  if (v)
    target_022137d8(v);
  v = target_022123ec(s + 8, target_0224f9a4);
  if (!v) {
    target_02215b6c(16, -25101);
    return 0;
  }
  int status = StrToLongBase10(v);
  if (target_021de1a0 == 34) {
    target_02215b6c(16, -25101);
    return 0;
  }
  if (status != 200) {
    target_02215b6c(16, -25000 - status);
    return 0;
  }
  if (RecoveredRoutine_02212444(s + 8, target_0224f9b0, field, 4) <= 0) {
    target_02215b6c(16, -25101);
    return 0;
  }
  status = StrToLongBase10(field);
  if (target_021de1a0 == 34) {
    target_02215b6c(16, -25101);
    return 0;
  }
  if (status >= 100) {
    target_02215b6c(16, -24000 - status);
    return 0;
  }
  if (RecoveredRoutine_02212444(s + 8, target_0224f9bc,
                      (*(u8 **)(target_022527f8 + 0x1c1c)) + 4, 64) < 0 ||
      RecoveredRoutine_02212444(s + 8, target_0224f9c4,
                      (*(u8 **)(target_022527f8 + 0x1c1c)) + 0x45, 300) < 0 ||
      RecoveredRoutine_02212444(s + 8, target_0224f9d4, field, 1) < 0) {
    target_02215b6c(16, -25101);
    return 0;
  }
  *(int *)(*(u8 **)(target_022527f8 + 0x1c1c)) = (signed char)field[0] == 'Y';
  return 1;
}

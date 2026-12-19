/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDownloadAttribute ov030_02248dc4_usa_SetDownloadAttribute
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define str_file_upload_failed_d target_02252630
#define str_failed_to_find_Sake_File_Result_header target_0225264c
#define str_failed_to_upload_file_Sake_File_Result_d target_02252674
#define str_unable_to_parse_Sake_File_Id_header target_022526a4
#define Gdb_Printf target_0224b108
/* NAMES END */
struct Node {
  Node *prev, *next;
  char *key, *value;
  int flags, size;
};
typedef void *(*Alloc)(int, int);
extern "C" {
extern Alloc target_02255854, target_022566a0;
extern int target_02255850, target_022566b0, target_022568b0[],
    target_022568c0[];
extern char *target_022566bc[];
extern char str_file_upload_failed_d[], str_failed_to_find_Sake_File_Result_header[], str_failed_to_upload_file_Sake_File_Result_d[],
    str_unable_to_parse_Sake_File_Id_header[];
int target_02248c08(char *, char *);
int target_0224a708(char *), target_02248fb0(int),
    DWCi_Ndi_encodeBASE64(char *, char *, int);
void Gdb_Printf(int, char *, ...);
int target_0205a414(int), target_0207682c(int, int *),
    target_0224bb54(int, int), target_0224bbac(int, int),
    target_02076870(int, int);
}
extern "C" int SetDownloadAttribute(int index, char *text) {
  if (*text) {
    if (target_0224a708(text) > 10) {
      target_022566b0 = 7;
      return 0;
    }
    int len = target_0224a708(text);
    if (len > 10) {
      target_022566b0 = 7;
      return 0;
    }
    char *p = (char *)target_022566a0(target_02248fb0(len) + 1, 4);
    target_022566bc[index] = p;
    if (!p) {
      target_022566b0 = 1;
      return 0;
    }
    int size = DWCi_Ndi_encodeBASE64(p, text, len);
    target_022566bc[index][size] = 0;
  }
  return 1;
}

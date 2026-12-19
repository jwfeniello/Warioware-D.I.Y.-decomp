/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GameDatabasePostCallback ov030_0224b5dc_usa_GameDatabasePostCallback
#define Gdb_Printf target_0224b108
#define str_file_upload_failed_d target_02252630
#define str_failed_to_find_Sake_File_Result_header target_0225264c
#define str_failed_to_upload_file_Sake_File_Result_d target_02252674
#define str_unable_to_parse_Sake_File_Id_header target_022526a4
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
struct Node {
    Node *prev, *next;
    char *key, *value;
    int flags, size;
};

typedef void *(*Alloc)(int, int);
extern "C" {
extern Alloc target_02255854, target_022566a0;
extern int target_02255850, target_022566b0, target_022568b0[], target_022568c0[];
extern char *target_022566bc[];
extern char str_file_upload_failed_d[], str_failed_to_find_Sake_File_Result_header[], str_failed_to_upload_file_Sake_File_Result_d[], str_unable_to_parse_Sake_File_Id_header[];
int target_02248c08(char *, char *);
int target_0224a708(char *), target_02248fb0(int), DWCi_Ndi_encodeBASE64(char *, char *, int);
void Gdb_Printf(int, char *, ...);
int target_0205a414(int), target_0207682c(int, int *), target_0224bb54(int, int),
    target_0224bbac(int, int), target_02076870(int, int);
}

extern "C" void GameDatabasePostCallback(int request, int arg, int error) {
    ((volatile int *)target_022568b0)[1] = 1;
    target_022568b0[2] = 0;
    if (error) {
        Gdb_Printf(0x4db, str_file_upload_failed_d, error);
        target_022568b0[3] = 29;
        return;
    }
    int *work = target_022568c0;
    int result;
    if (!target_0207682c(target_0205a414(work[1]), &result)) {
        Gdb_Printf(0x4e4, str_failed_to_find_Sake_File_Result_header);
        target_022568b0[3] = target_0224bb54(6, 22);
        return;
    }
    if (result) {
        Gdb_Printf(0x4ea, str_failed_to_upload_file_Sake_File_Result_d, result);
        target_022568b0[3] = target_0224bbac(6, result);
        return;
    }
    if (target_02076870(target_0205a414(work[1]), work[2])) {
        target_022568b0[3] = 1;
        return;
    }
    Gdb_Printf(0x4f0, str_unable_to_parse_Sake_File_Id_header);
    target_022568b0[3] = target_0224bb54(6, 22);
}

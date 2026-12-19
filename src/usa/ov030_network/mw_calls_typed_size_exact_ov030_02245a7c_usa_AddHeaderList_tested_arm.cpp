/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddHeaderList ov030_02245a7c_usa_AddHeaderList
#define str_file_upload_failed_d target_02252630
#define str_failed_to_find_Sake_File_Result_header target_0225264c
#define str_failed_to_upload_file_Sake_File_Result_d target_02252674
#define str_unable_to_parse_Sake_File_Id_header target_022526a4
#define DWCi_Ndi_encodeBASE64 target_02248fcc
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
extern int target_02255850, target_022566b0, target_022568b0[], target_022568c0[];
extern char *target_022566bc[];
extern char str_file_upload_failed_d[], str_failed_to_find_Sake_File_Result_header[], str_failed_to_upload_file_Sake_File_Result_d[], str_unable_to_parse_Sake_File_Id_header[];
int target_02248c08(char *, char *);
int target_0224a708(char *), target_02248fb0(int), DWCi_Ndi_encodeBASE64(char *, char *, int);
void Gdb_Printf(int, char *, ...);
int target_0205a414(int), target_0207682c(int, int *), target_0224bb54(int, int),
    target_0224bbac(int, int), target_02076870(int, int);
}

extern "C" int AddHeaderList(Node **head, char *key, char *value, int size) {
    Node *first = *head;
    int found = 0;
    Node *p;
    if (first) {
        p = first;
        if (target_02248c08(key, p->key)) {
            p = first->next;
            if (p != *head)
                do {
                    if (!target_02248c08(key, p->key)) {
                        found = 1;
                        break;
                    }
                    p = p->next;
                } while (p != *head);
        } else
            found = 1;
    }
    if (found)
        p->value = value;
    else {
        p = (Node *)target_02255854(size, 4);
        switch ((int)p) {
        case 0:
            target_02255850 = 1;
            return 0;
        }
        p->key = key;
        p->value = value;
        p->flags = 0;
        p->size = 0;
        if (!*head) {
            p->next = p;
            p->prev = p;
            *head = p;
        } else {
            p->prev = (*head)->prev;
            p->next = *head;
            (*head)->prev->next = p;
            (*head)->prev = p;
        }
    }
    return 1;
}

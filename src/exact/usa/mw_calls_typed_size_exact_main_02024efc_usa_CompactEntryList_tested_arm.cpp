/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompactEntryList main_02024efc_usa_CompactEntryList
#define GetNetworkStatusFlags target_020249b4
#define MemCopyAsm target_020956d8
#define MemFill32_0209561c target_0209561c
#define MemClearWrapper target_02020b8c
#define AreEntriesEquivalent target_02024aec
#define ResetWorkerEntry target_02024eac
/* NAMES END */
struct Entry{unsigned data[3];};struct Book{unsigned char initialized,pad,changed,dirty;char unknown[116];void* context;Entry* entries;unsigned* map;int gap[2];int count;Entry* self;Entry* alternate;Entry* backup;unsigned idLow,idHigh;unsigned char fresh;};extern "C"{void MemClearWrapper(int);int target_022457a4(Entry*,Entry*);unsigned long long target_0224560c(Entry*);int target_02245634(void*,Entry*);int target_02218f98();int GetNetworkStatusFlags(Entry*);int AreEntriesEquivalent(void*,Entry*,Entry*);void ResetWorkerEntry(Book*,unsigned),MemCopyAsm(void*,void*,unsigned),MemFill32_0209561c(void*,int,unsigned);}

extern "C" int CompactEntryList(Book* s){unsigned targetOffset;unsigned sourceOffset;if(!target_02218f98())return 0;for(int i=0;i<(unsigned)s->count;++i){targetOffset=i*12;int valid=GetNetworkStatusFlags((Entry*)((char*)s->entries+targetOffset));s->map[i]=i;if(!(valid&1)){s->map[i]=s->count;for(int j=i+1;j<(unsigned)s->count;++j){sourceOffset=j;sourceOffset=sourceOffset*12;if(GetNetworkStatusFlags((Entry*)((char*)s->entries+sourceOffset))&1){MemCopyAsm((Entry*)((char*)s->entries+sourceOffset),(Entry*)((char*)s->entries+targetOffset),12);MemFill32_0209561c((Entry*)((char*)s->entries+sourceOffset),0,12);s->changed=1;s->dirty=1;s->map[i]=j;break;}}}}return 1;}
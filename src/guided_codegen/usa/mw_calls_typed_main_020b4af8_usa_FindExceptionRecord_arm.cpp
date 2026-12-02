typedef unsigned char u8;typedef unsigned int u32;
struct Entry {u8 *start;unsigned length;u8 *record;};struct Info {u8 *start,*record,*handler;Entry *begin,*end;};extern "C" int target_020b6768(Info*,u8*);extern "C" Entry *target_020b4a94(Entry*,int,u8*);extern "C" u8 *target_020b6788(u8*),*target_020b4a08(u8*,unsigned*);
extern "C" void main_020b4af8_usa_FindExceptionRecord(u8 *pc,Info *info){
 info->record=0;info->handler=0;
 if(!target_020b6768(info,pc))return;
 Entry *entry=target_020b4a94(info->begin,info->end-info->begin,pc);
 if(!entry)return;
 info->record=(entry->length&1)?(u8 *)&entry->record:entry->record;
 info->start=entry->start;
 unsigned where=pc-entry->start;
 u8 *data=target_020b6788(info->record);
 unsigned position=0,delta,length,handler;
 for(;;){
 data=target_020b4a08(data,&delta);if(!delta)return;
 data=target_020b4a08(data,&length);data=target_020b4a08(data,&handler);
 position+=delta;if(where<position)return;
 position+=length;if(where<=position){info->handler=info->record+handler;return;}
 }
}

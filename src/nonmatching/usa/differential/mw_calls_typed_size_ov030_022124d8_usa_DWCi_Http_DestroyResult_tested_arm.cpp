typedef unsigned char u8;
typedef void (*Free)(const char*,void*,int);struct Result {void *name,*value;};extern "C" const char target_0224f6dc[],target_0224f6f8[];
extern "C" void ov030_022124d8_usa_DWCi_Http_DestroyResult(u8 *http,Result *results,int count){
const char *value=target_0224f6f8,*key=target_0224f6dc; Free freeBlock=*(Free *)(http+0x1014);
 for(int i=0;i<count;i++){
 if(results[i].name){freeBlock(key,results[i].name,0);results[i].name=0;}
 if(results[i].value){freeBlock(value,results[i].value,0);results[i].value=0;}
 }
}

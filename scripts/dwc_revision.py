"""Stage the DWC layouts used by WarioWare's DS release."""
import re
from modules import ROOT
from gamespy_revision import stage

def cps_source(text):
    # Later code for delayed ACKs/out-of-order delivery requires a larger socket.
    # Keep those entry points external when compiling the older socket layout.
    newer=re.compile(r"->(?:acked|ack_time|acked_window|delayed_ack|sack_permitted|ooo)\b")
    functions=re.compile(r"(?ms)^([A-Za-z_][\w *]*?[\s*](\w+)\([^;{}]*?\)) \{(.*?)^\}")
    external=set()
    def available(match):
        if newer.search(match[3]):
            external.add(match[2])
            return re.sub(r"^static ","extern ",match[1])+";"
        return match[0]
    text=functions.sub(available,text)
    for name in external:
        text=re.sub(r"(?m)^static ([\w *]*?\b"+re.escape(name)+r"\()",r"extern \1",text)

    # The original library loads these objects relative to the same address.
    members=[
        (0x0c,"CPSNoIpReason",4),(0x1c,"CPSNetMask",4),(0x20,"sDhcpServerIp",4),
        (0x28,"sLanWrite",4),(0x2c,"CPSGatewayIp",4),(0x30,"sLanRead",4),
        (0x40,"CPSiFree",4),(0x48,"sLinkIsOn",4),(0x50,"CPSMyIp",4),
        (0x54,"sRecvWaiter",4),(0x58,"sLanBuf",4),(0x5c,"sLanBufLen",4),
        (0x60,"CPSDnsIp",8)]
    fields=[]
    macros=[]
    cursor=0
    for offset,name,size in members:
        declaration=re.search(r"(?m)^(?:static )?([^#/\n{}]*?\b"+name+r"\b[^;{}\n]*;)[^\n]*$",text)
        assert declaration,name
        if offset>cursor:
            fields.append(f"u8 pad_{cursor:02x}[{offset-cursor}];")
        fields.append(declaration[1])
        macros.append(f"#define {name} (cpsGlobals.{name})")
        text=text[:declaration.start()]+text[declaration.end():]
        cursor=offset+size
    layout="extern struct {\n    "+"\n    ".join(fields)+"\n} cpsGlobals;\n"+"\n".join(macros)+"\n"
    return text.replace("#define CPS_CURRENT_SOC()",layout+"\n#define CPS_CURRENT_SOC()")

def netcheck_source(text):
    text=text.replace("    BOOL unk_00;\n    char *url;","    char *url;\n    BOOL unk_00;")
    text=text.replace('sConnTest = { TRUE, "http://conntest.nintendowifi.net/" }',
                      'sConnTest = { "http://conntest.nintendowifi.net/", TRUE }')
    fields="""extern struct {
    DWCNetcheck *DWCi_ConnTestWork;
    BOOL DWCishotspot;
    CPSInAddr DWCi_ConnTestIp;
    BOOL DWCi_ConnTestAllow302;
    int DWCi_ConnTestUnk08;
    DWCHttp *DWCi_ConnTestHttp;
    DWCHttpParam DWCi_ConnTestConfig;
} netcheckState;
"""
    first=text.index("CPSInAddr DWCi_ConnTestIp;")
    last=text.index("DWCAuthParam DWCi_ConnTestInit;")
    names=re.findall(r"\b(DWC\w+);",fields)
    macros="\n".join(f"#define {name} (netcheckState.{name})" for name in names)
    text=text[:first]+fields+macros+"\nu8 DWCi_ConnTestUnk18[0x18];\n"+text[last:]
    # The original joins a started HTTP thread by its ID.
    text=text.replace(" && !OS_IsThreadTerminated(&DWCi_ConnTestHttp->thread)","")
    a=text.index("static void DWCi_Netcheck_Thread(void *arg) {")
    before,thread=text[:a],text[a:]
    for var,label in (("DWCi_ConnTestWork->body_wayport","DWCnetcheck->body_wayport"),
                      ("DWCi_ConnTestWork->body_302","DWCnetcheck->body_302"),
                      ("url","url"),("data","data"),("waitText","wait")):
        thread=thread.replace(f"free(0, {var},",f'free((unsigned long)"FREE {label}", {var},')
        alloc_label={"data":"data_len","waitText":"wait_len"}.get(var,label)
        thread=thread.replace(f"{var} = alloc(0,",f'{var} = alloc((unsigned long)"ALLOC {alloc_label}",')
    return before+thread

def dwc_source(path,retail=False,netcheck=False,mslclassic=False,online=False):
    label="online" if online else "mslclassic" if mslclassic else "netcheck" if netcheck else "retail" if retail else ""
    root=ROOT/"build/sdk-variants"/("dwc31-"+label if label else "dwc31")
    text=path.read_text(encoding="latin1")
    include=root/path.relative_to(ROOT/"tools").parts[0]/"include"
    if path.name=="ssl.c" or (retail and (path.parent.name=="auth" or path.name=="cps.c")):
        header=ROOT/"tools/pokebw2/lib/nitrowifi/include/nitrowifi/cps.h"
        body=re.sub(r"(?m)^    (?:u32 acked|u32 ack_time|u16 acked_window|u8 delayed_ack|u8 sack_permitted);[^\n]*\n","",header.read_text())
        if retail:
            body=body.replace("    CPSSocOoo ooo[4];\n","")
        stage(include/"nitrowifi/cps.h",body)
    if "NitroDWC" in path.parts:
        header=ROOT/"tools/NitroDWC/include/base/dwc_friend.h"
        body=header.read_text().replace("} DWCFriendControl;","    int *profileIds;\n} DWCFriendControl;")
        stage(include/"base/dwc_friend.h",body)
        if path.name=="dwc_friend.c":
            # The callbacks share a single static base. The pointer is its fourth word.
            declarations=r"(?s)static DWCFriendControl \* stpFriendCnt = NULL;.*?static BOOL s_bNeedCloseStatsConnection = FALSE;"
            grouped="""extern struct {
    BOOL inPersistThink;
    int persState;
    BOOL needCloseStatsConnection;
    DWCFriendControl *friendControl;
} friendGlobals;
#define stpFriendCnt (friendGlobals.friendControl)
#define stPersState (friendGlobals.persState)
#define s_bInPersistThink (friendGlobals.inPersistThink)
#define s_bNeedCloseStatsConnection (friendGlobals.needCloseStatsConnection)"""
            text,n=re.subn(declarations,grouped,text,count=1)
            assert n==1
    elif retail and path.name=="cps.c":
        text=cps_source(text)
    elif netcheck and path.name=="dwc_conntest.c":
        text=netcheck_source(text)
    elif path.name=="dwc_auth.c":
        # The release groups its auth state independently of the interface wrapper.
        pattern=r"static struct \{\s*int testMode;\s*DWCAuth \*work;\s*int succeeded;\s*DWCWiFiInfo userInfo;\s*\} sNas;"
        group="""extern struct {
    int succeeded;
    int testMode;
    DWCAuth *work;
    DWCWiFiInfo userInfo;
} sNas;"""
        text,n=re.subn(pattern,group,text)
        assert n==1
    elif path.name=="dwc_friend.c" and retail:
        hdr=ROOT/"tools/pokebw2/lib/dwc/include/dwc/gp.h"
        body,n=re.subn(r"(typedef struct GPProfileSearchMatch \{[^}]*?)    int namespaceID;\n",r"\1",hdr.read_text())
        assert n==1
        stage(include/"dwc/gp.h",body)
        pattern=r"(?ms)^static DWCFriendControl \*sFriendControl = NULL;.*?^static BOOL sInCloseStats = FALSE;"
        group="""extern struct {
    BOOL inPersistThink;
    u32 persState;
    BOOL closeStats;
    DWCFriendControl *control;
    BOOL inCloseStats;
} friendGlobals;
#define sFriendControl (friendGlobals.control)
#define sInPersistThink (friendGlobals.inPersistThink)
#define sCloseStats (friendGlobals.closeStats)
#define sInCloseStats (friendGlobals.inCloseStats)
#define sUnk08 (friendGlobals.persState)"""
        text,n=re.subn(pattern,group,text,count=1)
        assert n==1
    elif retail and path.name=="printf.c":
        text=text.replace("    char conversion_char;","    unsigned char conversion_char;")
        text=text.replace("num != LLONG_MIN","num != LONG_MIN",1)
        start=text.index("static char *float2str")
        text=text[:start]+text[start:].replace("unsigned char *q;","signed char *q;",1)
        text=text.replace("for (i = 0; i < format.precision - frac_digits; ++i)",
                          "for (n = 0; n < format.precision - frac_digits; ++n)")
        if mslclassic:
            text=text.replace("f.field_width = va_arg(*arg, int);\n        c = *++s;",
                              "f.field_width = va_arg(*arg, int);")
            text=text.replace("f.field_width = -f.field_width;\n        }",
                              "f.field_width = -f.field_width;\n        }\n        c = *++s;")
            a=text.index("    case 'g':")
            b=text.index("    case 'p':",a)
            options=text[a:b].replace("short_argument || f.argument_options == char_argument ||",
                                      "short_argument ||")
            options=options.replace("== long_long_argument)","== long_long_argument || f.argument_options == char_argument)")
            text=text[:a]+options+text[b:]
            first=text.index("static int __pformatter")
            formatter=text[first:].replace("    int total_chars;\n","",1)
            formatter=formatter.replace("    int num_chars;\n","    int total_chars;\n    int num_chars;\n",1)
            text=text[:first]+formatter
            text=text.replace("va_list arg, int is_secure)", "va_list arg)")
            text=text.replace("__pformatter(__StringWrite, &osc, format, arg, 0)",
                              "__pformatter(__StringWrite, &osc, format, arg)")
            text,count=re.subn(r"(?m)^([ ]*)if \(is_secure[^)]*\) \{\n\s*__msl_runtime_constraint_violation_s"
                               r"\(NULL, NULL, -1\);\n\s*return -1;\n\1\}\n","",text)
            assert count==3
            text=text.replace("num_chars = *buff_ptr++;","num_chars = (unsigned char)*buff_ptr++;")
            text=text.replace("buff_ptr = buff;\n                num_chars = wcstombs(buff_ptr,",
                              "num_chars = wcstombs(buff,")
            text=text.replace("if (num_chars < 0) {\n                    goto conversion_error;\n                }\n            } else",
                              "if (num_chars < 0) {\n                    goto conversion_error;\n                }\n                buff_ptr = buff;\n            } else")
            text,count=re.subn(r"(?ms)^            if \(format.justification_options == zero_fill &&\n"
                               r" *\(format.conversion_char == 'a'.*?^            \}\n","",text)
            assert count==1
    elif path.name=="dwc_ac_wepkey.c":
        text=text.replace("    int rest;\n    int whole;","    int whole;\n    int rest;")
    if online and path.name=="dwc_auth.c":
        text=text.replace(" && !OS_IsThreadTerminated(&sNas.work->http->thread)","")
        text=text.replace(" && !OS_IsThreadTerminated(&sNas.work->thread)","")
    if online and path.name=="dwc_match.c":
        # The retail negotiation callback also handles unknown errors at both retry sites.
        text=text.replace("(nnResult != nr_deadbeatpartner)) return;",
                          "(nnResult != nr_deadbeatpartner) && (nnResult != nr_unknownerror)) return;")
        text=text.replace("if ((nnResult == nr_deadbeatpartner) ||",
                          "if ((nnResult == nr_deadbeatpartner) || (nnResult == nr_unknownerror) ||")
        key="    case DWC_PP_CONNECTION_SYN_FINISH:"
        assert text.count(key)==1
        text=text.replace(key,key+"""
        for (i = 1; i < DWCi_GetMatchCnt()->gt2NumConnection; ++i) {
            if (DWCi_GetMatchCnt()->aidList[i] == 0 || DWCi_GetMatchCnt()->aidList[i] >= DWC_MAX_CONNECTIONS) {
                DWCi_StopMatching((DWCError)21, -89440);
                return;
            }
        }""")
    if online and path.name=="direct_io.c":
        text=text.replace("file->buffer_len = 0;\n                file->state.io_state = __neutral;\n                file->state.eof = 1;",
                          "file->state.io_state = __neutral;\n                file->state.eof = 1;\n                file->buffer_len = 0;")
    return stage(root/path.relative_to(ROOT/"tools"),text,encoding="latin1"),include

if __name__=="__main__":
    from concurrent.futures import ThreadPoolExecutor
    from sdk_objects import build
    import sys
    retail="--retail" in sys.argv
    paths=list((ROOT/"tools/NitroDWC/libraries/base/src").glob("*.c"))
    paths.extend(ROOT/"tools/pokebw2/lib"/s for s in
                 ("dwc/src/auth/dwc_auth.c","dwc/src/ac/dwc_ac_wepkey.c","nitrowifi/src/ssl/ssl.c"))
    if retail:
        lib=ROOT/"tools/pokebw2/lib"
        paths=[*sorted((lib/"dwc/src/auth").glob("*.c")),lib/"dwc/src/base/dwc_friend.c",
               lib/"msl/src/printf.c",lib/"nitrowifi/src/ssl/ssl.c",lib/"nitrowifi/src/cps/cps.c"]
    version="2.0/sp2p4+dwc31"+("-retail" if retail else "")
    for mode in ("arm","thumb"):
        with ThreadPoolExecutor(4) as pool:
            compiled=list(pool.map(lambda p:build(p,mode,version,True),paths))
        print(mode,sum(bool(x) for x in compiled),"/",len(paths),flush=True)

"""Reconstruct older GameSpy interfaces from the two available DS SDK revisions."""
import os
import re
from pathlib import Path
from tempfile import NamedTemporaryFile
from threading import Lock
from modules import ROOT

stage_lock=Lock()

def stage(dest,text,encoding=None):
    dest.parent.mkdir(parents=True,exist_ok=True)
    with stage_lock:
        if dest.exists() and dest.read_text(encoding=encoding)==text:
            return dest
        with NamedTemporaryFile(mode="w",encoding=encoding,dir=dest.parent,delete=False) as f:
            f.write(text)
        os.replace(f.name,dest)
    return dest

def gp_source(path,classic=False):
    root=ROOT/"build/sdk-variants"/("gp12-classic" if classic else "gp12")/"GP"
    for header in path.parent.glob("*.h"):
        text=header.read_text(errors="replace")
        if header.name=="gpiSearch.h":
            text=re.sub(r"(?m)^[ \t]*int (?:numNamespaces|namespaceIDs\[[^\]]+\]);\s*?$","",text)
        elif header.name=="gp.h":
            text=re.sub(r"(gsi_char uniquenick\[GP_UNIQUENICK_LEN\];\s*)int namespaceID;\s*(gsi_char firstname)",r"\1\2",text)
        elif header.name=="gpiProfile.h":
            text=re.sub(r"(?m)^[ \t]*int numBlocked;[^\n]*\n","",text)
        elif header.name=="gpi.h":
            text=text.replace(" | GPI_NEW_LIST_RETRIEVAL_ON_LOGIN)",")")
        elif classic and header.name=="gpiUtility.h":
            text=text.replace("(16 * 1024)","(2 * 1024)")
        stage(root/header.name,text)
    text=path.read_text()
    if classic and path.name=="gpiBuddy.c":
        text,n=re.subn(r"(?m)^[ \t]*if \(!profile->blocked\)[ \t]*\n","",text)
        assert n==2
    if path.name!="gpiSearch.c":
        if path.name in ("gp.c","gpiProfile.c"):
            removed=("gpProfileSearchUniquenickA","gpProfileSearchUniquenickW","gpAddToBlockedList",
                     "gpRemoveFromBlockedList","gpGetNumBlocked","gpGetBlockedProfile",
                     "gpiAddToBlockedList","gpiRemoveFromBlockedList","gpiProcessRecvBlockedList")
            pattern=r"(?ms)^(?:GPResult|GPIBool|GPBool|void)\s+(?:"+"|".join(removed)+r")\s*\([^;{}]*\)\s*\{.*?^\}\s*?$"
            text=re.sub(pattern,"",text)
        text=re.sub(r"(?m)^[ \t]*iconnection->profileList\.numBlocked = 0;[ \t]*$","",text)
        stage(root/path.name,text)
        return root/path.name
    # This extra operation emits the searchunique and namespaces wire tokens.
    # Neither token occurs among the original routine's string relocations.
    text,count=re.subn(r"(?ms)^GPResult\ngpiProfileSearchUniquenick\(\n.*?^\}\n","",text,count=1)
    assert count==1
    text,count=re.subn(r"(?ms)^(\t+)else if\(data->type == GPI_SEARCH_PROFILE_UNIQUENICK\)\n\1\{.*?^\1\}\n","",text,count=1)
    assert count==1
    text=text.replace("((data->type == GPI_SEARCH_PROFILE) || (data->type == GPI_SEARCH_PROFILE_UNIQUENICK))","(data->type == GPI_SEARCH_PROFILE)")
    text,count=re.subn(r'(?m)^[ \t]*else if\(strcmp\(key, "namespaceid"\) == 0\)\s*\n[ \t]*match->namespaceID = atoi\(value\);\s*?$',"",text)
    assert count==2
    stage(root/path.name,text)
    return root/path.name

def transport_source(path,classic=False,retail=False):
    folder=path.parent.name
    variant="transport-retail" if retail else "transport-classic" if classic else "transport"
    root=ROOT/"build/sdk-variants"/variant/folder
    for header in path.parent.glob("*.h"):
        text=header.read_text()
        if header.name=="nninternal.h":
            older=(ROOT/"tools/NitroDWC/include/gs/natneg/nninternal.h").read_text()
            names=("PING_RETRY_COUNT","INIT_RETRY_COUNT","PARTNER_WAIT_TIME") if classic else ("PING_RETRY_COUNT",)
            for name in names:
                pattern=r"(?m)^#define "+name+r"[ \t]+\d+"
                text=re.sub(pattern,re.search(pattern,older)[0],text)
        if classic and header.name=="qr2.h":
            text=re.sub(r"(?m)^[ \t]*\w+[ \t]+(?:cc_callback|denyresp2_ip_callback);[^\n]*\n","",text)
        if header.name=="ghttpEncryption.h":
            # The predecessor has eight members. Its callback *types* predate
            # the DS release, so retain the current callback signatures.
            fields="mSessionStarted|mEncryptOnBuffer|mEncryptOnSend|mLibSendsHandshakeMessages|mStartFunc"
            text=re.sub(r"(?m)^[ \t]*(?:GHTTPBool|GHTTPEncryptorStartFunc)\s+(?:"+fields+r");[^\n]*\n","",text)
        stage(root/header.name,text)
    text=path.read_text()
    if retail and path.name=="sakeRequestModify.c":
        text,count=re.subn(r"(?ms)^([ \t]*)else if \(fields\[i\].mType == SAKEFieldType_INT64\)\s*\n\1\{.*?^\1\}\n","",text)
        assert count==1
    if retail and path.name=="gt2Socket.c":
        case=re.search(r"(?ms)^([ \t]*)else if\(\(rcode == WSAENOBUFS\) \|\| \(rcode == WSAEWOULDBLOCK\)\)\s*\n\1\{.*?^\1\}\n",text)
        assert case is not None
        text=text[:case.end()]+case[0]+text[case.end():]
    if retail and path.name=="ghttpPost.c":
        start=text.index("// SSL: encrypt and send",text.index("ghiPostStateDoPosting"))
        end=text.index("\n\t}\n",start)
        fragment=text[start:end]
        match=re.search(r"(?s)if \(connection->encryptor.mEngine != GHTTPEncryptionEngine_None &&.*?\n\t\t\{(.*?)\n\t\t\}\n.*?\n\t\telse\n\t\t\{(.*?)\n\t\t\}",fragment)
        assert match
        text=text[:start]+"if (connection->encryptor.mEngine == GHTTPEncryptionEngine_None)\n\t\t{"+match[2]+"\n\t\t}\n\t\telse\n\t\t{"+match[1]+"\n\t\t}"+text[end:]
    if classic and path.name=="qr2.c":
        text=re.sub(r"(?ms)^void qr2_register_(?:clientconnected|denyresponsetoip)_callback\([^;{]+\)\s*\{.*?^\}\n","",text)
        text=re.sub(r"(?m)^[ \t]*cr->cc_callback = NULL;\n","",text)
        text=re.sub(r"(?ms)^([ \t]*)if\s*\(qrec->(?:cc_callback|denyresp2_ip_callback)\)\s*\n\1\{.*?^\1\}[ \t]*\n(?:[ \t]*else )?","",text)
    if folder=="ghttp":
        if classic and path.name=="ghttpEncryption.c":
            fields="mStartFunc|mSessionStarted|mEncryptOnBuffer|mEncryptOnSend|mLibSendsHandshakeMessages"
            text=re.sub(r"(?m)^[ \t]*(?:connection->encryptor\.|theEncryptor->)(?:"+fields+r")\s*=[^;]*;[ \t]*\n","",text)
            text=re.sub(r"(?m)^[ \t]*GS_ASSERT\(theEncryptor->mSessionStarted[^;]*;[ \t]*\n","",text)
        # The original engine always encrypted before handing data to send().
        text=text.replace("connection->encryptor.mEncryptOnBuffer","GHTTPTrue")
        text=text.replace("connection->encryptor.mEncryptOnSend","GHTTPFalse")
        if path.name=="ghttpProcess.c":
            older=(ROOT/"tools/NitroDWC/libraries/gs/ghttp/ghttpProcess.c").read_text()
            pattern=r"(?ms)^void ghiDoSecuringSession\s*\(.*?^\}"
            text,n=re.subn(pattern,lambda m:re.search(pattern,older)[0],text,count=1)
            assert n==1
    return stage(root/path.name,text)

def sake_source(path):
    root=ROOT/"build/sdk-variants/sake-nine"
    for header in path.parent.glob("*.h"):
        contents=header.read_text()
        if header.name=="sake.h":
            contents=contents.replace("\tSAKEFieldType_INT64,\n","")
        stage(root/header.name,contents)
    text=path.read_text()
    if path.name=="sakeRequestModify.c":
        text,count=re.subn(r"(?ms)^([ \t]*)else if \(fields\[i\].mType == SAKEFieldType_INT64\)\s*\n\1\{.*?^\1\}\n","",text)
        assert count==1
        text=text.replace("if((fields[i].mType >= SAKEFieldType_NUM_FIELD_TYPES))",
                          "if((fields[i].mType < 0) || (fields[i].mType >= SAKEFieldType_NUM_FIELD_TYPES))")
    if path.name=="sakeRequestRead.c":
        text,count=re.subn(r'(?ms)^([ \t]*)else if \(gsXmlMoveToChild\(request->mSoapResponse, "int64Value"\)\)\s*\n\1\{.*?^\1\}\n',"",text)
        assert count==1
    return stage(root/path.name,text)


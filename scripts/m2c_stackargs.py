"""Run the pinned m2c with stack arguments carried across ARM basic blocks."""
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tools/m2c"))
from m2c import translate as tr
from m2c.main import main

original_store=tr.NodeState.store_memory
original_call=tr.NodeState.make_function_call

def state_for(info):
    if not hasattr(info,"outgoing_call_slots"):
        info.outgoing_call_slots=({}, {})
    return info.outgoing_call_slots

def store_slot(self,store,reg):
    if not isinstance(store.dest,tr.SubroutineArg):
        return original_store(self,store,reg)
    offset=store.dest.value
    slots,events=state_for(self.stack_info)
    if offset not in slots:
        slots[offset]=tr.LocalVar(0x100000+offset,tr.Type.any_reg(),[0,f"outgoing_{offset:x}"])
    local=slots[offset]
    original_store(self,tr.StoreStmt(store.source,local),reg)
    self.subroutine_args[offset]=local
    events.setdefault(self.node,[]).append(offset)

def incoming(node,offset,events,active):
    if node in active or not node.parents:
        return False
    active=active|{node}
    for pred in node.parents:
        if pred not in events and any(ref.instruction.function_target is not None for ref in pred.block.instruction_refs):
            return False
        last=next((x for x in reversed(events.get(pred,())) if x is None or x==offset),False)
        if last is None or last is False and not incoming(pred,offset,events,active):
            return False
    return True

def call_with_slots(self,target,outputs):
    slots,events=state_for(self.stack_info)
    entry=events.setdefault(self.node,[])
    sig=tr.as_function_ptr(target).type.get_function_pointer_signature()
    if sig is not None and sig.params_known and None not in entry:
        abi=self.stack_info.global_info.arch.function_abi(sig,{},for_call=True)
        for slot in abi.arg_slots:
            off=slot.loc.offset
            if slot.loc.reg is None and off in slots and off not in self.subroutine_args and incoming(self.node,off,events,set()):
                self.subroutine_args[off]=slots[off]
    original_call(self,target,outputs)
    entry.append(None)

if __name__=="__main__":
    tr.NodeState.store_memory=store_slot
    tr.NodeState.make_function_call=call_with_slots
    main()


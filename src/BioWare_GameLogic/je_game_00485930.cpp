// Function: je_game_00485930
// Address:  0x00485930 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:57:46.763Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485930
/*
 * Notes:
 * Jade Empire VM opcode handler (__stdcall, ret 8, 8-byte frame, no stack cookie). It pops one 32-bit operand through the VM object at g_pApp+0x9c; Pop fails (returns 0) when the operand stack is empty or the top entry's type byte is not 6. The popped value is copied to a second local and resolved via the object-id storage at g_pApp+0xa0, which returns a live object or null. For a live object the handler performs a genuine double call of virtual slot 0x18 (the first return only gates the second call) and reads virtual slot 0xe4 of the object returned by the second call; the value (or 0 when the object or slot 0x18 is null) is pushed back with the VM Push. Return codes: 0xffffff9c (-100) when the pop fails, 0xffffff9d (-99) when the push fails, 0 on success. Keeping both slot-0x18 calls reproduces the vtable reload `mov edx,[esi]`; caching the storage pointer pins the VM to EBX and the result to EDI.
 */

#include "je_common.h"

// BioWare_GameLogic.cpp - sub_00485930 (0x00485930, 144 bytes).
// VM opcode handler: pops a value from the interpreter stack, resolves it as
// an object id, asks the object for a sub-object and pushes one of its
// values back. Failures return negative VM error codes.

#define V(n) virtual void v##n();

class CObject {
public:
    V(0) V(1) V(2) V(3) V(4) V(5)
    virtual CObject* m18();
    V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
    V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26)
    V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36)
    V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46)
    V(47) V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55) V(56)
    virtual int mE4();
};

class CVM {
public:
    int Pop(int* pValue);
    int Push(int value);
};

class CStorage {
public:
    CObject* LookupId(int* pId);
};

struct CApp {
    char m_pad[0x9c];
    CVM* m_vm;         // +0x9c
    CStorage* m_store; // +0xa0
};

extern CApp* g_pApp;

int __stdcall JE_Opcode(int, int) {
    int result = 0;
    CVM* vm = g_pApp->m_vm;
    int value;
    if (!vm->Pop(&value))
        return -100;
    int id = value;
    CStorage* store = g_pApp->m_store;
    CObject* obj = store->LookupId(&id);
    if (obj) {
        if (obj->m18())
            result = obj->m18()->mE4();
        else
            result = 0;
    }
    return vm->Push(result) ? 0 : -99;
}

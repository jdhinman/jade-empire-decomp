// Function: je_game_0047ef70
// Address:  0x0047ef70 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:33.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ef70
/*
 * Notes:
 * Script command handler at 0x0047EF70 pops an object ID and an integer from the virtual machine at g_pAppManager+0x9C. If either pop fails it returns -100. On success it calls StopVisualEffectsByOwner with the object ID by value, the popped integer as the effect id, and immediate flag 1. The by-value CObjectId copy is what emits the reserved stack slot, late load of the id, and store through ESP. The handler is stdcall/thiscall-compatible with two stack arguments and ret 8; this is unused. Modders changing the immediate flag or the effect-id meaning should keep the pop order: object first, integer second. Locals occupy 8 bytes: integer at the lower slot, object id above it.
 */

#include "je_common.h"

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId(const CObjectId& rhs) {
        m_nId = rhs.m_nId;
    }
};

class VirtualMachine {
public:
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pValue);
};

class AppManager {
public:
    char pad[0x9c];
    VirtualMachine* m_pVirtualMachine;
};

extern AppManager* g_pAppManager;
extern void __cdecl StopVisualEffectsByOwner(CObjectId oidOwner, int nEffectId, int bImmediate);

int __stdcall sub_0047ef70(int nCommandId, int nParameters) {
    int nValue;
    unsigned long oidTarget;
    VirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    StopVisualEffectsByOwner(*(CObjectId*)&oidTarget, nValue, 1);
    return 0;
}

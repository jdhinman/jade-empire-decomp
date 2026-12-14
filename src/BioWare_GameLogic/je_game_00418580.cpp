// Function: je_game_00418580
// Address:  0x00418580 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:00:45.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418580
/*
 * Notes:
 * CSWGameObjectHandler::ProcessUpdate (BioWare_GameLogic.cpp) is a __thiscall game-object update driver that invokes a virtual preparation hook (vtable slot +0x20), checks whether both tracked object IDs at offsets +0x38 and +0x3C are equal to the global OBJECT_INVALID sentinel (0xFFFFFFFF), and conditionally dispatches the main update routine.
 * 
 * Struct layout and globals (this in ECX):
 * - +0x00: vtable pointer — slot 8 (+0x20) is virtual PrepareUpdate(void* pContext).
 * - +0x38: unsigned int m_oidPrimaryTarget — primary tracked game object ID.
 * - +0x3C: unsigned int m_oidSecondaryTarget — secondary tracked game object ID.
 * - g_oidInvalid: global unsigned int initialized to 0xFFFFFFFF (Aurora OBJECT_INVALID).
 * 
 * Parameters and behavior:
 * - Takes a single 32-bit stack argument (void* pContext at [esp+0x4], callee-cleaned via ret 0x4).
 * - Unconditionally calls this->PrepareUpdate(pContext) through the vtable.
 * - If both m_oidPrimaryTarget and m_oidSecondaryTarget equal g_oidInvalid, returns 0 immediately without calling ExecuteUpdate.
 * - If either object ID is valid, calls this->ExecuteUpdate(pContext) and returns its integer result.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Preserves this in ESI and pContext in EDI across the virtual call, loads g_oidInvalid once into EAX for both comparisons, and emits two distinct pop edi / pop esi / ret 0x4 epilogues for the early-zero and ExecuteUpdate return paths.
 */

#include "je_common.h"

extern unsigned int g_oidInvalid;

class CSWGameObjectHandler {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void PrepareUpdate(void* pContext);

    unsigned char m_pad04[0x34];
    unsigned int m_oidPrimaryTarget;
    unsigned int m_oidSecondaryTarget;

    int ExecuteUpdate(void* pContext);
    int ProcessUpdate(void* pContext);
};

int CSWGameObjectHandler::ProcessUpdate(void* pContext)
{
    PrepareUpdate(pContext);
    if (m_oidPrimaryTarget == g_oidInvalid && m_oidSecondaryTarget == g_oidInvalid) {
        return 0;
    }
    return ExecuteUpdate(pContext);
}

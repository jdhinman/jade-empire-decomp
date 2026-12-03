// Function: je_game_004d96f0
// Address:  0x004d96f0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:25.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d96f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004D96F0, 82 bytes, ret 0x4) taking one pointer argument (`ScriptArg* arg`). At entry, it loads the resource manager pointer from the global application root singleton at offset +0x9C into a local (`EBX`), then invokes vtable slot +0xA4 (index 41) on `this->m_pObject` (stored at offset +0x00). If that virtual call returns 1, the method exits early with status code 3. Otherwise, it reloads `m_pObject` from `[ESI]`, reads its tag/resource field at offset +0x08 (`m_nTag`), reads `arg->m_nHandle` at offset +0x34, and calls `ResManager::je_res_00697a60(arg->m_nHandle, m_pObject->m_nTag, 1)` via `__thiscall`. Finally, it clears `arg->m_nHandle` to 0 and returns status code 2. Edge cases: no null checks are performed on `g_pAppRoot`, `m_pObject`, or `arg`; `m_pObject` is reloaded after the virtual call due to potential aliasing, and `pResMgr` must be cached before the branch to preserve the prologue load and callee-saved register allocation.
 */

#include "je_common.h"

struct ResManager {
    void je_res_00697a60(uint32_t arg0, uint32_t arg1, int32_t arg2);
};

struct AppRoot {
    uint8_t pad00[0x9c];
    ResManager* m_pResManager;
};

extern AppRoot* g_pAppRoot;

struct InnerObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual int32_t GetState();
    uint32_t m_nId;
    uint32_t m_nTag;
};

struct ScriptArg {
    uint8_t pad00[0x34];
    uint32_t m_nHandle;
};

struct GameLogicHandler {
    InnerObject* m_pObject;
    int32_t sub_004d96f0(ScriptArg* arg);
};

int32_t GameLogicHandler::sub_004d96f0(ScriptArg* arg) {
    ResManager* pResMgr = g_pAppRoot->m_pResManager;
    if (m_pObject->GetState() == 1) {
        return 3;
    }
    pResMgr->je_res_00697a60(arg->m_nHandle, m_pObject->m_nTag, 1);
    arg->m_nHandle = 0;
    return 2;
}

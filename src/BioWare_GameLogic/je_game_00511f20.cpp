// Function: je_game_00511f20
// Address:  0x00511f20 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:51.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511f20
/*
 * Notes:
 * Function sub_00511f20 (VA 0x00511f20, 90 bytes, BioWare_GameLogic.cpp) is a __thiscall method on a game logic object whose target object ID (uint32_t) resides at offset +0x3c. It resolves the target object twice via g_pAppManager->GetObjectManager() (offset +0xa0 in the global manager) calling je_game_00461950 with a temporary stack slot [esp+0x4] bound to const uint32_t&. Using inline GetObjectManager() and GetId() getters produces MSVC .NET 2003 register allocation with ECX holding g_pAppManager/[ECX+0xa0], EDX holding the temporary address, and a single 4-byte frame slot (push ecx / pop ecx). If the first lookup returns non-null, it performs the lookup again, invokes virtual slot 51 (vtable +0xcc) to fetch a sub-object pointer, and if non-null invokes virtual slot 28 (vtable +0x70) on that sub-object. Edge cases: gracefully returns early when either the object lookup or the +0xcc virtual accessor returns NULL.
 */

#include "je_common.h"

class CSubObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
};

class CTargetObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual CSubObj* GetSubObj();
};

class CObjectManager {
public:
    CTargetObj* Lookup(const uint32_t& id);
};

class CAppManager {
public:
    uint8_t pad[0xa0];
    CObjectManager* m_pObjectManager;
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;

class CGameLogic {
public:
    uint8_t pad[0x3c];
    uint32_t m_nObjectId;

    uint32_t GetId() const { return m_nObjectId; }
    CTargetObj* GetTarget() {
        return g_pAppManager->GetObjectManager()->Lookup(GetId());
    }

    void sub_00511f20();
};

void CGameLogic::sub_00511f20() {
    if (GetTarget()) {
        CSubObj* pSub = GetTarget()->GetSubObj();
        if (pSub) {
            pSub->v28();
        }
    }
}

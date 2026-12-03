// Function: je_game_004815c0
// Address:  0x004815c0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:44:39.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004815c0
/*
 * Notes:
 * NWScript Virtual Machine command handler in BioWare_GameLogic.cpp (VA 0x004815c0, 137 bytes). Pops an object ID from the scripting VM stack via g_pServerExoApp->m_pVirtualMachine (+0x9c -> je_crt_00694ca0), wraps it in a 4-byte CObjectHandle, and resolves the corresponding CGameObject pointer through g_pServerExoApp->m_pObjectArray (+0xa0 -> je_game_00461950). If the object exists, it invokes the virtual method at CGameObject vtable offset +0x7c (slot 31) to obtain a related CGameObject (such as its containing area or owner/master object): if non-null, it invokes vtable+0x7c again and reads the related object's m_idSelf field at offset +0x04; otherwise it defaults to OBJECT_INVALID (0xFFFFFFFF). Finally, it pushes the resulting object ID onto the VM stack via je_crt_00694940. ABI and error codes: uses __stdcall (ret 0x8) with two unused 32-bit script command parameters (nCommandId, nParameters), returns -100 (0xFFFFFF9C) on stack pop failure, -99 (0xFFFFFF9D) on stack push failure, and 0 on success. Edge cases: invalid/unresolvable object IDs or null related-object pointers safely push 0xFFFFFFFF without dereferencing null. Codegen note: declaring the CObjectHandle before caching the m_pObjectArray local reproduces VC7.1's exact callee-saved register allocation (ebx/edi/esi) and late shrink-wrapped push esi.
 */

#include "je_common.h"

struct CObjectHandle {
    uint32_t m_nId;
    CObjectHandle(uint32_t id) : m_nId(id) {}
};

struct CGameObject {
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0;
    virtual CGameObject* GetRelatedObject() = 0;
    uint32_t m_idSelf;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outId);
    int32_t StackPushObject(uint32_t objId);
};

struct CGameObjectArray {
    CGameObject* LookupObject(const CObjectHandle& hObj);
};

struct CServerExoApp {
    uint8_t pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CServerExoApp* g_pServerExoApp;

int32_t __stdcall sub_004815c0(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    uint32_t nObjectId;
    uint32_t nResultId = 0xFFFFFFFF;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    CObjectHandle hLookup(nObjectId);
    CGameObjectArray* pArray = g_pServerExoApp->m_pObjectArray;
    CGameObject* pObj = pArray->LookupObject(hLookup);
    if (pObj != 0) {
        if (pObj->GetRelatedObject() == 0) {
            nResultId = 0xFFFFFFFF;
        } else {
            nResultId = pObj->GetRelatedObject()->m_idSelf;
        }
    }
    return pVM->StackPushObject(nResultId) ? 0 : -99;
}

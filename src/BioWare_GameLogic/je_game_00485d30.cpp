// Function: je_game_00485d30
// Address:  0x00485d30 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:02:30.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485d30
/*
 * Notes:
 * BioWare_GameLogic.cpp Script VM command handler at VA 0x00485d30 (121 bytes, __stdcall with two unused int32 stack args, ret 0x8). It initializes a 32-bit object ID sentinel to 0xffffffff and calls CVirtualMachine::StackPopObject(&oidObject); on failure it returns -100 (0xffffff9c). On success it copies the popped ID into a lookup key, obtains the CGameObjectArray* from the global CGameApp singleton at offset +0xa0 (the VirtualMachine* lives at +0x9c), calls CGameObjectArray::GetGameObject(&oidKey), and reads the int32 property at object offset +0x4c8 when the lookup returns non-null, otherwise leaving the result at 0. It then calls CVirtualMachine::StackPushInteger(nResult) and returns 0 on success or -99 (0xffffff9d) on failure using MSVC 2003's branchless neg/sbb/and 0x63/add 0xffffff9d idiom for (x != 0) ? 0 : -99. Codegen details: the 8-byte local frame keeps oidObject at [esp] and oidKey at [esp+4]; the oidObject argument address is materialized into EDX while ECX receives the VM this-pointer, and naming pArray as a local reproduces the ECX/EDX assignment during the lookup. nResult is kept in ESI across the GetGameObject call (hence push esi in the success path and pop esi before the shared epilogue). The VM pointer and app pointer are re-read from the global after the calls because the global could alias, which is why no callee-saved register holds the manager pointer.
 */

#include "je_common.h"

struct CGameObject {
    uint8_t m_pad00[0x4c8];
    int32_t m_nField4C8;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

struct CGameApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CGameApp* g_pAppManager;

int32_t __stdcall sub_00485d30(int32_t nCommandId, int32_t nParameters)
{
    uint32_t oidObject = 0xffffffff;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    uint32_t oidKey = oidObject;
    int32_t nResult = 0;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObject = pArray->GetGameObject(&oidKey);
    if (pObject != 0) {
        nResult = pObject->m_nField4C8;
    }
    CGameApp* g2 = g_pAppManager;
    return g2->m_pVirtualMachine->StackPushInteger(nResult) ? 0 : -99;
}

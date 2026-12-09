// Function: je_game_004d9ca0
// Address:  0x004d9ca0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:43:48.538Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d9ca0
/*
 * Notes:
 * Retrieves the dialogue/conversation `CResRef` for a wrapped game object by dispatching to `CCreature::GetConversation()` or `CArtPlaceable::GetConversation()` (`CObjectDialogProxy::GetConversation`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0x4`, returning `CResRef` by value via hidden sret pointer, called by dialogue/AI systems including `0x0041b270`, `0x00486160`, `0x00497200`, `0x004dcc20`, and `0x004de260`).
 * 
 * Key structs & offsets:
 * - `CObjectDialogProxy`: holds `CGameObject* m_pObject` at `+0x00`.
 * - `CGameObject`: virtual slot 6 (`+0x18`) `AsCreature()` and slot 15 (`+0x3c`) `AsArtPlaceable()`.
 * - `CCreature`: holds `CCreatureStaticRes* m_pStaticRes` at `+0x1c`, with `CResRef m_resConversation` at `+0xc0` (header assert in `CCreature.h` line `0x446`).
 * - `CArtPlaceable`: holds `CPlaceableStaticRes* m_pStaticRes` at `+0x1c`, with `CResRef m_resConversation` at `+0x11c` (header assert in `artplaceable.h` line `0xaf`).
 * 
 * Algorithm & side effects:
 * 1. Constructs a local `CResRef resConv("")` (`0x00656c00`, protected by a `/GS` stack cookie in the `0x24`-byte frame).
 * 2. Calls `m_pObject->AsCreature()`; if non-null, calls `AsCreature()->GetConversation()` (asserting `m_pStaticRes != NULL` at `CCreature.h:0x446`) and assigns to `resConv`.
 * 3. Else calls `m_pObject->AsArtPlaceable()`; if non-null, calls `AsArtPlaceable()->GetConversation()` (asserting `m_pStaticRes != NULL` at `artplaceable.h:0xaf`) and assigns to `resConv`.
 * 4. Copies `resConv` (4 dwords) into the caller's hidden sret pointer and returns it.
 * 
 * Compiler codegen notes:
 * - Declaring `CResRefVal operator=(const CResRefVal&)` returning by value (`0x00655020`) accounts for the extra 16-byte temporary sret slot (`[esp+0x04..0x13]`) and lets MSVC 7.1 tail-merge the assignment from both branches.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResRefVal {
    char m_resRef[16];

    CResRefVal(const char* pszName);
    CResRefVal operator=(const CResRefVal& rhs);
};

struct CCreatureStaticRes {
    uint8_t m_aPad00[0xc0];
    CResRefVal m_resConversation; // +0xc0
};

struct CCreature {
    uint8_t m_aPad00[0x1c];
    CCreatureStaticRes* m_pStaticRes; // +0x1c

    const CResRefVal& GetConversation() {
        if (!m_pStaticRes) {
            g_pExoBase->m_pDebug->Assert(
                0x446,
                "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
                "CCreature::GetConversation() Static CResObject NULL");
        }
        return m_pStaticRes->m_resConversation;
    }
};

struct CPlaceableStaticRes {
    uint8_t m_aPad00[0x11c];
    CResRefVal m_resConversation; // +0x11c
};

struct CArtPlaceable {
    uint8_t m_aPad00[0x1c];
    CPlaceableStaticRes* m_pStaticRes; // +0x1c

    const CResRefVal& GetConversation() {
        if (!m_pStaticRes) {
            g_pExoBase->m_pDebug->Assert(
                0xaf,
                "c:\\backup\\bioware\\jadepc\\warriors\\artplaceable.h",
                "CArtPlaceable::GetConversation(): m_pStaticCResObject NULL");
        }
        return m_pStaticRes->m_resConversation;
    }
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CCreature* AsCreature();         // +0x18 (slot 6)
    virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14();
    virtual CArtPlaceable* AsArtPlaceable(); // +0x3c (slot 15)
};

struct CObjectDialogProxy {
    CGameObject* m_pObject;

    CResRefVal GetConversation();
};

CResRefVal CObjectDialogProxy::GetConversation()
{
    CResRefVal resConv("");
    CGameObject* pObj = m_pObject;
    if (pObj->AsCreature()) {
        resConv = pObj->AsCreature()->GetConversation();
    } else if (pObj->AsArtPlaceable()) {
        resConv = pObj->AsArtPlaceable()->GetConversation();
    }
    return resConv;
}

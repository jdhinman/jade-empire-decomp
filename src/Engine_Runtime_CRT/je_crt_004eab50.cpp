// Function: je_crt_004eab50
// Address:  0x004eab50 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:35:43.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eab50
/*
 * Notes:
 * Subsystem: Area Object Management / Placeable State Cleanup (`CGameManager`, `CObjectID`, `CPlaceableObject`).
 * 
 * Role: `DeactivateCurrentAreaObjects()` (`__cdecl`, 0 parameters) iterates over every loaded type-`8` object in the currently active area, clearing state and disabling each object whose virtual `IsActive()` check returns non-zero.
 * 
 * Parameters & Key Struct Offsets:
 * - `g_pApp` (`0x76c924`) -> `m_pGame` (`+0xa0`): Global `CGameManager*`.
 *   - `+0x11c`: `CObjectID m_oidCurrentArea` — packed area object ID decoded using the five global bitfield constants (`0x6e8350` local flag `0x20000`, `0x6e8368`/`0x6e836c` local mask/shift, `0x6e8360`/`0x6e8364` global mask/shift).
 * - `CPlaceableObject` virtual methods:
 *   - vtable `+0x94` (slot 37): `int IsActive()` — gates whether cleanup runs on this object.
 *   - vtable `+0xb0` (slot 44): `void SetEnabled(int bEnabled)` — called with `0`.
 *   - non-virtual `ClearState()` (`0x4f6200`).
 * 
 * Algorithm & Side Effects:
 * 1. Extracts `nAreaIndex` (`ebx`) from `g_pApp->m_pGame->m_oidCurrentArea.GetIndex()`.
 * 2. Queries the first type-`8` object via `CGameManager::GetAreaObject(nAreaIndex, 8, 0, 1)` (`0x4601b0`).
 * 3. While `pObj` (`esi`) is non-null:
 *    - If `pObj->IsActive()` returns non-zero, calls `pObj->ClearState()` and `pObj->SetEnabled(0)`.
 *    - Increments `nIndex` (`edi`) and fetches the next object via `g_pApp->m_pGame->GetAreaObject(nAreaIndex, 8, nIndex, 1)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` reuses the already-loaded `g_pApp->m_pGame` (`edx`) for the initial `GetAreaObject` call, reloads `g_pApp->m_pGame` inside the loop after virtual calls, and hoists the common `shr eax, cl` out of the `CObjectID::GetIndex()` conditional.
 */

extern unsigned int g_nObjectIDLocalFlag;
extern unsigned int g_nObjectIDLocalMask;
extern unsigned int g_nObjectIDLocalShift;
extern unsigned int g_nObjectIDGlobalMask;
extern unsigned int g_nObjectIDGlobalShift;

struct CObjectID {
    unsigned int m_nID;

    unsigned int GetIndex() const {
        if (m_nID & g_nObjectIDLocalFlag) {
            return (m_nID & g_nObjectIDLocalMask) >> g_nObjectIDLocalShift;
        }
        return (m_nID & g_nObjectIDGlobalMask) >> g_nObjectIDGlobalShift;
    }
};

struct CPlaceableObject {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void vfn50();
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual void vfn60();
    virtual void vfn64();
    virtual void vfn68();
    virtual void vfn6c();
    virtual void vfn70();
    virtual void vfn74();
    virtual void vfn78();
    virtual void vfn7c();
    virtual void vfn80();
    virtual void vfn84();
    virtual void vfn88();
    virtual void vfn8c();
    virtual void vfn90();
    virtual int IsActive();
    virtual void vfn98();
    virtual void vfn9c();
    virtual void vfna0();
    virtual void vfna4();
    virtual void vfna8();
    virtual void vfnac();
    virtual void SetEnabled(int bEnabled);

    void ClearState();
};

struct CGameManager {
    unsigned char m_pad00[0x11c];
    CObjectID m_oidCurrentArea;

    CPlaceableObject* GetAreaObject(unsigned int nAreaIndex, int nObjectType, int nListIndex, int bOnlyLoaded);
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;
};

extern CClientApp* g_pApp;

void DeactivateCurrentAreaObjects() {
    int nIndex = 0;
    unsigned int nAreaIndex = g_pApp->m_pGame->m_oidCurrentArea.GetIndex();
    CPlaceableObject* pObj = g_pApp->m_pGame->GetAreaObject(nAreaIndex, 8, 0, 1);
    while (pObj) {
        if (pObj->IsActive()) {
            pObj->ClearState();
            pObj->SetEnabled(0);
        }
        ++nIndex;
        pObj = g_pApp->m_pGame->GetAreaObject(nAreaIndex, 8, nIndex, 1);
    }
}

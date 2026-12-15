// Function: je_anim_004a8e90
// Address:  0x004a8e90 (325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:19:50.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8e90
/*
 * Notes:
 * Role and Subsystem:
 * CAnimationSkeleton::ClearActiveState (Animation_Skeleton.cpp) resets an active skeletal animation interaction state, clearing its scheduled event, closing an associated HUD/GUI overlay panel if display text was set, and stopping up to two active sound handles.
 * 
 * Parameters and Key Struct Offsets:
 * Takes `this` (`CAnimationSkeleton*`) in ECX with no stack parameters. Relevant fields on `CAnimationSkeleton`:
 * - `+0x000`: vtable pointer; virtual slot 33 (`+0x84`) returns `CEventList*` via `GetEventList()`.
 * - `+0x3e8`: `int32_t m_nSecondarySoundId` (sentinel `-1` when inactive).
 * - `+0x3f8`: `int32_t m_nPrimarySoundId` (sentinel `-1` when inactive).
 * - `+0x4e8`: `CExoLocString m_locDisplayText` (localized text record).
 * - `+0x514`: `uint8_t m_bActive` (guard flag; returns immediately if 0).
 * Global `g_pGameApp` exposes `CGuiManager* m_pGuiManager` at `+0xb4`, and `g_InvalidObjectId` holds the `-1` sentinel `CObjectId`.
 * 
 * Algorithm and Side Effects:
 * 1. If `m_bActive == 0`, returns immediately without modifying state.
 * 2. Clears `m_bActive = 0` and invokes `GetEventList()->RemoveEvent(0x1f50)`.
 * 3. Queries `m_locDisplayText.GetString(0)` (returning a 12-byte `CExoStringObj` by value) and compares it against `""`. When non-empty, checks `g_pGameApp->m_pGuiManager->GetPanel(0x42)` and calls `ClosePanel(0x42)` if present.
 * 4. For each of `m_nPrimarySoundId` (`+0x3f8`) and `m_nSecondarySoundId` (`+0x3e8`), if not `-1`, constructs a temporary `CSoundController`, calls `StopSound(id, g_InvalidObjectId)`, and resets the handle to `-1`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 3-state SEH frame (`sub esp, 0x14`) covering the temporary 12-byte `CExoStringObj` (state 0) and the two temporary `CSoundController` instances with empty virtual destructors (states 1 and 2). Passing `CObjectId` by value with a self-assignment-guarded copy constructor reproduces the exact inline copy sequence and temporary pointer spill.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;

    ~CExoStringObj();
    int operator!=(const char* pStr) const;
};

class CExoLocString {
public:
    uint32_t m_nPad[4];

    CExoStringObj GetString(int32_t nGender) const;
};

class CObjectId {
public:
    int32_t m_nId;

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

extern CObjectId g_InvalidObjectId;

class CSoundController {
public:
    CSoundController() {}
    virtual ~CSoundController() {}

    void StopSound(int32_t nSoundId, CObjectId objectId);
};

class CEventList {
public:
    void RemoveEvent(uint16_t nEventId);
};

class CGuiManager {
public:
    void* GetPanel(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId);
};

class CGameApp {
public:
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CGameApp* g_pGameApp;

class CAnimationSkeleton {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual CEventList* GetEventList();

    unsigned char m_pad04[0x3e4];
    int32_t m_nSecondarySoundId;
    unsigned char m_pad3ec[0xc];
    int32_t m_nPrimarySoundId;
    unsigned char m_pad3fc[0xec];
    CExoLocString m_locDisplayText;
    unsigned char m_pad4f8[0x1c];
    uint8_t m_bActive;

    void ClearActiveState();
};

void CAnimationSkeleton::ClearActiveState() {
    if (!m_bActive) {
        return;
    }

    m_bActive = 0;
    GetEventList()->RemoveEvent(0x1f50);

    if (m_locDisplayText.GetString(0) != "") {
        if (g_pGameApp->m_pGuiManager->GetPanel(0x42)) {
            g_pGameApp->m_pGuiManager->ClosePanel(0x42);
        }
    }

    if (m_nPrimarySoundId != -1) {
        CSoundController().StopSound(m_nPrimarySoundId, g_InvalidObjectId);
        m_nPrimarySoundId = -1;
    }

    if (m_nSecondarySoundId != -1) {
        CSoundController().StopSound(m_nSecondarySoundId, g_InvalidObjectId);
        m_nSecondarySoundId = -1;
    }
}

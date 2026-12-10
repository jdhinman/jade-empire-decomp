// Function: je_crt_00435260
// Address:  0x00435260 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:13:19.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435260
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine area object broadcast utility (`CAreaBroadcastHelper::NotifyAllAreaCreatures` in `Engine_Runtime_CRT.cpp`). Extracts the active area's bit-packed index from its `CObjectId` and iterates over every type-2 (creature) object in that area, invoking a notification handler with the caller-supplied parameter.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`__thiscall`, `ret 0x4`); `nParam` (`int`) on stack.
 * - `g_pAppManager` (`0x76c924`) -> `+0xa0` (`m_pClientExoApp`, `CClientExoAppInternal*`): exposes `GetAreaState()` (`0x4246d0`), `GetFirstObjectInArea(uint, int, int*)` (`0x461200`), and `GetNextObjectInArea(uint, int, int*)` (`0x460410`).
 * - `CAreaState` `+0x08`: `CObjectId m_oAreaId` decoded via `.rdata` bitfield descriptors `0x6e8350` (`0x20000` extended flag), `0x6e8368`/`0x6e836c` (extended mask `0x1ffff`, shift `0`), and `0x6e8360`/`0x6e8364` (standard mask `0x3fff`, shift `0`).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches `pApp = g_pAppManager->m_pClientExoApp` and decodes `nAreaIndex` from `pApp->GetAreaState()->m_oAreaId`.
 * 2. Calls `pApp->GetFirstObjectInArea(nAreaIndex, 2, &nIter)` to obtain the first creature in the current area.
 * 3. While `pCreature != 0`, invokes `pCreature->ApplyAreaNotification(nParam)` (`0x4b8030`) and advances via `GetNextObjectInArea(nAreaIndex, 2, &nIter)`.
 * 
 * Modding & Codegen Notes:
 * Type filter `2` targets all active creatures in the loaded area. MSVC 7.1 shrink-wraps `push ebx` inside the `pCreature != 0` guard so empty areas avoid saving `ebx`, and emits a single shared `shr eax, cl` after selecting the standard vs. extended bitmask/shift pair.
 */

extern unsigned int g_nExtendedAreaFlag;
extern unsigned int g_nStandardAreaMask;
extern unsigned int g_nStandardAreaShift;
extern unsigned int g_nExtendedAreaMask;
extern unsigned int g_nExtendedAreaShift;

struct CObjectId {
    unsigned int m_nRawId;

    unsigned int ExtractAreaIndex() const {
        if (m_nRawId & g_nExtendedAreaFlag) {
            return (m_nRawId & g_nExtendedAreaMask) >> g_nExtendedAreaShift;
        }
        return (m_nRawId & g_nStandardAreaMask) >> g_nStandardAreaShift;
    }
};

class CAreaState {
public:
    unsigned char m_pad00[8];
    CObjectId m_oAreaId;
};

class CAreaCreature {
public:
    void ApplyAreaNotification(int nParam);
};

class CClientExoAppInternal {
public:
    CAreaState* GetAreaState();
    CAreaCreature* GetFirstObjectInArea(unsigned int nAreaIndex, int nObjectType, int* pnIter);
    CAreaCreature* GetNextObjectInArea(unsigned int nAreaIndex, int nObjectType, int* pnIter);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CAreaBroadcastHelper {
public:
    void NotifyAllAreaCreatures(int nParam);
};

void CAreaBroadcastHelper::NotifyAllAreaCreatures(int nParam) {
    int nIter;
    CClientExoAppInternal* pApp = g_pAppManager->m_pClientExoApp;
    unsigned int nAreaIndex = pApp->GetAreaState()->m_oAreaId.ExtractAreaIndex();
    CAreaCreature* pCreature = pApp->GetFirstObjectInArea(nAreaIndex, 2, &nIter);
    while (pCreature != 0) {
        pCreature->ApplyAreaNotification(nParam);
        pCreature = pApp->GetNextObjectInArea(nAreaIndex, 2, &nIter);
    }
}

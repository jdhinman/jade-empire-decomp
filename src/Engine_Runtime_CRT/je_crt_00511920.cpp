// Function: je_crt_00511920
// Address:  0x00511920 (486 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:24:04.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511920
/*
 * Notes:
 * CRumbleManager::CRumbleManager() initializes the controller rumble/haptics manager by loading both the gameplay "rumble" and cutscene "movierumble" 2DA tables into a contiguous array of 0x30-byte CRumbleEffect definitions.
 * 
 * Key Struct Offsets & Layout:
 * - `this` (ECX, `CRumbleManager*`):
 *   - `+0x00..+0x0b`: `CExoArrayList<CRumbleEffect> m_aEffects` (element size `0x30` bytes, `SetSize` at `0x5118a0`).
 *   - `+0x0c..+0x17`: `CExoArrayList<int> m_aActiveRumbles`.
 *   - `+0x18`: `int m_bEnabled` (initialized to `1`).
 *   - `+0x1c`: `int m_nField1c` (initialized to `0`).
 *   - `+0x20`: `int m_nMovieRumbleOffset` (row count of `rumble.2da`, marking where `movierumble.2da` entries begin).
 * 
 * Algorithm & Side Effects:
 * - Default-constructs both `CExoArrayList` members, sets `m_bEnabled = 1`, `m_nField1c = 0`.
 * - Allocates `new C2DA("rumble", 0)` and `new C2DA("movierumble", 0)` (`sizeof == 0x84`, by-value 16-byte `CResRef`), calling `Load2DArray()` on each.
 * - Records `m_nMovieRumbleOffset = pRumble2DA->m_table.GetNumRows()` (subobject `+0x1c`, vtable `+0x08`) and resizes `m_aEffects` to the combined row count.
 * - Populates `m_aEffects[0 .. m_nMovieRumbleOffset - 1]` from `pRumble2DA` and `m_aEffects[m_nMovieRumbleOffset .. total - 1]` from `pMovieRumble2DA` via `CRumbleEffect::LoadFrom2DA(i, p2DA)`, with inlined `CExoArrayList::operator[]` bounds checks (`exobase.h` line 1835).
 * - Deletes `pMovieRumble2DA` and `pRumble2DA` via their virtual destructors and returns `this`.
 * 
 * Codegen Notes:
 * - Two non-trivial `CExoArrayList` members plus two `new C2DA` allocations create a 4-state SEH unwind frame (`sub esp, 0x10`), with MSVC strength-reducing Loop 1's `i * 0x30` offset into `[esp+0x10]` and using `(edi + edi*2) << 4` in Loop 2.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CResRefObj {
public:
    char m_resRef[16];

    CResRefObj(const char* szName);
};

class C2DATable {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();

    unsigned char m_pad04[0x18];
    C2DATable m_table;
    unsigned char m_pad20[0x64];

    C2DA(CResRefObj resRef, int bFlag);
    int Load2DArray();
};

class CRumbleEffect {
public:
    unsigned char m_pad00[0x30];

    void LoadFrom2DA(int nRow, C2DA* p2DA);
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    CExoArrayList() : m_nCount(0), m_nAllocated(0), m_pElements(0) {}
    ~CExoArrayList();

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRumbleManager {
public:
    CExoArrayList<CRumbleEffect> m_aEffects;
    CExoArrayList<int> m_aActiveRumbles;
    int m_bEnabled;
    int m_nField1c;
    int m_nMovieRumbleOffset;

    CRumbleManager();
};

CRumbleManager::CRumbleManager()
    : m_aEffects(), m_aActiveRumbles(), m_bEnabled(1), m_nField1c(0)
{
    C2DA* pRumble2DA = new C2DA("rumble", 0);
    pRumble2DA->Load2DArray();

    C2DA* pMovieRumble2DA = new C2DA("movierumble", 0);
    pMovieRumble2DA->Load2DArray();

    m_nMovieRumbleOffset = pRumble2DA->m_table.GetNumRows();
    m_aEffects.SetSize(m_nMovieRumbleOffset + pMovieRumble2DA->m_table.GetNumRows());

    for (int i = 0; i < pRumble2DA->m_table.GetNumRows(); ++i) {
        m_aEffects[i].LoadFrom2DA(i, pRumble2DA);
    }

    for (int i = 0; i < pMovieRumble2DA->m_table.GetNumRows(); ++i) {
        m_aEffects[m_nMovieRumbleOffset + i].LoadFrom2DA(i, pMovieRumble2DA);
    }

    if (pMovieRumble2DA != 0) {
        delete pMovieRumble2DA;
    }
    if (pRumble2DA != 0) {
        delete pRumble2DA;
    }
}

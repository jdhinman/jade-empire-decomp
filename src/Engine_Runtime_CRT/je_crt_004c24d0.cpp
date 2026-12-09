// Function: je_crt_004c24d0
// Address:  0x004c24d0 (585 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:31:20.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c24d0
/*
 * Notes:
 * CCreature::AddCombatStyle (0x004c24d0) adds a combat style to a creature's style list (`m_aStyles` at +0x464) or reactivates a previously removed style entry matching `nStyleId`, initializing it with `nRank` and the creature's appearance type.
 * 
 * Parameters & Key Offsets:
 * - `this` (CCreature*): reads `m_pResObject` (+0x1C, with `m_nAppearanceType` at +0xE8), `m_aStyles` (`CExoArrayList<CCombatStyle*>` at +0x464: `m_nCount` +0x00, `m_nAllocated` +0x04, `m_pElements` +0x08), and `m_nAppearanceOverride` (+0x4CC).
 * - `nStyleId` (int32_t): 31-bit style identifier to add or reactivate.
 * - `nRank` (int32_t): initial rank/level passed to `CCombatStyle::Initialize(nStyleId, nRank, 0, nAppearanceType)` (0x0046daa0).
 * - `CCombatStyle` (size 0x110): stores `m_nRawId` at +0x00 where bit 31 (`0x80000000`) marks an inactive/removed slot and bits 0..30 hold the style ID.
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i = 0 .. m_aStyles.GetCount() - 1`, checking each element via bounds-checked `operator[]` (asserting at `exobase.h:0x72b`). Masks off bit 31 if inactive (`!(m_nRawId >> 31)` is false) and compares against `nStyleId`.
 * 2. If a matching style is found: returns immediately if already active; otherwise resolves `GetAppearanceType()` (using `m_nAppearanceOverride` if >= 0, else asserting `m_pResObject` at `CCreature.h:0x40d` and reading `+0xE8`) and calls `m_aStyles[i]->Initialize(nStyleId, nRank, 0, nAppearanceType)`.
 * 3. If no matching style exists: allocates `new CCombatStyle()` (0x110 bytes, ctor 0x0046d520 under SEH state 0), appends it via `CExoArrayList::Add` (asserting `m_nCount <= m_nAllocated` at `exobase.h:0x77c`, growing via `Allocate` 0x00514680 with doubling or initial capacity 16), and initializes the newly appended tail slot.
 * 
 * Compiler / Codegen Notes:
 * - `IsActive()` written as `(~(m_nRawId >> 31)) & 1` emits the exact `shr reg, 0x1f; not reg; test reg8, 1` sequence, and calling `GetCount()` in the loop condition emits the initial `mov eax, [ebx+0x464]; test eax, eax; jle` pre-check.
 * - MSVC 7.1 tail-merges the `m_aStyles[idx]->Initialize(...)` call across both the reactivate and newly-allocated paths and reuses the dead parameter slot `[esp+0x20]` for the `operator new` pointer so no extra local frame (`sub esp`) is needed.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    void Allocate(int32_t nSize);

    int32_t GetCount() const { return m_nCount; }
    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(
                0x72B,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[nIndex];
    }

    void Add(T pItem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(
                0x77C,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nCount] = pItem;
        m_nCount++;
    }
};

class CResObject {
public:
    uint8_t m_pad00[0xE8];
    int32_t m_nAppearanceType;
};

class CCombatStyle {
public:
    uint32_t m_nRawId;
    uint8_t m_pad04[0x110 - 0x04];

    CCombatStyle();
    void Initialize(int32_t nStyleId, int32_t nRank, int32_t bArg2, int32_t nAppearanceType);

    int32_t IsActive() const { return (~(m_nRawId >> 31)) & 1; }
};

class CCreature {
public:
    uint8_t m_pad00[0x1C];
    CResObject* m_pResObject;
    uint8_t m_pad20[0x464 - 0x20];
    CExoArrayList<CCombatStyle*> m_aStyles;
    uint8_t m_pad470[0x4CC - 0x470];
    int32_t m_nAppearanceOverride;

    int32_t GetAppearanceType() {
        if (m_nAppearanceOverride >= 0) {
            return m_nAppearanceOverride;
        }
        if (!m_pResObject) {
            g_pExoBase->m_pDebug->Assert(
                0x40D,
                "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
                "CCreature::GetAppearanceType() Static CResObject");
        }
        return m_pResObject->m_nAppearanceType;
    }

    void AddCombatStyle(int32_t nStyleId, int32_t nRank);
};

void CCreature::AddCombatStyle(int32_t nStyleId, int32_t nRank) {
    for (int32_t i = 0; i < m_aStyles.GetCount(); i++) {
        int32_t nExistingId = m_aStyles[i]->IsActive()
            ? (int32_t)m_aStyles[i]->m_nRawId
            : (int32_t)(m_aStyles[i]->m_nRawId & 0x7FFFFFFF);
        if (nExistingId == nStyleId) {
            if (!m_aStyles[i]->IsActive()) {
                m_aStyles[i]->Initialize(nStyleId, nRank, 0, GetAppearanceType());
            }
            return;
        }
    }

    CCombatStyle* pStyle = new CCombatStyle();
    m_aStyles.Add(pStyle);
    m_aStyles[m_aStyles.GetCount() - 1]->Initialize(nStyleId, nRank, 0, GetAppearanceType());
}

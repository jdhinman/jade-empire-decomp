// Function: je_crt_004ba960
// Address:  0x004ba960 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:24:54.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba960
/*
 * Notes:
 * Subsystem: Creature Visuals / Attachments (`CCreature`, `CCreature.h`).
 * 
 * Role: `CCreature::RefreshAttachmentAppearances()` (`__thiscall`, 0 stack parameters) iterates through every attachment/visual item registered in a creature's `CExoArrayList` and updates each non-null attachment with the creature's current appearance type ID.
 * 
 * Parameters & Key Struct Offsets (`CCreature`):
 * - `this` (`ecx`, preserved in `esi`): `CCreature` instance.
 *   - `+0x1c`: `CResCreature* m_pStaticObject` — static creature template resource (`CResObject`), holding the fallback `int m_nAppearanceType` at `+0xe8`.
 *   - `+0x464`: `CExoArrayList<CCreatureAttachment*> m_aAttachments`:
 *     - `+0x464`: `int m_nNum`
 *     - `+0x468`: `int m_nAllocated`
 *     - `+0x46c`: `CCreatureAttachment** m_pElements`
 *   - `+0x4cc`: `int m_nAppearanceType` — dynamic appearance override (`>= 0` when active; `< 0` defers to `m_pStaticObject->m_nAppearanceType`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` (`edi`) from `0` while `i < m_aAttachments.m_nNum` (re-evaluated each iteration).
 * 2. Fetches `pAttachment = m_aAttachments[i]` with `CExoArrayList::operator[]` bounds checking (asserting via `g_pExoBase->m_pDebug->AssertFailure(0x72b, "...\\exobase.h", 0)` on out-of-range index).
 * 3. If `pAttachment` is non-null, evaluates the inlined `CCreature::GetAppearanceType()`: returns `m_nAppearanceType` if `>= 0`, otherwise asserts `m_pStaticObject != NULL` (`CCreature.h` line `0x40d`, message `"CCreature::GetAppearanceType() Static CResObject"`) and reads `m_pStaticObject->m_nAppearanceType`.
 * 4. Calls `pAttachment->UpdateAppearance(nAppearanceType)` (`0x46dd90`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push ebx` / `pop ebx` inside the initial `m_aAttachments.m_nNum > 0` check and emits a 1-byte `nop` to 16-byte align the loop head (`0x4ba970`).
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CResCreature {
    unsigned char m_pad00[0xe8];
    int m_nAppearanceType;
};

struct CCreatureAttachment {
    void UpdateAppearance(int nAppearanceType);
};

class CCreature {
public:
    unsigned char m_pad00[0x1c];
    CResCreature* m_pStaticObject;
    unsigned char m_pad20[0x444];
    CExoArrayList<CCreatureAttachment*> m_aAttachments;
    unsigned char m_pad470[0x5c];
    int m_nAppearanceType;

    int GetAppearanceType() {
        if (m_nAppearanceType >= 0) {
            return m_nAppearanceType;
        }
        if (!m_pStaticObject) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x40d,
                "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
                "CCreature::GetAppearanceType() Static CResObject");
        }
        return m_pStaticObject->m_nAppearanceType;
    }

    void RefreshAttachmentAppearances();
};

void CCreature::RefreshAttachmentAppearances() {
    for (int i = 0; i < m_aAttachments.m_nNum; ++i) {
        CCreatureAttachment* pAttachment = m_aAttachments[i];
        if (pAttachment) {
            pAttachment->UpdateAppearance(GetAppearanceType());
        }
    }
}

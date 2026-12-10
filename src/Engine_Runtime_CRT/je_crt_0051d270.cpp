// Function: je_crt_0051d270
// Address:  0x0051d270 (277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:46:33.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d270
/*
 * Notes:
 * CGuiPanelController::SetControlBinding searches a GUI panel's binding array for a matching control ID and updates its two associated 32-bit values in place, or appends a new 12-byte binding record if not found.
 * 
 * Parameters and struct layout:
 * - `this` (`CGuiPanelController*`, ECX): panel controller holding `CExoArrayList<SGuiControlBinding> m_aBindings` at offset `+0x68` (`+0x68` `m_nCount`, `+0x6C` `m_nAllocated`, `+0x70` `SGuiControlBinding* m_pElements`).
 * - `SGuiControlBinding` (12 bytes): `+0x00` `uint32_t m_nFirstValue`, `+0x04` `uint32_t m_nSecondValue`, `+0x08` `uint32_t m_nControlId`.
 * - `nControlId` (stack arg 1), `nFirstValue` (stack arg 2), `nSecondValue` (stack arg 3).
 * 
 * Algorithm and side effects:
 * 1. Caches `nCount = m_aBindings.m_nCount` before iterating `i = 0 .. nCount - 1`.
 * 2. Copies each element by value (`SGuiControlBinding entry = m_aBindings[i]`), triggering the inline Aurora `CExoArrayList::operator[]` bounds check (`../commoninclude\exobase.h` line `0x72b`).
 * 3. If `entry.m_nControlId == nControlId`, updates `entry.m_nFirstValue` and `entry.m_nSecondValue`, writes `entry` back through `m_aBindings[i] = entry` (performing a second bounds check), and returns.
 * 4. Otherwise constructs a new `SGuiControlBinding` and invokes inline `CExoArrayList::Add(newEntry)`: checks `m_nCount <= m_nAllocated` (`exobase.h` line `0x77c`), calls `Allocate(m_nAllocated ? m_nAllocated * 2 : 16)` when full, stores the 12-byte entry at `m_pElements[m_nCount]`, and increments `m_nCount`.
 * 
 * Compiler codegen notes:
 * - Copying `m_aBindings[i]` by value into a local `SGuiControlBinding` produces the exact 16-byte stack frame (`nCount` + 12-byte struct) and causes the update path to write back `entry.m_nControlId` from `ebp` rather than reloading `nControlId` from the stack.
 * - Stride-12 indexing in the loop uses an induction variable incremented by `0xc` alongside `i`, while direct element writes use `lea reg, [idx + idx*2]; lea reg, [base + reg*4]`.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    void Allocate(int32_t nSize);

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(T t) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nCount] = t;
        m_nCount++;
    }
};

struct SGuiControlBinding {
    uint32_t m_nFirstValue;
    uint32_t m_nSecondValue;
    uint32_t m_nControlId;
};

class CGuiPanelController {
public:
    unsigned char m_pad00[0x68];
    CExoArrayList<SGuiControlBinding> m_aBindings;

    void SetControlBinding(uint32_t nControlId, uint32_t nFirstValue, uint32_t nSecondValue);
};

void CGuiPanelController::SetControlBinding(uint32_t nControlId, uint32_t nFirstValue, uint32_t nSecondValue) {
    int32_t nCount = m_aBindings.m_nCount;
    for (int32_t i = 0; i < nCount; ++i) {
        SGuiControlBinding entry = m_aBindings[i];
        if (entry.m_nControlId == nControlId) {
            entry.m_nFirstValue = nFirstValue;
            entry.m_nSecondValue = nSecondValue;
            m_aBindings[i] = entry;
            return;
        }
    }

    SGuiControlBinding newEntry;
    newEntry.m_nFirstValue = nFirstValue;
    newEntry.m_nSecondValue = nSecondValue;
    newEntry.m_nControlId = nControlId;
    m_aBindings.Add(newEntry);
}

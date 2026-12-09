// Function: je_res_0064cb90
// Address:  0x0064cb90 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:15:44.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064cb90
/*
 * Notes:
 * Unregisters an object pointer from nine internal `CExoArrayList` collections (`CResourceObserverRegistry::UnregisterObject`), removing its parallel metadata entries and clearing the cached active object pointer if it matches.
 * 
 * Subsystem & Key Offsets:
 * - Part of the Aurora resource/scripting observer registry (`Resource_Scripting.cpp`), `__thiscall void UnregisterObject(void* pObject, int nReserved)` (`ret 0x8`).
 * - Holds six 12-byte `TObjectArray<void*>` lists at `+0x0c`, `+0x18`, `+0x24`, `+0x30`, `+0x3c`, and `+0x6c`, calling `TObjectArray<void*>::Remove(void* const&)` (`0x006149e0`) on each.
 * - Holds three parallel 12-byte dynamic arrays at `+0x48` (`void*`), `+0x54` (`uint32_t`), and `+0x60` (`uint8_t`), plus `void* m_pActiveObject` at `+0x78`.
 * 
 * Algorithm & Side Effects:
 * 1. Removes `pObject` from the five lists at `+0x0c`..`+0x3c`.
 * 2. Linearly scans `m_aTrackedObjects` (`+0x48`) for `pObject`; if found at `nIndex >= 0`, deletes `nIndex` by shifting trailing elements left by one across all three parallel arrays (`+0x48`, `+0x54`, and `+0x60`) and decrementing each `m_nCount`.
 * 3. Removes `pObject` from `m_aList8` (`+0x6c`) and sets `m_pActiveObject = NULL` if `m_pActiveObject == pObject`.
 * 
 * Compiler Codegen Notes:
 * - Defining `TObjectArray<T>::Remove` in the same TU lets MSVC 7.1 prove `pObject` is not mutated through `const T&` while keeping all six `Remove` calls out-of-line, preserving `pObject` in `ebp` across `m_aList8.Remove(pObject)`.
 * - Mutating `nIndex` directly in `DelIndex` (`for (; nIndex < m_nCount; ++nIndex)`) avoids redundant loop-entry loads of `m_nCount` and matches all 82 instructions under `/G7`.
 */

#include "je_common.h"

template <typename T>
struct TObjectArray {
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    int IndexOf(const T& elem) const {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int nIndex) {
        m_nCount--;
        for (; nIndex < m_nCount; ++nIndex) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
        }
    }

    void Remove(const T& elem) {
        int idx = IndexOf(elem);
        if (idx >= 0) {
            DelIndex(idx);
        }
    }
};

struct CResourceObserverRegistry {
    uint8_t m_pad00[0x0c];
    TObjectArray<void*> m_aList0;
    TObjectArray<void*> m_aList1;
    TObjectArray<void*> m_aList2;
    TObjectArray<void*> m_aList3;
    TObjectArray<void*> m_aList4;
    TObjectArray<void*> m_aTrackedObjects;
    TObjectArray<uint32_t> m_aTrackedHandles;
    TObjectArray<uint8_t> m_aTrackedFlags;
    TObjectArray<void*> m_aList8;
    void* m_pActiveObject;

    void UnregisterObject(void* pObject, int nReserved);
};

void CResourceObserverRegistry::UnregisterObject(void* pObject, int nReserved) {
    m_aList0.Remove(pObject);
    m_aList1.Remove(pObject);
    m_aList2.Remove(pObject);
    m_aList3.Remove(pObject);
    m_aList4.Remove(pObject);

    int nIndex = m_aTrackedObjects.IndexOf(pObject);
    if (nIndex >= 0) {
        m_aTrackedObjects.DelIndex(nIndex);
        m_aTrackedHandles.DelIndex(nIndex);
        m_aTrackedFlags.DelIndex(nIndex);
    }

    m_aList8.Remove(pObject);
    if (m_pActiveObject == pObject) {
        m_pActiveObject = 0;
    }
}

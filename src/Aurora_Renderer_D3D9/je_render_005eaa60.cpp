// Function: je_render_005eaa60
// Address:  0x005eaa60 (876 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:51:29.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eaa60
/*
 * Notes:
 * FindPartByName (VA 0x005eaa60, 876 bytes, Aurora_Renderer_D3D9.cpp) performs a depth-first recursive search of an Aurora model `CAurPart` hierarchy, returning the first part whose name matches `pszName` (case-insensitive) or NULL if not found.
 * 
 * Parameters & Key Struct Layout:
 * - `pPart` (`CAurPart*`, stack +0x04): current model hierarchy node with `int16_t m_nPartIndex` (+0x06), `CAurModel* m_pModel` (+0x08), child pointer array `m_pChildren` (+0x2c), and child count `m_nNumChildren` (+0x30).
 * - `pszName` (`const char*`, stack +0x08): target part name compared via `_stricmp`.
 * - `CAurPart::GetName()` (`0x5ab360`): resolves the part name from `m_pModel->GetModelData()->m_aPartNames[m_nPartIndex]` (`+0xc0`) if the model has local model data, otherwise falls back to `m_pModel->GetSuperModel()->m_pModelData->m_aPartNames[m_nPartIndex]` (`+0x88` -> `+0xc0`).
 * 
 * Algorithm & Side Effects:
 * 1. Compares `pPart->GetName()` against `pszName` using `_stricmp`; if equal, returns `pPart` immediately.
 * 2. Initializes `CAurPart* pFound = 0` and iterates `i` from `0` to `pPart->m_nNumChildren - 1`, calling `pFound = FindPartByName(pPart->m_pChildren[i], pszName)` and breaking out of the loop as soon as `pFound` is non-null.
 * 3. Returns `pFound`.
 * 
 * Compiler Codegen Notes:
 * Free `__cdecl` function compiled in MSVC 7.1 `/O2` with `#pragma inline_recursion(on)` and `#pragma inline_depth(9)`. `CAurPart::GetName()` expands inline at depth 0 (`m_aPartNames[m_nPartIndex]` via `CExoArrayList::operator[]`) and invokes the out-of-line `GetName()` at depths 1..9 before emitting the direct recursive self-call at depth 9 (`sub esp, 0x40`, matching all 291 instructions).
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(9)

extern "C" int _stricmp(const char* a, const char* b);

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    inline T& operator[](int nIdx) {
        return m_pElements[nIdx];
    }
};

struct CAurModelData {
    uint8_t m_pad00[0xc0];
    CExoArrayList<const char*> m_aPartNames;
};

struct CAurSuperModel {
    uint8_t m_pad00[0x88];
    CAurModelData* m_pModelData;
};

struct CAurModel {
    CAurModelData* GetModelData();
    CAurSuperModel* GetSuperModel();
};

class CAurPart {
public:
    uint8_t m_pad00[0x6];
    int16_t m_nPartIndex;
    CAurModel* m_pModel;
    uint8_t m_pad0c[0x20];
    CAurPart** m_pChildren;
    int m_nNumChildren;

    const char* GetName() {
        if (m_pModel->GetModelData()) {
            return m_pModel->GetModelData()->m_aPartNames[m_nPartIndex];
        }
        return m_pModel->GetSuperModel()->m_pModelData->m_aPartNames[m_nPartIndex];
    }
};

CAurPart* FindPartByName(CAurPart* pPart, const char* pszName) {
    if (_stricmp(pPart->GetName(), pszName) == 0) {
        return pPart;
    }
    CAurPart* pFound = 0;
    for (int i = 0; i < pPart->m_nNumChildren; ++i) {
        pFound = FindPartByName(pPart->m_pChildren[i], pszName);
        if (pFound) break;
    }
    return pFound;
}

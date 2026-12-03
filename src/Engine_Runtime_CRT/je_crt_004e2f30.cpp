// Function: je_crt_004e2f30
// Address:  0x004e2f30 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:39.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2f30
/*
 * Notes:
 * Purpose: Iterates a CExoArrayList<void*> member at this+0x38 and invokes an audio helper method (je_audio_00677740) on this for every non-null element, passing the element pointer and the logical negation (!bArg) of the single stack argument.
 * 
 * Struct Offsets:
 * - g_pExoBase+0x08: CDebug* m_pDebug (receives Assert(0x72b, file, 0) via je_res_006531f0).
 * - this+0x38: int32_t m_list.num (signed element count).
 * - this+0x3C: int32_t m_list.array_size (allocated capacity).
 * - this+0x40: void** m_list.element (pointer array).
 * 
 * ABI & Codegen Rationale: Non-static __thiscall member method (this in ECX, 1 stack arg bArg at [esp+0x10], callee cleans 4 bytes via ret 0x4). MSVC 2003 /O2 shrink-wraps push ebx and the argument load inside the m_list.num > 0 guard. Inlining CExoArrayList::operator[] introduces the signed range check (index < 0 || index >= num) before loading element[index], while !bArg compiles to xor edx, edx; test ebx, ebx; sete dl. Under /G7 tuning, the loop increment emits add edi, 0x1.
 * 
 * Edge Cases: When m_list.num <= 0, the loop and ebx save/load are skipped entirely. Null entries in m_list.element are safely skipped without calling je_audio_00677740.
 */

#include "je_common.h"

class CDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    uint32_t m_unk00;
    uint32_t m_unk04;
    CDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int32_t num;
    int32_t array_size;
    T* element;

    T& operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pExoBase->m_pDebug->Assert(0x72b, "Engine_Runtime_CRT.cpp", 0);
        }
        return element[index];
    }
};

class CTarget {
public:
    uint8_t m_pad[0x38];
    CExoArrayList<void*> m_list;

    void Helper(void* pItem, int bFlag);
    void sub_004e2f30(int bArg);
};

void CTarget::sub_004e2f30(int bArg) {
    for (int32_t i = 0; i < m_list.num; ++i) {
        void* pItem = m_list[i];
        if (pItem) {
            Helper(pItem, !bArg);
        }
    }
}

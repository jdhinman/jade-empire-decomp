// Function: je_crt_0051ab80
// Address:  0x0051ab80 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:37.536Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ab80
/*
 * Notes:
 * Purpose: CTarget::sub_0051ab80 updates a 32-bit state/property field on the container object and broadcasts that same value to every element in its embedded pointer array via je_crt_0051b2b0.
 * 
 * Struct Offsets: On `this` (`CTarget`, passed in `ecx` -> `edi`): `+0x00` is a 4-byte header/vptr (`field_0`), `+0x04` is `m_list.num` (active element count), `+0x08` is `m_list.array_size` (capacity), `+0x0c` is `m_list.element` (`CElem**` buffer), and `+0x10` is `m_nValue` (`int`). On `g_pExoBase`: `+0x08` holds `CDebug* m_pDebug`.
 * 
 * ABI & Codegen Rationale: Uses MSVC `__thiscall` (`this` in `ecx`, single 4-byte stack argument `val` loaded into `ebp` from `[esp+0xc]`, callee-cleanup `ret 0x4`). Caching `m_list.num` in `count` (`ebx`) prior to `m_nValue = val` allows MSVC 2003 `/O2` to schedule `mov [edi+0x10], ebp` between `test ebx, ebx` and `jle` while keeping the loop limit in `ebx` across `je_crt_0051b2b0` calls; meanwhile the inlined `CExoArrayList<CElem*>::operator[]` bounds check reloads `[edi+0x4]` due to call aliasing.
 * 
 * Edge Cases: If `m_list.num <= 0`, `m_nValue` is still assigned `val` before returning immediately. If `je_crt_0051b2b0` shrinks `m_list.num` mid-loop, `operator[]` detects `i >= m_list.num` and invokes `g_pExoBase->m_pDebug->je_res_006531f0(0x72b, ..., 0)` (line 1835 assertion) before indexing `m_list.element[i]`.
 */

#include "je_common.h"

struct CDebug {
    void je_res_006531f0(int line, const char* file, int flag);
};

struct CExoBase {
    int pad0;
    int pad4;
    CDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CElem {
    void je_crt_0051b2b0(int val);
};

template <class T>
struct CExoArrayList {
    int num;
    int array_size;
    T* element;

    T& operator[](int i) {
        if (i < 0 || i >= num) {
            g_pExoBase->m_pDebug->je_res_006531f0(0x72b, "ExoArrayList", 0);
        }
        return element[i];
    }
};

struct CTarget {
    int field_0;
    CExoArrayList<CElem*> m_list;
    int m_nValue;

    void sub_0051ab80(int val);
};

void CTarget::sub_0051ab80(int val) {
    int count = m_list.num;
    m_nValue = val;
    for (int i = 0; i < count; ++i) {
        m_list[i]->je_crt_0051b2b0(val);
    }
}

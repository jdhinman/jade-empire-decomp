// Function: je_crt_006948c0
// Address:  0x006948c0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:05:34.195Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006948c0
/*
 * Notes:
 * BioWare Aurora Engine runtime record accessor (Engine_Runtime_CRT.cpp, VA 0x006948c0, 37 bytes): `int CVariantRecord::TryReadType3(int* pnOutType, int* pnOutPayload)`, a `__thiscall` type-checked extractor that reads a tagged record only when its type tag equals `3`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CVariantRecord`.
 * - `int m_nType` (`this+0x00`): 32-bit integer type discriminant.
 * - `int m_nPayload` (`this+0x04`): 32-bit integer/pointer payload field.
 * - `int* pnOutType` (`[esp+0x04]`): output pointer receiving the type tag (`3`) on success.
 * - `int* pnOutPayload` (`[esp+0x08]`): output pointer receiving `m_nPayload` on success.
 * 
 * Algorithm & Side Effects:
 * - Checks `m_nType == 3`; if not equal, leaves both output pointers untouched and returns `0` immediately.
 * - When `m_nType == 3`, writes `3` to `*pnOutType` and copies `m_nPayload` to `*pnOutPayload`, then returns `1`.
 * - Assumes `pnOutType` and `pnOutPayload` are valid non-null pointers whenever `m_nType == 3`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Compares `[ecx]` directly against `3` (`cmp DWORD PTR [ecx], 3; je`), placing the early-return failure path (`xor eax, eax; ret 0x8`) inline as the fallthrough.
 * - On match, loads `pnOutType` into `eax` and `pnOutPayload` into `edx`, writes immediate `3` to `[eax]`, copies `[ecx+4]` via `ecx` into `[edx]`, sets `eax = 1`, and returns with `ret 0x8`.
 */

class CVariantRecord {
public:
    int m_nType;
    int m_nPayload;

    int TryReadType3(int* pnOutType, int* pnOutPayload);
};

int CVariantRecord::TryReadType3(int* pnOutType, int* pnOutPayload) {
    if (m_nType != 3) {
        return 0;
    }
    *pnOutType = 3;
    *pnOutPayload = m_nPayload;
    return 1;
}

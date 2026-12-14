// Function: je_crt_0040ca20
// Address:  0x0040ca20 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:59:01.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040ca20
/*
 * Notes:
 * Converts a string resource name into a 16-byte `CResRef` temporary on the stack and submits it to an embedded resource-reference queue/list at `this + 0x10a0` (`CAreaResourceLoader::QueueResourceByName` in `Engine_Runtime_CRT.cpp`), called from `0x56a570` and `0x573240`.
 * 
 * Parameters & Layout:
 * - `this` (`CAreaResourceLoader*`, in `ecx`): loader/manager object embedding `m_resRefQueue` (`CResRefQueue`) at offset `+0x10a0`.
 * - `szName` (`const char*`, `[esp+0x4]`): NUL-terminated resource name passed to the `CResRef` constructor.
 * - Local stack frame (`0x10` bytes): temporary 16-byte `CResRef` object.
 * 
 * Algorithm & Side Effects:
 * - Allocates a 16-byte `CResRef` temporary on the stack and constructs it via `CResRef::CResRef(const char*)` (`0x656be0`, which delegates to `0x6550e0` to normalize and copy the 16-byte resref).
 * - Passes the constructed `CResRef` by reference to `m_resRefQueue.PushResRef(resRef)` (`0x40c9b0`) on the embedded member at `this + 0x10a0`.
 * 
 * Edge Cases & Invariants:
 * - Assumes `this` is valid; normalization/truncation of `szName` to 16 bytes is handled inside `0x656be0`.
 * 
 * Codegen Notes:
 * - Representing the 16-byte `CResRef` storage as `uint32_t m_aData[4]` avoids VC7.1 `/GS` stack cookie insertion (since the binary omits `__security_cookie`), yielding the exact 14-instruction `sub esp, 0x10` frame and `lea ecx, [esi+0x10a0]` call sequence.
 */

#include "je_common.h"

class CAurResRef {
public:
    uint32_t m_aData[4];

    CAurResRef(const char* szName);
};

class CResRefQueue {
public:
    void PushResRef(const CAurResRef& rResRef);
};

class CAreaResourceLoader {
public:
    unsigned char m_pad00[0x10a0];
    CResRefQueue m_resRefQueue;

    void QueueResourceByName(const char* szName);
};

void CAreaResourceLoader::QueueResourceByName(const char* szName)
{
    CAurResRef resRef(szName);
    m_resRefQueue.PushResRef(resRef);
}

// Function: je_res_00664ea0
// Address:  0x00664ea0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:39:06.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664ea0
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for the embedded script runtime/compiler context subobject (`CScriptRuntimeContext`) within `Resource_Scripting.cpp`. It is invoked directly by the enclosing scripting subsystem constructor at `this + 0x08` before the parent object initializes its own `CExoArrayList` containers and trailing state.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to the `CScriptRuntimeContext` instance (at least `0x22C` bytes).
 * - `0x000`: `m_pCurrentNode` (`void*`) — active node/frame pointer, cleared to `0`.
 * - `0x004`: `m_nNodeCount` (`int32_t`) — active node/entry count, cleared to `0`.
 * - `0x008..0x20B`: inline buffer / uninitialized fixed workspace (`0x204` bytes) left untouched by the constructor.
 * - `0x20C`: `m_pElements` (`void*`) — dynamic array data pointer, cleared to `0`.
 * - `0x210`: `m_nElementCount` (`int32_t`) — dynamic array element count, cleared to `0`.
 * - `0x214`: `m_nElementCapacity` (`int32_t`) — dynamic array allocated capacity, cleared to `0`.
 * - `0x218..0x227`: reserved/uninitialized intermediate fields (`0x10` bytes).
 * - `0x228`: `m_nActiveDepth` (`int32_t`) — active recursion/stack depth counter, cleared to `0`.
 * 
 * Algorithm & Side Effects:
 * Zero-initializes the six 32-bit state fields (`0x20C`, `0x210`, `0x214`, `0x228`, `0x004`, `0x000`) and returns `this` in `EAX` per C++ constructor ABI. No heap allocations, virtual table writes, or external calls occur, so the constructor is leaf and non-throwing.
 * 
 * Edge Cases & Invariants:
 * The inline buffer (`0x008..0x20B`) and gap (`0x218..0x227`) are intentionally left uninitialized for performance; callers must rely on the zeroed counts (`0x004`, `0x210`, `0x228`) before reading buffered entries.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `this` is moved from `ECX` to `EAX` so `ECX` can be zeroed once (`xor ecx, ecx`) and reused across all six `mov DWORD PTR [eax+offset], ecx` stores, finishing with `ret` and `EAX == this` with zero stack frame overhead.
 */

#include "je_common.h"

class CScriptRuntimeContext {
public:
    CScriptRuntimeContext();

    void* m_pCurrentNode;          // 0x000
    int32_t m_nNodeCount;          // 0x004
    unsigned char m_aInlineBuf[0x204]; // 0x008..0x20B
    void* m_pElements;             // 0x20C
    int32_t m_nElementCount;       // 0x210
    int32_t m_nElementCapacity;    // 0x214
    unsigned char m_aReserved[0x10]; // 0x218..0x227
    int32_t m_nActiveDepth;        // 0x228
};

CScriptRuntimeContext::CScriptRuntimeContext() {
    m_pElements = 0;
    m_nElementCount = 0;
    m_nElementCapacity = 0;
    m_nActiveDepth = 0;
    m_nNodeCount = 0;
    m_pCurrentNode = 0;
}

// Function: je_crt_00459930
// Address:  0x00459930 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:42:16.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459930
/*
 * Notes:
 * CExoMemScope::CExoMemScope(int nHeapType) is a scoped RAII guard constructor used throughout the Aurora runtime to push a temporary allocation or subsystem scope onto a global stack and immediately activate it.
 * 
 * Parameters and state:
 * - Implicit `this` (ECX): points to the stack-allocated CExoMemScope instance, storing `m_nScopeId` at offset `+0x0` (4 bytes).
 * - `nHeapType` (`[esp+0xc]`): integer scope/heap category selector (values 0..6 dispatched in ApplyCurrentScope).
 * - Global state: `g_nNextMemScopeId` (`0x76c630`, unsigned 32-bit monotonic token counter) and `g_aMemScopeStack` (`0x76c634`, a `CExoArrayList` of 8-byte `CMemScopeEntry` pairs `{ int m_nHeapType; unsigned int m_nScopeId; }`).
 * 
 * Algorithm and side effects:
 * 1. Constructs a local 8-byte `CMemScopeEntry` on the stack with `m_nHeapType = nHeapType` and `m_nScopeId = g_nNextMemScopeId`, and saves the same token into `this->m_nScopeId`.
 * 2. Appends the entry to `g_aMemScopeStack` via `CExoArrayList::Add` (`0x406500`), which grows the backing buffer when full.
 * 3. Calls `ApplyCurrentScope()` (`0x459840`), which inspects the top entry of `g_aMemScopeStack` and dispatches the active category to the global manager at `0x76c924`.
 * 4. Increments `g_nNextMemScopeId` by 1 and returns `this` in `EAX` per `__thiscall` constructor convention.
 * 
 * Codegen notes:
 * Compiled under MSVC .NET 2003 with `/O2 /G7`, the 8-byte stack local occupies `[esp+0x0..0x7]` (shifted by `+0x4` after `push esi`), `g_nNextMemScopeId` is loaded once into `EAX` to populate both `entry.m_nScopeId` and `this->m_nScopeId`, and the trailing increment emits `add DWORD PTR ds:<addr>, 0x1` rather than `inc`.
 */

struct CMemScopeEntry
{
    int m_nHeapType;
    unsigned int m_nScopeId;
};

struct CMemScopeEntryArray
{
    int m_nCount;
    int m_nAllocated;
    CMemScopeEntry* m_pElements;

    void Add(const CMemScopeEntry& entry);
};

extern unsigned int g_nNextMemScopeId;
extern CMemScopeEntryArray g_aMemScopeStack;

class CExoMemScope
{
public:
    unsigned int m_nScopeId;

    CExoMemScope(int nHeapType);
    void ApplyCurrentScope();
};

CExoMemScope::CExoMemScope(int nHeapType)
{
    CMemScopeEntry entry;
    entry.m_nHeapType = nHeapType;
    entry.m_nScopeId = g_nNextMemScopeId;
    m_nScopeId = g_nNextMemScopeId;
    g_aMemScopeStack.Add(entry);
    ApplyCurrentScope();
    ++g_nNextMemScopeId;
}

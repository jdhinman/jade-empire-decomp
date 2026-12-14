// Function: je_res_0064f980
// Address:  0x0064f980 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:19:44.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064f980
/*
 * Notes:
 * Default constructor `CResGFF::CResGFF()` for the Aurora/Odyssey GFF/structured resource class in the resource & scripting subsystem (`Resource_Scripting.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the `CResGFF` object being constructed (`__thiscall`, 0 stack arguments, returns `this` in `EAX`).
 *   - Base class `CRes` (`+0x00..+0x23`, size `0x24` bytes): initialized first via `CRes::CRes()` (VA `0x006554A0`).
 *   - Offset `+0x00`: vtable pointer overwritten with `CResGFF`'s vtable (`0x0070F658`).
 *   - Offset `+0x24`: `int m_bLoaded` — initialized to `1`.
 *   - Offsets `+0x28..+0x44`: eight contiguous 32-bit fields (`m_pFileHeader`, `m_pStructArray`, `m_pFieldArray`, `m_pLabelArray`, `m_pFieldDataBlock`, `m_pFieldIndices`, `m_pListIndices`, `m_nRefCount`) all zero-initialized.
 * 
 * Algorithm and invariants:
 * Invokes the `CRes` base constructor, clears all eight derived pointer/count fields at `+0x28..+0x44` to `0`, installs the `CResGFF` vtable pointer at `+0x00`, sets the state flag at `+0x24` to `1`, and returns `this` in `EAX`.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), the constructor preserves `this` in `ESI` across `CRes::CRes()`, zeroes `EAX` once (`xor eax, eax`) to clear `+0x28..+0x44` in ascending offset order, then schedules the vtable store (`mov DWORD PTR [esi], <addr>`) and `mov DWORD PTR [esi+0x24], 1` immediately before `mov eax, esi; pop esi; ret`. No SEH frame is emitted because no throwing subobject construction follows `CRes::CRes()`.
 */

class CRes {
public:
    CRes();
    virtual void OnResourceFreed();

    unsigned char m_pad04[0x20];
};

class CResGFF : public CRes {
public:
    CResGFF();
    virtual void OnResourceFreed();

    int m_bLoaded;
    void* m_pFileHeader;
    void* m_pStructArray;
    void* m_pFieldArray;
    void* m_pLabelArray;
    void* m_pFieldDataBlock;
    void* m_pFieldIndices;
    void* m_pListIndices;
    int m_nRefCount;
};

CResGFF::CResGFF() {
    m_pFileHeader = 0;
    m_pStructArray = 0;
    m_pFieldArray = 0;
    m_pLabelArray = 0;
    m_pFieldDataBlock = 0;
    m_pFieldIndices = 0;
    m_pListIndices = 0;
    m_nRefCount = 0;
    m_bLoaded = 1;
}

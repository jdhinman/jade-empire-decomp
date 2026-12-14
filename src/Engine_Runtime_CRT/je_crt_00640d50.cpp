// Function: je_crt_00640d50
// Address:  0x00640d50 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:14.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640d50
/*
 * Notes:
 * BioWare Aurora Engine resource stream proxy `CResStreamProxy::ReadBlock(int nOffset, void* pBuffer, int nSize)` (20 bytes, `__thiscall`, `ret 0xC` / tail-call `jmp`).
 * 
 * Role & Subsystem:
 * Guards a 3-argument resource read/query operation behind an active/open handle check at `+0x1C` before tail-calling the underlying archive object at `+0x08` (`0x0065FC80`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CResStreamProxy*` instance.
 *   - `+0x08`: `CResArchive* m_pArchive` — target delegate object.
 *   - `+0x1C`: `int m_bIsOpen` — non-zero when the stream/resource is valid and open.
 * - `nOffset`, `pBuffer`, `nSize`: Three 32-bit arguments passed through untouched on the stack (`0xC` bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bIsOpen` (`[ecx+0x1C]`); if zero, returns `0` immediately via `xor eax, eax; ret 0xc`.
 * 2. Otherwise reloads `ecx` with `m_pArchive` (`[ecx+0x08]`) and tail-jumps directly to `CResArchive::ReadBlock` (`0x0065FC80`), reusing the caller's stack frame and arguments.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` performs sibling tail-call optimization (`jmp 0x65fc80`) because both functions share the `__thiscall` 12-byte stack signature.
 */

class CResArchive { public: int ReadBlock(int nOffset, void* pBuffer, int nSize); };
class CResStreamProxy
{
public:
    unsigned char m_pad00[0x8];
    CResArchive* m_pArchive;
    unsigned char m_pad0C[0x10];
    int m_bIsOpen;
    int ReadBlock(int nOffset, void* pBuffer, int nSize);
};
int CResStreamProxy::ReadBlock(int nOffset, void* pBuffer, int nSize)
{
    if (!m_bIsOpen)
    {
        return 0;
    }
    return m_pArchive->ReadBlock(nOffset, pBuffer, nSize);
}

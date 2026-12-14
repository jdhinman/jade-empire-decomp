// Function: je_crt_004fa7c0
// Address:  0x004fa7c0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:21.001Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa7c0
/*
 * Notes:
 * By-value container getter in `Engine_Runtime_CRT.cpp` (`CExoDialogNodeData::GetEntryList`) that copy-constructs a 12-byte `CExoArrayListInt` member at offset +0x40 into the caller-allocated return slot.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall with hidden struct-return (sret) pointer: `this` is passed in ECX, and the caller-allocated destination address is passed on the stack at `[esp+0x4]` on entry, cleaned up by callee (`ret 0x4`).
 * - Returns the sret destination pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Reserves 4 bytes on the stack (`push ecx`) for MSVC's hidden return-value construction-state flag and saves ESI.
 * 2. Loads the sret destination pointer from `[esp+0xc]` into ESI.
 * 3. Advances ECX by +0x40 to compute `&this->m_aEntryList`, pushes it as the `const CExoArrayListInt&` argument, sets `this` in ECX to ESI, initializes the hidden flag at `[esp+0x8]` to 0, and invokes the copy constructor.
 * 4. Moves ESI into EAX, restores ESI and the 4-byte local slot, and returns (`ret 0x4`).
 * 
 * Edge cases and codegen notes:
 * - Paired with the sibling getter at offset +0x4c (12 bytes later), confirming the 12-byte `CExoArrayList` layout (`m_pElements`, `m_nNumElements`, `m_nArraySize`).
 * - Exact 32-byte, 12-instruction MSVC 7.1 `/O2` codegen (`stack_delta=0`).
 */

class CExoArrayListInt {
public:
    CExoArrayListInt(const CExoArrayListInt& cOther);
    ~CExoArrayListInt();
    int* m_pElements;
    int m_nNumElements;
    int m_nArraySize;
};

class CExoDialogNodeData {
public:
    unsigned char m_pad00[0x40];
    CExoArrayListInt m_aEntryList;

    CExoArrayListInt GetEntryList() const;
};

CExoArrayListInt CExoDialogNodeData::GetEntryList() const {
    return m_aEntryList;
}

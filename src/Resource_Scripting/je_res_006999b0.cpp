// Function: je_res_006999b0
// Address:  0x006999b0 (1237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:43:22.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006999b0
/*
 * Notes:
 * CScriptWatchTable::AllocateWatchSlot (0x006999b0, 1,237 B) returns the index of the first available watch-table slot in the NWScript debugger/resource scripting subsystem, dynamically growing its eight parallel backing arrays by 32 entries when full (__thiscall, 0 stack args, returns int slot index).
 * 
 * Parameters & Key Offsets:
 * - `this` (CScriptWatchTable): m_nCapacity (+0x7c), four parallel int* arrays m_pAvailable (+0x80, 1 = free), m_pWatchTypes (+0x84), m_pWatchFlags (+0x88), and m_pWatchIds (+0x8c), plus four parallel 12-byte CExoString* arrays m_pWatchNames (+0x90), m_pWatchValues (+0x94), m_pWatchScopes (+0x98), and m_pWatchTags (+0x9c).
 * - Local frame (0x3c bytes + SEH): stores nOldCapacity, new array pointers, loop stride deltas, and four sequential SEH unwind states (0..3) protecting the four `new CExoString[nNewSize]` allocations.
 * 
 * Algorithm & Side Effects:
 * - Records nOldCapacity = m_nCapacity and linearly scans i = 0 .. m_nCapacity - 1; if m_pAvailable[i] == 1, immediately returns i without reallocating.
 * - Otherwise allocates nNewSize = nOldCapacity + 32 elements for all four int* arrays and all four CExoString* arrays.
 * - Copies existing entries [0 .. m_nCapacity - 1] from the old arrays into the new arrays (using CExoString::operator=(const CExoString&) at 0x653700).
 * - Initializes the 32 newly appended entries [m_nCapacity .. nOldCapacity + 31] to available=1, type=0, flag=0, id=-1, and empty strings "" (using CExoString::operator=(const char*) at 0x6537b0).
 * - Frees all eight old arrays (`delete[]` with null checks; CExoString arrays invoke `__ehvec_dtor` + `~CExoString` + `operator delete(p - 4)`).
 * - Installs the new capacity (nOldCapacity + 32) and eight pointers on `this`, and returns nOldCapacity as the first newly created free slot.
 * 
 * Compiler Codegen Notes:
 * - Caching `int nNewSize = nOldCapacity + 32;` for the eight `new[]` allocations while keeping `nOldCapacity + 32` in the init loop and capacity update lets MSVC 7.1 CSE `nNewSize * 12 + 4` into `ebx` across all four CExoString array allocations and defer `push ebx; push ebp` until after the fast-path scan loop, matching all 358 instructions identically.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& rOther);
    CExoString& operator=(const char* szStr);
};

struct CScriptWatchTable {
    unsigned char m_pad00[0x7c];
    int m_nCapacity;             // +0x7c
    int* m_pAvailable;           // +0x80
    int* m_pWatchTypes;          // +0x84
    int* m_pWatchFlags;          // +0x88
    int* m_pWatchIds;            // +0x8c
    CExoString* m_pWatchNames;   // +0x90
    CExoString* m_pWatchValues;  // +0x94
    CExoString* m_pWatchScopes;  // +0x98
    CExoString* m_pWatchTags;    // +0x9c

    int AllocateWatchSlot();
};

int CScriptWatchTable::AllocateWatchSlot()
{
    int nOldCapacity = m_nCapacity;
    for (int i = 0; i < m_nCapacity; i++) {
        if (m_pAvailable[i] == 1) {
            return i;
        }
    }

    int nNewSize = nOldCapacity + 32;
    int* pNewAvail = new int[nNewSize];
    int* pNewTypes = new int[nNewSize];
    int* pNewFlags = new int[nNewSize];
    int* pNewIds = new int[nNewSize];
    CExoString* pNewNames = new CExoString[nNewSize];
    CExoString* pNewValues = new CExoString[nNewSize];
    CExoString* pNewScopes = new CExoString[nNewSize];
    CExoString* pNewTags = new CExoString[nNewSize];

    for (int i = 0; i < m_nCapacity; i++) {
        pNewAvail[i] = m_pAvailable[i];
        pNewTypes[i] = m_pWatchTypes[i];
        pNewFlags[i] = m_pWatchFlags[i];
        pNewIds[i] = m_pWatchIds[i];
        pNewNames[i] = m_pWatchNames[i];
        pNewValues[i] = m_pWatchValues[i];
        pNewScopes[i] = m_pWatchScopes[i];
        pNewTags[i] = m_pWatchTags[i];
    }

    for (int i = m_nCapacity; i < nOldCapacity + 32; i++) {
        pNewAvail[i] = 1;
        pNewTypes[i] = 0;
        pNewFlags[i] = 0;
        pNewIds[i] = -1;
        pNewNames[i] = "";
        pNewValues[i] = "";
        pNewScopes[i] = "";
        pNewTags[i] = "";
    }

    if (m_pAvailable) {
        delete[] m_pAvailable;
    }
    if (m_pWatchTypes) {
        delete[] m_pWatchTypes;
    }
    if (m_pWatchFlags) {
        delete[] m_pWatchFlags;
    }
    if (m_pWatchIds) {
        delete[] m_pWatchIds;
    }
    if (m_pWatchNames) {
        delete[] m_pWatchNames;
    }
    if (m_pWatchValues) {
        delete[] m_pWatchValues;
    }
    if (m_pWatchScopes) {
        delete[] m_pWatchScopes;
    }
    if (m_pWatchTags) {
        delete[] m_pWatchTags;
    }

    m_nCapacity = nOldCapacity + 32;
    m_pAvailable = pNewAvail;
    m_pWatchTypes = pNewTypes;
    m_pWatchFlags = pNewFlags;
    m_pWatchIds = pNewIds;
    m_pWatchNames = pNewNames;
    m_pWatchValues = pNewValues;
    m_pWatchScopes = pNewScopes;
    m_pWatchTags = pNewTags;

    return nOldCapacity;
}

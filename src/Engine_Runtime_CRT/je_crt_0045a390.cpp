// Function: je_crt_0045a390
// Address:  0x0045a390 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:49:01.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a390
/*
 * Notes:
 * CDialogNode::CDialogNode (VA 0x0045a390, 144 B, Engine_Runtime_CRT.cpp) is the default constructor for a 96-byte (`0x60`) dialog/script node structure containing two localized string slots, a resource reference, bitfield flags, three timing/ID dwords, and two `CExoArrayList` containers.
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args, returns `this` in EAX).
 * - `+0x00` (`0x14` B) & `+0x14` (`0x14` B): two `CLocStringEntry` subobjects (`CExoLocString` constructed by `0x653480`, `m_nStrRef = -1` at `+0x0c`, `m_nState = 1` at `+0x10`).
 * - `+0x28` (`0x10` B): `CResRef` constructed by `0x654d20`.
 * - `+0x38`: five 1-bit bitfield flags cleared via `and BYTE PTR [esi+0x38], 0xe0`.
 * - `+0x3c`, `+0x40`, `+0x44`: three 32-bit fields zeroed in order `+0x3c`, `+0x44`, `+0x40`.
 * - `+0x48` (`0x0c` B) & `+0x54` (`0x0c` B): two `CExoArrayList` subobjects (`m_nCount`, `m_nAllocated`, `m_pElements`), each zeroed by `CScriptList(int nInitialSize = 0)`.
 * 
 * EH & Codegen Notes:
 * The SEH `FuncInfo` (`0x740490`) has `maxState = 3` (unwinding `+0x00`, `+0x14`, and `+0x48`). Modeling the authentic `CExoArrayList(int nInitialSize = 0)` constructor with `if (nInitialSize > 0) Allocate(nInitialSize)` creates EH state 2 before constant-folding eliminates the branch, causing MSVC 7.1 `/O2` to schedule `mov ecx, [esp+0x10]` at L27 between `+0x50` and `+0x54`.
 */

class CExoLocString {
public:
    unsigned int m_nData0;
    unsigned int m_nData1;
    unsigned int m_nData2;
    CExoLocString();
    ~CExoLocString();
};

class CLocStringEntry {
public:
    CExoLocString m_sText;
    int m_nStrRef;
    int m_nState;

    CLocStringEntry() : m_nStrRef(-1), m_nState(1) {}
};

class CResRef {
public:
    unsigned int m_aChars[4];
    CResRef();
};

class CScriptList {
public:
    unsigned int m_nCount;
    unsigned int m_nAllocated;
    void* m_pElements;

    void Allocate(int nSize);

    CScriptList(int nInitialSize = 0) {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        if (nInitialSize > 0) {
            Allocate(nInitialSize);
        }
    }
    ~CScriptList() {
        if (m_pElements != 0) {
            delete[] (unsigned int*)m_pElements;
        }
    }
};

class CDialogNode {
public:
    CLocStringEntry m_sSpeaker;
    CLocStringEntry m_sText;
    CResRef m_resScript;
    unsigned char m_bFlag0 : 1;
    unsigned char m_bFlag1 : 1;
    unsigned char m_bFlag2 : 1;
    unsigned char m_bFlag3 : 1;
    unsigned char m_bFlag4 : 1;
    unsigned char m_pad39[3];
    unsigned int m_nDelay;
    unsigned int m_nAnimId;
    unsigned int m_nSoundId;
    CScriptList m_aEntries;
    CScriptList m_aReplies;

    CDialogNode();
};

CDialogNode::CDialogNode() {
    m_bFlag0 = 0;
    m_bFlag1 = 0;
    m_bFlag2 = 0;
    m_bFlag3 = 0;
    m_bFlag4 = 0;
    m_nDelay = 0;
    m_nSoundId = 0;
    m_nAnimId = 0;
}

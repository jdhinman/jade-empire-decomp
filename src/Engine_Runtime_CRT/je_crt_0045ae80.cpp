// Function: je_crt_0045ae80
// Address:  0x0045ae80 (395 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:36:52.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045ae80
/*
 * Notes:
 * CQuest::~CQuest() (VA 0x0045ae80, 395 bytes, Engine_Runtime_CRT.cpp / Journal & Quest subsystem) destroys a journal quest entry, releasing all heap-allocated CTaskGroup and CTask objects owned by its two CExoArrayList pointer arrays before unwinding its embedded array buffers and localized strings. Calling convention: __thiscall (`this` in ECX -> EDI, saved at [esp+0x10]; 0 stack args; local frame 0x8 plus 12-byte MSVC SEH registration record, total epilogue `add esp, 0x14; ret`). Caller: CJournal::~CJournal() (je_game_0045bcd0). Struct layouts: CExoLocString (0x14 bytes) wraps a 12-byte CExoString at +0x00 (~CExoString at 0x005a1a50), int m_nStrRef at +0x0c, and uint m_nFlags at +0x10. CQuest stores CExoLocString m_sTitle (+0x00), CExoLocString m_sDescription (+0x14), metadata (+0x28..+0x47), CExoArrayList<CTask*> m_aTasks (+0x48: num +0x48, array_size +0x4c, element +0x50), and CExoArrayList<CTaskGroup*> m_aTaskGroups (+0x54: num +0x54, array_size +0x58, element +0x5c). CTaskGroup embeds a CExoArrayList<int> at +0x18 (element buffer at +0x20); CTask contains four CExoLocString members at +0x00, +0x14, +0x28, and +0x3c. Callees: CExoDebug::Assert (0x006531f0, exobase.h line 1835 / 0x72b), operator delete (0x006b2306), and CExoString::~CExoString (0x005a1a50). Edge cases & invariants: each loop skips null pointers and guards bounds via operator[], then calls Clear() to free and zero the backing buffer; compiler-generated member unwinding then runs SEH states 3 -> 2 -> 1 -> 0 -> -1 over m_aTaskGroups, m_aTasks, m_sDescription, and m_sTitle (and nested states 6 -> 5 -> 4 -> 3 when deleting each non-null CTask). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: modeling CExoLocString as a composite struct wrapping CExoString (matching sibling CTask::SetComplete at 0x0045ad90) and CTaskGroup with an embedded CExoArrayList, combined with CExoArrayList::GetSize() in both loops, resolves the esi/edi register-allocator tie-break and produces `mov eax, [edi+0x54]; xor ebx, ebx; xor esi, esi; cmp eax, ebx` in loop 1 while keeping `cmp [edi+0x48], ebx` in loop 2 for an exact 128/128 instruction match.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;
    ~CExoString();
};

struct CExoLocString {
    CExoString m_sText;
    int m_nStrRef;
    unsigned int m_nFlags;
};

template <class T>
class CExoArrayList {
public:
    int num;
    int array_size;
    T* element;

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    int GetSize() const { return num; }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= num) {
            g_pExoBase->m_pDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return element[nIndex];
    }

    void Clear() {
        if (element) {
            delete[] element;
            element = 0;
            array_size = 0;
        }
        num = 0;
    }
};

class CTaskGroup {
public:
    unsigned char m_pad00[0x18];
    CExoArrayList<int> m_aTaskIds;
};

class CTask {
public:
    CExoLocString m_sName;
    CExoLocString m_sDescription;
    CExoLocString m_sPrompt;
    CExoLocString m_sCompletion;
};

class CQuest {
public:
    CExoLocString m_sTitle;
    CExoLocString m_sDescription;
    unsigned char m_pad28[0x20];
    CExoArrayList<CTask*> m_aTasks;
    CExoArrayList<CTaskGroup*> m_aTaskGroups;

    ~CQuest();
};

CQuest::~CQuest() {
    for (int i = 0; i < m_aTaskGroups.GetSize(); ++i) {
        delete m_aTaskGroups[i];
    }
    m_aTaskGroups.Clear();

    for (int i = 0; i < m_aTasks.GetSize(); ++i) {
        delete m_aTasks[i];
    }
    m_aTasks.Clear();
}

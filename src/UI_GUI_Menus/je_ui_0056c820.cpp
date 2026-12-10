// Function: je_ui_0056c820
// Address:  0x0056c820 (1017 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:20:13.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056c820
/*
 * Notes:
 * CPanelMinigame::LoadGroups() (from .\cpanelminigame.cpp) loads and parses the mini-game group definitions from mggroups.2da into CPanelMinigame's group array.
 * 
 * Object fields and data structures:
 * - CPanelMinigame::m_pGroups at +0x1e00: dynamically allocated array of 20-byte (0x14) CMiniGameGroup POD structs ({ int m_nRowId, m_nTitleStrRef, m_nDescStrRef, m_nGroup, m_nGuiSlot }).
 * - CPanelMinigame::m_nNumGroups at +0x1e04: count of loaded group entries.
 * - C2DA (size 0x84) contains an embedded table sub-object at +0x1c whose virtual method at vtable+0x8 returns the 2DA row count.
 * 
 * Algorithm and side effects:
 * 1. Zeroes m_nNumGroups and m_pGroups, then allocates a C2DA("mggroups", 0) object on the heap. If allocation fails, logs an error at line 0x250 via g_pExoBase->m_pExoDebug and returns.
 * 2. Calls Load2DArray(); on failure, logs an error at line 0x24a, deletes p2da, and returns.
 * 3. Computes m_nNumGroups = GetNumRows() - 1 and allocates m_pGroups = new CMiniGameGroup[m_nNumGroups]. If allocation fails, invokes delete[] m_pGroups (null), resets m_nNumGroups to 0, deletes p2da, and returns.
 * 4. Iterates i = 0..m_nNumGroups-1 reading TitleStrRef, DescStrRef, Group, and GUISlot via C2DA::GetINTEntry. Row index 13 is hardcoded to read from 2DA row 14 instead (m_pGroups[13].m_nRowId = 14) while storing into slot 13, skipping row 13 of mggroups.2da.
 * 5. Sorts m_pGroups with CRT qsort using CompareMiniGameGroups (0x56c3b0) and deletes p2da via its virtual deleting destructor.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Passing "mggroups" implicitly to C2DA(CResRef, int) constructs the 16-byte CResRef directly in the outgoing argument area, avoiding a local temporary and matching the exact 0x68-byte stack frame.
 * - Each of the 8 implicit CExoString temporaries inside the loop receives its own stack slot ([esp+0x18]..[esp+0x6c]) and EH state (1..8) because the enclosing EH state is -1.
 * - Placing a single delete p2da at the end of if (p2da != 0) lets MSVC tail-duplicate the destructor call across all three exits with identical scratch register allocation (eax/edx/ecx).
 */

#include <stddef.h>
#include <stdlib.h>

typedef unsigned int uint32_t;

class CExoDebug {
public:
    void LogError(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    int m_nPad00;
    int m_nPad04;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pszSource);
    ~CExoString();
};

class CResRef {
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;

    CResRef(const char* pszSource);
};

class C2DATableBase {
public:
    virtual ~C2DATableBase();
    virtual void VFunc04();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();

    int m_nPad04[6];
    C2DATableBase m_table;
    int m_nPad20[25];

    C2DA(CResRef resRef, int bFlag);
    int Load2DArray();
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

struct CMiniGameGroup {
    int m_nRowId;
    int m_nTitleStrRef;
    int m_nDescStrRef;
    int m_nGroup;
    int m_nGuiSlot;
};

extern int __cdecl CompareMiniGameGroups(const void* pA, const void* pB);

class CPanelMinigame {
public:
    int m_nPad00[1920];
    CMiniGameGroup* m_pGroups;
    int m_nNumGroups;

    void LoadGroups();
};

void CPanelMinigame::LoadGroups() {
    m_nNumGroups = 0;
    m_pGroups = 0;

    C2DA* p2da = new C2DA("mggroups", 0);
    if (p2da != 0) {
        if (p2da->Load2DArray()) {
            m_nNumGroups = p2da->m_table.GetNumRows() - 1;
            m_pGroups = new CMiniGameGroup[m_nNumGroups];
            if (m_pGroups != 0) {
                for (int i = 0; i < m_nNumGroups; ++i) {
                    if (i != 13) {
                        m_pGroups[i].m_nRowId = i;
                        p2da->GetINTEntry(i, "TitleStrRef", &m_pGroups[i].m_nTitleStrRef);
                        p2da->GetINTEntry(i, "DescStrRef", &m_pGroups[i].m_nDescStrRef);
                        p2da->GetINTEntry(i, "Group", &m_pGroups[i].m_nGroup);
                        p2da->GetINTEntry(i, "GUISlot", &m_pGroups[i].m_nGuiSlot);
                    } else {
                        m_pGroups[13].m_nRowId = 14;
                        p2da->GetINTEntry(14, "TitleStrRef", &m_pGroups[13].m_nTitleStrRef);
                        p2da->GetINTEntry(14, "DescStrRef", &m_pGroups[13].m_nDescStrRef);
                        p2da->GetINTEntry(14, "Group", &m_pGroups[13].m_nGroup);
                        p2da->GetINTEntry(14, "GUISlot", &m_pGroups[13].m_nGuiSlot);
                    }
                }
                qsort(m_pGroups, m_nNumGroups, sizeof(CMiniGameGroup), CompareMiniGameGroups);
            } else {
                delete[] m_pGroups;
                m_nNumGroups = 0;
            }
        } else {
            g_pExoBase->m_pExoDebug->LogError(0x24a, ".\\cpanelminigame.cpp", "CPanelMinigame::CPanelMinigame(): Could not load mggroups.2da");
        }
        delete p2da;
    } else {
        g_pExoBase->m_pExoDebug->LogError(0x250, ".\\cpanelminigame.cpp", "CPanelMinigame::CPanelMinigame(): Could not load mggroups.2da");
    }
}

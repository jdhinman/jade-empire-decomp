// Function: je_crt_0042cb10
// Address:  0x0042cb10 (690 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:01:56.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042cb10
/*
 * Notes:
 * Subsystem & Role: CGameModule::~CGameModule tears down an active BioWare Aurora Engine game module, releasing loaded areas, player references, event entries, raw buffers, subsystems, and all 11 member/base subobjects in reverse construction order.
 * 
 * Key Class Offsets & Subobjects:
 * - Base class: CModuleTableBase (size 0x10c, non-virtual destructor called at SEH state 0 -> -1).
 * - +0x10c: CModuleTimerTable m_TimerTable; +0x124: CModuleScriptHost* m_pScriptHost (virtual destructor).
 * - +0x138: char* m_pRawBuffer; +0x13c: int m_nRawBufferSize.
 * - +0x17c, +0x1a8, +0x1b4, +0x20c, +0x328, +0x334: six CExoString members (module/area/movie/save metadata).
 * - +0x1e0: CModuleAISystem* m_pAISystem; +0x1f8: CExoLinkedListInternal m_listAreas.
 * - +0x220: CExoArrayList<CModuleSubRecord> m_aRecords (element size 0x3c, torn down via __ehvec_dtor).
 * - +0x2e4: CExoArrayList<CModuleEventEntry*> m_aEvents (each entry holds two CExoStrings at +0x00 and +0x14).
 * - +0x310: CModuleQuestSystem* m_pQuestSystem; +0x314: CModuleBufferPair* m_pBufferPair (two owned buffers at +0x00 and +0x04).
 * 
 * Algorithm & Side Effects:
 * Calls ClearAreas() and ClearPlayers(), iterates m_aEvents deleting and nulling each non-null entry before freeing the array backing store, frees and clears m_pRawBuffer and m_nRawBufferSize, deletes and nulls m_pScriptHost and m_pAISystem, deletes m_pQuestSystem and m_pBufferPair (inlined destructor deletes m_pSecond then m_pFirst), and unwinds all SEH member/base states.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 (add edi, 1). Calling m_aEvents.GetNum() in the loop condition loads m_nNum into eax before comparing against ebx (zero), matching all 184 instructions and 12 SEH unwind states (including state 0xb for the inlined CModuleEventEntry destructor).
 */

// CGameModule::~CGameModule - BioWare Aurora Engine Module Destructor

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    ~CExoString();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    int GetNum() const { return m_nNum; }

    void Free() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }
};

class CExoLinkedListInternal {
public:
    void* m_pHead;
    void* m_pTail;
    int m_nCount;

    ~CExoLinkedListInternal();
};

class CModuleEventEntry {
public:
    CExoString m_sName;             // +0x00..+0x0b
    unsigned char m_nPad0c[0x08];   // +0x0c..+0x13
    CExoString m_sTag;              // +0x14..+0x1f
};

class CModuleSubRecord {
public:
    unsigned char m_nData[0x3c];
    ~CModuleSubRecord();
};

class CModuleTableBase {
public:
    unsigned char m_nData[0x10c];
    ~CModuleTableBase();
};

class CModuleTimerTable {
public:
    unsigned char m_nData[0x18];
    ~CModuleTimerTable();
};

class CModuleScriptHost {
public:
    virtual ~CModuleScriptHost();
};

class CModuleAISystem {
public:
    int m_nField00;
    ~CModuleAISystem();
};

class CModuleQuestSystem {
public:
    int m_nField00;
    ~CModuleQuestSystem();
};

class CModuleBufferPair {
public:
    char* m_pFirst;
    char* m_pSecond;

    ~CModuleBufferPair() {
        delete[] m_pSecond;
        m_pSecond = 0;
        delete[] m_pFirst;
        m_pFirst = 0;
    }
};

class CGameModule : public CModuleTableBase {
public:
    CModuleTimerTable m_TimerTable;             // +0x10c..+0x123
    CModuleScriptHost* m_pScriptHost;           // +0x124
    unsigned char m_nPad128[0x10];              // +0x128..+0x137
    char* m_pRawBuffer;                         // +0x138
    int m_nRawBufferSize;                       // +0x13c
    unsigned char m_nPad140[0x3c];              // +0x140..+0x17b
    CExoString m_sModuleName;                   // +0x17c..+0x187
    unsigned char m_nPad188[0x20];              // +0x188..+0x1a7
    CExoString m_sStartArea;                    // +0x1a8..+0x1b3
    CExoString m_sStartMovie;                   // +0x1b4..+0x1bf
    unsigned char m_nPad1c0[0x20];              // +0x1c0..+0x1df
    CModuleAISystem* m_pAISystem;               // +0x1e0
    unsigned char m_nPad1e4[0x14];              // +0x1e4..+0x1f7
    CExoLinkedListInternal m_listAreas;         // +0x1f8..+0x203
    unsigned char m_nPad204[0x08];              // +0x204..+0x20b
    CExoString m_sCurrentArea;                  // +0x20c..+0x217
    unsigned char m_nPad218[0x08];              // +0x218..+0x21f
    CExoArrayList<CModuleSubRecord> m_aRecords; // +0x220..+0x22b
    unsigned char m_nPad22c[0xb8];              // +0x22c..+0x2e3
    CExoArrayList<CModuleEventEntry*> m_aEvents;// +0x2e4..+0x2ef
    unsigned char m_nPad2f0[0x20];              // +0x2f0..+0x30f
    CModuleQuestSystem* m_pQuestSystem;         // +0x310
    CModuleBufferPair* m_pBufferPair;           // +0x314
    unsigned char m_nPad318[0x10];              // +0x318..+0x327
    CExoString m_sSaveName;                     // +0x328..+0x333
    CExoString m_sSaveDesc;                     // +0x334..+0x33f

    void ClearAreas();
    void ClearPlayers();
    ~CGameModule();
};

CGameModule::~CGameModule() {
    ClearAreas();
    ClearPlayers();

    for (int i = 0; i < m_aEvents.GetNum(); i++) {
        if (m_aEvents[i] != 0) {
            delete m_aEvents[i];
            m_aEvents[i] = 0;
        }
    }
    m_aEvents.Free();

    if (m_pRawBuffer != 0) {
        delete[] m_pRawBuffer;
        m_pRawBuffer = 0;
    }
    m_nRawBufferSize = 0;

    if (m_pScriptHost != 0) {
        delete m_pScriptHost;
        m_pScriptHost = 0;
    }

    if (m_pAISystem != 0) {
        delete m_pAISystem;
        m_pAISystem = 0;
    }

    if (m_pQuestSystem != 0) {
        delete m_pQuestSystem;
    }

    if (m_pBufferPair != 0) {
        delete m_pBufferPair;
    }
}

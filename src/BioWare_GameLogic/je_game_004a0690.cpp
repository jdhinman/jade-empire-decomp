// Function: je_game_004a0690
// Address:  0x004a0690 (436 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:06:56.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004a0690
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandWriteToScoreBoard (BioWare_GameLogic, VA 0x004a0690, 436 bytes, 124 instructions) is the NWScript virtual machine command handler that appends a new score record to a persistent minigame/arena scoreboard GFF file. ABI & Calling Convention: non-static __thiscall member method (this in ECX, unused; two 32-bit stack parameters nCommandId and nParameters, callee cleans 8 bytes via ret 0x8), returning int32_t in EAX (0 on success, -100 / 0xffffff9c on VM stack underflow). Stack frame is 0x44 bytes plus 12-byte MSVC /EHsc SEH record (fs:0x0, unwind states 0..3) and saved EBX/ESI. Struct Layouts & Callees: g_pAppManager->m_pVirtualMachine (+0x9c) pops nScoreBoardId (int32_t, StackPopInteger 0x006948f0), sPlayerName (12-byte CExoString: char* m_sString +0x0, uint32_t m_nBufferLength +0x4, int32_t m_nAllocId +0x8; StackPopString 0x00694af0), and nScore (int32_t, StackPopInteger 0x006948f0). It then fetches CModuleData via g_pServerExoApp->m_pInternal->GetModuleData() (0x0049c940) and invokes virtual GetStringEntry (vtable +0x0c) on embedded 2DA table m_ScoreBoardTable (+0x1c) for (nScoreBoardId, col=1) to resolve the scoreboard CResRef name. A stack-allocated 16-byte CScoreList (m_nNumElements +0x0, m_nAllocatedSize +0x4, CScoreEntry** m_pElements +0x8, m_nSortMode +0x0c) loads existing entries via CScoreList::Load (0x00581380, sort=1) from a 16-byte CResRef (0x00656be0). It allocates a 24-byte CScoreEntry (inheriting 20-byte CExoLocString: CExoString +0x0, m_nStrRef=-1 +0x0c, m_bUseString=1 +0x10; followed by int32_t m_nScore +0x14), assigns m_nScore, sets the localized name via SetString (resetting m_nStrRef=-1 and invoking CExoString::operator= at 0x00653700), appends via CExoArrayList::Add (0x0049ff40), and persists via CScoreList::Save (0x00581030). Edge Cases: Early returns on any failed StackPop cleanly unwind sPlayerName and return -100. CScoreList::~CScoreList frees only the pointer array m_pElements via operator delete (0x006b2306), leaving individual heap-allocated CScoreEntry instances owned/unfreed by the local list dtor (caller/Clear responsibility). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) Codegen Rationale: Storing CResRef as uint32_t[4] avoids triggering a /GS stack cookie while keeping exact 16-byte size; scoping the two CResRef temporaries lets them share [esp+0x3c]; scoping the void* pRawEntry alias lets it reuse the operator new EH spill slot at [esp+0x10]; and binding int32_t& nEntryScore = pEntry->m_nScore before assigning nScore produces an indirect lvalue-reference store that raises the DAG scheduling priority of mov DWORD PTR [ecx+0x14], eax at L87 ahead of push edx and mov BYTE PTR [esp+0x58], 0x2, yielding a 100.0% byte-exact match across all 124 instructions.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CExoLocString {
public:
    CExoString m_sString;
    int32_t m_nStrRef;
    int32_t m_bUseString;

    CExoLocString() {
        m_nStrRef = -1;
        m_bUseString = 1;
    }

    void SetString(const CExoString& sText) {
        m_nStrRef = -1;
        m_sString = sText;
    }
};

class CResRef {
public:
    uint32_t m_resRef[4];

    CResRef(const CExoString& sName);
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopString(CExoString* pString);
};

class CAppManager {
public:
    unsigned char m_pad000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CTwoDimTable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void GetStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut);
};

class CModuleData {
public:
    unsigned char m_pad000[0x1c];
    CTwoDimTable m_ScoreBoardTable;
};

class CServerExoAppInternal {
public:
    CModuleData* GetModuleData();
};

class CServerExoApp {
public:
    CServerExoAppInternal* m_pInternal;
};

extern CServerExoApp* g_pServerExoApp;

class CScoreEntry : public CExoLocString {
public:
    int32_t m_nScore;
};

class CScoreList {
public:
    int32_t m_nNumElements;
    int32_t m_nAllocatedSize;
    CScoreEntry** m_pElements;
    int32_t m_nSortMode;

    CScoreList() : m_nNumElements(0), m_nAllocatedSize(0), m_pElements(0) {}
    ~CScoreList() {
        if (m_pElements) {
            operator delete(m_pElements);
        }
    }

    void Load(const CResRef& resRef, int32_t bSort);
    void Add(void* const& pEntry);
    void Save(const CResRef& resRef);
};

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandWriteToScoreBoard(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandWriteToScoreBoard(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sPlayerName;
    int32_t nScoreBoardId;
    int32_t nScore;

    if (!pVM->StackPopInteger(&nScoreBoardId)) {
        return -100;
    }
    if (!pVM->StackPopString(&sPlayerName)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nScore)) {
        return -100;
    }

    CExoString sScoreBoardResRef;
    CModuleData* pMod = g_pServerExoApp->m_pInternal->GetModuleData();
    pMod->m_ScoreBoardTable.GetStringEntry(nScoreBoardId, 1, &sScoreBoardResRef);

    CScoreList scoreList;
    {
        CResRef resRef(sScoreBoardResRef);
        scoreList.Load(resRef, 1);
    }

    CScoreEntry* pEntry;
    {
        pEntry = new CScoreEntry();
    }
    int32_t& nEntryScore = pEntry->m_nScore;
    nEntryScore = nScore;
    {
        void* pRawEntry = pEntry;
        pEntry->SetString(sPlayerName);
        scoreList.Add(pRawEntry);
    }

    {
        CResRef resRef(sScoreBoardResRef);
        scoreList.Save(resRef);
    }
    return 0;
}

// Function: je_crt_005262f0
// Address:  0x005262f0 (1182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:43:00.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005262f0
/*
 * Notes:
 * GuiAreaSelectPanel::GuiAreaSelectPanel initializes a CGuiPanel-derived selection dialog (used for browsing directory-backed module, area, or file lists). It constructs two CGuiLabel members (+0xD4, +0x2C4), a CGuiListBox (+0x4B4), a CExoString directory path (+0xA08), and two CExoArrayList<CExoString> lists for display names (+0xA18) and filenames (+0xA24). After loading its GUI layout, registering six input callbacks (events 0x05, 0x06, 0x07, 0x0B, 0x14, 0x18), and binding the three controls, it initializes m_sDir from the optional szDir argument (falling back to a default directory when null). It then iterates through CDirSearch::GetCount(0, 0) entries using two 256-byte stack buffers, calling ReadInfo to extract display titles, formatting each title into m_arrNames and appending the filename to m_arrFiles (growing each array from 16 elements by doubling). If at least one valid entry is found, m_nSelectedIdx (+0xA14) is set to 0 and SelectItem is invoked with the first entry; otherwise m_nSelectedIdx is set to -1. Finally, it caches the current mode (+0xA00) and stores whether option 0x3D is disabled (+0xA04). Modders adding custom entries to the scanned folder must ensure files pass ReadInfo metadata validation and keep names under 256 bytes.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CResRef {
    uint32_t m_resRef[4];
    CResRef(const char* sz);
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const char* sz);
    CExoString& operator=(const CExoString& other);
    const char* CStr();
    void __cdecl Format(const char* szFmt, ...);
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, int32_t bFatal);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CExoArrayListStr {
    int32_t m_nCount;
    int32_t m_nAlloc;
    CExoString* m_pData;

    CExoArrayListStr() : m_nCount(0), m_nAlloc(0), m_pData(0) {}
    ~CExoArrayListStr();
    void Allocate(int32_t nNewAlloc);

    void Add(const CExoString& val) {
        if (m_nCount > m_nAlloc) {
            g_pLogHolder->m_pLog->Assert(0x77c, "ExoArrayList.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 16);
        }
        m_pData[m_nCount++] = val;
    }

    CExoString& operator[](int32_t nIdx) {
        if (nIdx >= m_nCount) {
            g_pLogHolder->m_pLog->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct CDirSearch {
    uint32_t m_data[3];
    CDirSearch();
    ~CDirSearch();
    void SetDir(const char* szDir);
    int32_t GetCount(int32_t a, int32_t b);
    int32_t GetNextFile(char* szOut, int32_t a, int32_t nCursor, int32_t b);
    int32_t ReadInfo(char* szTitle, int32_t a, char* szFile, const char* szExt, int32_t b, int32_t c);
};

struct COptions {
    int32_t GetOption(int32_t nOpt);
};

struct CModeHolder {
    uint32_t m_pad0[0x3c / 4];
    uint32_t m_nMode;
    uint32_t GetMode() const { return m_nMode; }
};

struct COptionsHolder {
    uint32_t m_pad0[0xb4 / 4];
    COptions* m_pOptions;
    COptions* GetOptions() const { return m_pOptions; }
};

extern CModeHolder* g_pModeHolder;
extern COptionsHolder* g_pOptionsHolder;

struct CGuiLabel {
    uint32_t m_pad[0x1f0 / 4];
    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox {
    uint32_t m_pad[0x54c / 4];
    CGuiListBox();
    ~CGuiListBox();
};

struct CGuiManager {};

struct CGuiPanel {
    uint32_t m_pad[(0xd4 - 4) / 4];
    CGuiPanel(CGuiManager* pMgr);
    virtual ~CGuiPanel();
    void LoadPanel(const CResRef& resRef);
    void BindControl(void* pCtrl, const CExoString& sName, int32_t bFlag);
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
    void SetDefaultControl(void* pCtrl, int32_t bFlag);
};

extern void __cdecl OnCb0();
extern void __cdecl OnCb1();
extern void __cdecl OnCb2();
extern void __cdecl OnCb3();
extern void __cdecl OnCb4();
extern void __cdecl OnCb5();

struct GuiAreaSelectPanel : CGuiPanel {
    CGuiLabel m_lbl0;
    CGuiLabel m_lbl1;
    CGuiListBox m_list;
    uint32_t m_nPrevMode;
    int32_t m_bFlag;
    CExoString m_sDir;
    int32_t m_nSelectedIdx;
    CExoArrayListStr m_arrNames;
    CExoArrayListStr m_arrFiles;

    GuiAreaSelectPanel(CGuiManager* pMgr, const char* szDir);
    virtual ~GuiAreaSelectPanel();
    void InitPanel();
    void SelectItem(const char* szName, const char* szFile);
};

GuiAreaSelectPanel::GuiAreaSelectPanel(CGuiManager* pMgr, const char* szDir)
    : CGuiPanel(pMgr)
{
    CDirSearch dirSearch;
    LoadPanel("panel");

    RegisterCallback(0x6, this, (void*)OnCb0);
    RegisterCallback(0x7, this, (void*)OnCb1);
    RegisterCallback(0x5, this, (void*)OnCb2);
    RegisterCallback(0xb, this, (void*)OnCb3);
    RegisterCallback(0x14, this, (void*)OnCb4);
    RegisterCallback(0x18, this, (void*)OnCb5);

    BindControl(&m_lbl1, "lbl1", 1);
    BindControl(&m_lbl0, "lbl0", 1);
    BindControl(&m_list, "list", 1);

    InitPanel();
    SetDefaultControl(&m_list, 0);

    if (szDir == 0) {
        m_sDir = "default";
    } else {
        m_sDir = szDir;
    }
    dirSearch.SetDir(m_sDir.CStr());

    int32_t nFound = 0;
    int32_t nCursor = 0;
    char szFile[256];
    szFile[0] = '\0';

    int32_t nTotal = dirSearch.GetCount(0, 0);
    for (int32_t i = 0; i < nTotal; ++i) {
        nCursor = dirSearch.GetNextFile(szFile, 0, nCursor, 0);
        if (szFile[0] != '\0') {
            char szTitle[256];
            if (dirSearch.ReadInfo(szTitle, 0, szFile, "ext", 0, 0) != 0) {
                CExoString sName;
                sName.Format("%s", szTitle);
                m_arrNames.Add(sName);
                m_arrFiles.Add(szFile);
                ++nFound;
            }
        }
    }

    if (nFound > 0) {
        m_nSelectedIdx = 0;
        SelectItem(m_arrNames[0].CStr(), m_arrFiles[0].CStr());
    } else {
        m_nSelectedIdx = -1;
    }

    m_nPrevMode = g_pModeHolder->GetMode();
    m_bFlag = (g_pOptionsHolder->GetOptions()->GetOption(0x3d) == 0);
}

// Function: je_res_006602d0
// Address:  0x006602d0 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:35:52.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006602d0
/*
 * Notes:
 * CResKeyFile::~CResKeyFile (0x006602d0, 217 bytes) tears down a resource key-file/archive container holding a dynamic table of polymorphic sub-items (m_nNumItems at +0x48, m_ppItems at +0x4c), an auxiliary buffer pointer at +0x1c, a filename string object at +0x2c, and a secondary embedded resource object at +0x38. When m_ppItems is non-null, it iterates unsigned indices from 0 to m_nNumItems - 1; for each non-null slot it invokes the virtual Close() method at vtable offset +0x2c and then deletes the entry through its virtual scalar deleting destructor before releasing m_ppItems. It then frees m_pBuf1C if non-null, resets status fields (+0x10 = 1, +0x00/+0x18/+0x1c/+0x20/+0x28 = 0, +0x24 = -1), clears m_sFileName via const char* assignment, zeroes m_nNumItems and m_ppItems, and runs the member destructors at +0x38 and +0x2c under EH states 1 -> 0 -> -1. Modders inspecting archive teardown should ensure custom sub-item implementations handle Close() cleanly prior to destruction.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

extern "C" void free(void* p);

struct CResSubItem {
    virtual ~CResSubItem();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void Close();
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPad08;

    ~CExoString();
    CExoString& operator=(const char* szVal);
};

struct CResMember38 {
    int32_t m_nData[4];
    ~CResMember38();
};

struct CResKeyFile {
    int32_t m_nField00;
    int32_t m_nPad04;
    int32_t m_nPad08;
    int32_t m_nPad0C;
    int32_t m_nField10;
    int32_t m_nPad14;
    int32_t m_nField18;
    void* m_pBuf1C;
    int32_t m_nField20;
    int32_t m_nField24;
    int32_t m_nField28;
    CExoString m_sFileName;
    CResMember38 m_member38;
    uint32_t m_nNumItems;
    CResSubItem** m_ppItems;

    ~CResKeyFile();
};

CResKeyFile::~CResKeyFile() {
    if (m_ppItems != 0) {
        for (uint32_t i = 0; i < m_nNumItems; ++i) {
            if (m_ppItems[i] != 0) {
                m_ppItems[i]->Close();
                delete m_ppItems[i];
            }
        }
        delete[] m_ppItems;
    }
    if (m_pBuf1C != 0) {
        delete[] m_pBuf1C;
    }
    m_nField10 = 1;
    m_nField00 = 0;
    m_nField18 = 0;
    m_pBuf1C = 0;
    m_nField20 = 0;
    m_nField24 = -1;
    m_nField28 = 0;
    m_sFileName = "";
    m_nNumItems = 0;
    m_ppItems = 0;
}

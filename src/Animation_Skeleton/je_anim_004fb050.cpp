// Function: je_anim_004fb050
// Address:  0x004fb050 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:07:07.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb050
/*
 * Notes:
 * CTrigger::GetMissionRow(const CExoString& sFromArea, const CExoString& sToArea) (from .\ctrigger.cpp) looks up a random-encounter/minigame mission row index in the mgrandom.2da table matching a transition from sFromArea to sToArea. It constructs two local 12-byte CExoString buffers (sCol0 and sCol1), allocates a 0x84-byte C2DA instance (0x00658aa0) with CResRef("mgrandom") passed by value and bLoaded = 0, and loads the 2DA via C2DA::Load2DArray (0x00659a70).
 * 
 * If loading succeeds, it initializes nRow to -1 and iterates i from 0 while i < p2DA->m_table.GetNumRows() (embedded C2DATable at +0x1c, vtable +0x08) and nRow == -1. On each row, it reads column 0 into sCol0 via GetCExoStringEntry (vtable +0x0c) and compares against sFromArea (0x00653860); if equal, it reads column 1 into sCol1 and compares against sToArea; if both match, it reads the integer entry from column 3 via C2DA::GetINTEntry (0x00658500) into nRow, resetting nRow to -1 if conversion fails. If loading fails, it asserts via g_pExoBase->m_pExoDebug->Assert (0x005a3290) at line 0x4c5 (1221) of .\ctrigger.cpp and sets nRow = -1.
 * 
 * Finally, it deletes p2DA via its virtual destructor (vtable +0x00 with deleting flag 1), destroys sCol1 and sCol0, and returns nRow. Codegen note: CResRef's copy constructor causes MSVC 7.1 to construct the "mgrandom" argument in-place on the outgoing stack (sub esp, 0x10; mov ecx, esp).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();

    int operator==(const CExoString& sOther) const;
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* pszName);
    CResRef(const CResRef& other);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class C2DATable {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DATable m_table;
    unsigned char m_pad20[0x64];

    C2DA(CResRef resRef, int bLoaded);
    virtual ~C2DA();

    int Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class CTrigger {
public:
    int GetMissionRow(const CExoString& sFromArea, const CExoString& sToArea);
};

int CTrigger::GetMissionRow(const CExoString& sFromArea, const CExoString& sToArea)
{
    CExoString sCol0;
    CExoString sCol1;
    int nRow;

    C2DA* p2DA = new C2DA("mgrandom", 0);
    if (p2DA != 0 && p2DA->Load2DArray()) {
        nRow = -1;
        for (int i = 0; i < p2DA->m_table.GetNumRows() && nRow == -1; ++i) {
            p2DA->m_table.GetCExoStringEntry(i, 0, &sCol0);
            if (sCol0 == sFromArea) {
                p2DA->m_table.GetCExoStringEntry(i, 1, &sCol1);
                if (sCol1 == sToArea) {
                    if (!p2DA->GetINTEntry(i, 3, &nRow)) {
                        nRow = -1;
                    }
                }
            }
        }
    } else {
        g_pExoBase->m_pExoDebug->Assert(0x4c5, ".\\ctrigger.cpp", "CTrigger::GetMissionRow(): Couldn't load mgrandom.2da");
        nRow = -1;
    }

    if (p2DA != 0) {
        delete p2DA;
    }

    return nRow;
}

// Function: je_anim_0056db20
// Address:  0x0056db20 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:23:14.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056db20
/*
 * Notes:
 * CPanelModelView::ResolveModelAnimationId maps a panel model animation name onto a 2DA animation id. It returns immediately if m_pAnimInfo at +0xff8 is null or if the model context at +0x16c has m_bInitialized at +0x70 clear. Otherwise it zeros m_nAnimId at +0x18, copies the anim name string at +0x08, and bails if that string is empty. It then opens 2DA 0xaf, asserts on failure, walks each row, compares column 1 case-insensitively to the target name, and on the first match reads the integer from the column named by m_sColumnName at +0x1018 into m_nAnimId. Modders editing panel animation tables must keep column 1 as the lookup name and the panel column string as the id field.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx();
    CExoStringEx(const CExoStringEx& rhs);
    ~CExoStringEx();

    int GetLength() const;
    int CompareNoCase(const CExoStringEx& rhs) const;
};

class C2DATableInterface {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual int GetNumRows();
    virtual int GetStringEntry(int nRow, int nCol, CExoStringEx* pOut);
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DATableInterface m_table;

    int GetINTEntry(int nRow, const CExoStringEx& sColumn, int* pOut);
};

class C2DARegistry {
public:
    C2DA* Get2DA(int nTableId);
};

struct C2DAManager {
    C2DARegistry* m_pRegistry;
};

extern C2DAManager* g_p2DAManager;

struct CPanelModelAnimInfo {
    unsigned char m_pad00[0x8];
    CExoStringEx m_sAnimName;
    unsigned char m_pad14[0x4];
    int m_nAnimId;
};

struct CPanelModelContext {
    unsigned char m_pad00[0x70];
    int m_bInitialized;
};

class CPanelModelView {
public:
    unsigned char m_pad000[0x16c];
    CPanelModelContext* m_pModelContext;
    unsigned char m_pad170[0xe88];
    CPanelModelAnimInfo* m_pAnimInfo;
    unsigned char m_padffc[0x1c];
    CExoStringEx m_sColumnName;

    void ResolveModelAnimationId();
};

void CPanelModelView::ResolveModelAnimationId() {
    if (m_pAnimInfo == 0) {
        return;
    }
    CPanelModelContext* pCtx = m_pModelContext;
    int bInit = pCtx->m_bInitialized;
    if (bInit == 0) {
        return;
    }

    m_pAnimInfo->m_nAnimId = 0;

    CExoStringEx sTargetName(m_pAnimInfo->m_sAnimName);
    if (sTargetName.GetLength() <= 0) {
        m_pAnimInfo = 0;
        return;
    }

    C2DA* p2DA = g_p2DAManager->m_pRegistry->Get2DA(0xaf);
    if (!p2DA) {
        g_pExoBase->m_pExoDebug->Assert(0x215, ".\\cpanelmodelview.cpp", 0);
    }

    CExoStringEx sRowName;
    int nNumRows = p2DA->m_table.GetNumRows();
    for (int i = 0; i < nNumRows; i++) {
        p2DA->m_table.GetStringEntry(i, 1, &sRowName);
        if (sRowName.CompareNoCase(sTargetName)) {
            int nAnimId = 0;
            p2DA->GetINTEntry(i, m_sColumnName, &nAnimId);
            m_pAnimInfo->m_nAnimId = nAnimId;
            break;
        }
    }
}

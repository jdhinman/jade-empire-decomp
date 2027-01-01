// Function: je_crt_00502a00
// Address:  0x00502a00 (521 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:13:01.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502a00
/*
 * Notes:
 * UpdateAttachedModels keeps every visual-effect model slot locked to its owning game object. The function looks up m_oidOwner through the global object table, bails out if the slot list is empty or the owner is gone, then measures the first slot model position against the owner world position at +0x44. A squared-distance threshold of 0.25 (half a world unit) avoids rewriting transforms every frame. When the owner has moved farther than that, every slot model receives SetPosition with the owner position. If m_bPersistent at +0x2c is set, the function also copies the owner model orientation from GetSubModel(0xff) onto every slot, which is how attached effects inherit facing. Slot access uses the standard CExoArrayList bounds assert at exobase.h line 0x72b. Modders changing attach distance should edit the 0.25f compare; changing owner lookup or the +0x2c flag changes whether orientation is copied.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    unsigned int m_nID;
};

struct CVec3 {
    float x;
    float y;
    float z;
    CVec3 operator-(const CVec3& rhs) const {
        CVec3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }
};

struct CQuat {
    float x;
    float y;
    float z;
    float w;
};

class CEffectModel {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38();
    virtual CVec3 SetPosition(CVec3 vPos);
    virtual CQuat SetOrientation(CQuat qRot);
    virtual void V41();
    virtual void V42();
    virtual CVec3 GetPosition();
    virtual CQuat GetOrientation();
};

class CAuroraModel {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual CAuroraModel* GetSubModel(int nMask);
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual CQuat GetOrientation();
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual CAuroraModel* GetModel();

    unsigned char m_pad04[0x40];
    CVec3 m_vPosition;
};

struct CObjectTable {
    CGameObject* GetGameObject(CObjectID* pID);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

struct SEffectModelSlot {
    CEffectModel* m_pModel;
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CAreaEffect {
public:
    CExoArrayList<SEffectModelSlot*> m_aSlots;
    unsigned char m_pad0c[0x0c];
    CObjectID m_oidOwner;
    unsigned char m_pad1c[0x10];
    int m_bPersistent;

    void UpdateAttachedModels();
};

void CAreaEffect::UpdateAttachedModels() {
    CObjectTable* pTable = g_pAppManager->m_pObjectTable;
    CGameObject* pOwner = pTable->GetGameObject(&m_oidOwner);
    int nCount = m_aSlots.m_nCount;
    if (nCount == 0 || pOwner == 0) {
        return;
    }

    SEffectModelSlot* pSlot = m_aSlots[0];
    CVec3 vPos = pSlot->m_pModel->GetPosition() - pOwner->m_vPosition;
    if (vPos.x * vPos.x + vPos.y * vPos.y + vPos.z * vPos.z > 0.25f) {
        vPos = pOwner->m_vPosition;
        for (int i = 0; i < nCount; ++i) {
            SEffectModelSlot* pS = m_aSlots[i];
            pS->m_pModel->SetPosition(vPos);
        }
    }

    if (m_bPersistent != 0) {
        if (pOwner->GetModel() != 0) {
            if (pOwner->GetModel()->GetSubModel(0xff) != 0) {
                CQuat qOrient = pOwner->GetModel()->GetSubModel(0xff)->GetOrientation();
                for (int i = 0; i < nCount; ++i) {
                    SEffectModelSlot* pS = m_aSlots[i];
                    pS->m_pModel->SetOrientation(qOrient);
                }
            }
        }
    }
}

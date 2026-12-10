// Function: je_crt_004e3db0
// Address:  0x004e3db0 (928 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:12:05.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3db0
/*
 * Notes:
 * CVisualEffectList::AddVisualEffect (0x004e3db0, 928 bytes, __thiscall, ret 0x24) attaches a visual effect to an object's visual effect list (CVisualEffectList) with early dispatch for PixelFlare and AmpEffect 2DA entries, deduplication/refresh of existing attached effects, and quaternion yaw orientation setup.
 * 
 * Parameters & Key Offsets:
 * - this (CVisualEffectList*): m_pOwner (CVisualEffectOwner*) at +0x00 (virtual IsHidden at vtable+0x2c, m_nObjectId at +0x08), m_listEffects (CExoLinkedList of CVisualEffectInstance*) at +0x04.
 * - Arguments (9 dwords): unsigned short nVfxId, int bForceNew, int nArg3, int nArg4 (duration/refresh param), int nYawDegrees, int nArg6, int nArg7, const char* szNodeName, const CVector* pPos.
 * - CVisualEffectInstance (0x14c bytes): m_nField6C at +0x6c, m_nVfxId (unsigned short) at +0x70, m_nActive (byte) at +0x74, m_nSlotIndex (byte, 0xff = none) at +0x85, m_pModel (CAuroraModel*) at +0x130.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns 0 if m_pOwner->IsHidden() != 0.
 * 2. Resolves the visualeffects 2DA row via CRules::ResolveVisualEffectRow(nVfxId) (0x0046a050). Checks the "PixelFlare" column in 2DA table 7; if > 0, delegates to AddPixelFlare (0x004e3780). Checks "AmpEffect" in table 7; if > 0, delegates to AddAmpEffect (0x004e3a40).
 * 3. If bForceNew == 0 and nVfxId is neither 4 nor 3, iterates m_listEffects via GetHeadPos()/GetHead()/GetNext() searching for an active (m_nActive == 1, m_nField6C == 0) instance with matching m_nVfxId and GetAttachNode() == szNodeName (short-circuited && triggering MSVC's __flags conditional destructor bitmask). If found, calls RefreshDuration(nArg4) (0x00512060) and returns 1 on success or breaks to create a new instance.
 * 4. Allocates and constructs a new 0x14c-byte CVisualEffectInstance(this) (0x00512270). Initializes it via Initialize(nVfxId, bForceNew, nArg4, nArg3, m_pOwner->m_nObjectId, nArg6, nArg7, szNodeName, *pPos, CVector(0,0,0)) (0x00512310); deletes and returns 0 on failure.
 * 5. Appends via AddTail (0x00654ab0), builds a Z-axis CQuaternion via SetFromAxisAngle(CVector(0,0,1), nYawDegrees * 0.017453292f) (0x005c3010), applies it to m_pModel->SetOrientation(&qRot) (0x004ff5b0) if present, starts (0x005132f0) and updates (0x00513400) the effect, registers slot attachments when m_nSlotIndex != 0xff (0x00511d80, 0x004e3ba0), and returns 1.
 * 
 * Codegen Notes:
 * - Using inline GetVfxId(), __forceinline GetHeadPos()/GetHead() (producing the double null-check at loop entry), scoped CExoStringLocal + local C2DAArray* for the "PixelFlare" and "AmpEffect" lookups, and preloading nOwnerId = m_pOwner->m_nObjectId matches all 274/274 instructions with stack_delta=0.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;

    void SetFromAxisAngle(CVector vAxis, float fAngle);
};

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();

    int operator==(const char* szOther) const;
};

class C2DA {
public:
    int GetIntEntry(int nRow, const CExoStringLocal& sColName, int* pOut);
};

class C2DAArray {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAArray* m_p2DAArray;

    int ResolveVisualEffectRow(int nEffectId);
};

extern CRules* g_pRules;

class CAuroraModel {
public:
    void SetOrientation(const CQuaternion* pQuat);
};

class CVisualEffectList;

class CVisualEffectInstance {
public:
    int m_nPad00[27];
    int m_nField6C;
    unsigned short m_nVfxId;
    unsigned short m_nPad72;
    unsigned char m_nActive;
    unsigned char m_nPad75[16];
    unsigned char m_nSlotIndex;
    unsigned char m_nPad86[170];
    CAuroraModel* m_pModel;
    int m_nPad134[6];

    CVisualEffectInstance(CVisualEffectList* pOwner);
    ~CVisualEffectInstance();

    CExoStringLocal GetAttachNode();
    unsigned short GetVfxId() const { return m_nVfxId; }
    int RefreshDuration(int nDuration);
    int Initialize(
        unsigned short nVfxId,
        int nArg2,
        int nArg4,
        int nArg3,
        int nOwnerObjectId,
        int nArg6,
        int nArg7,
        const char* szNodeName,
        CVector vPos,
        CVector vZero
    );
    void Start(int nParam);
    void Update();
    void RegisterAttachment();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CVisualEffectInstance* m_pData;
};

class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;

    void AddTail(CVisualEffectInstance* pItem);
    CVisualEffectInstance* GetNext(CExoLinkedListNode*& rpPos);

    __forceinline CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }
    __forceinline CVisualEffectInstance* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pData;
    }
};

class CVisualEffectOwner {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual int IsHidden();

    int m_nPad04;
    int m_nObjectId;
};

class CVisualEffectList {
public:
    CVisualEffectOwner* m_pOwner;
    CExoLinkedList m_listEffects;

    int AddPixelFlare(int nFlareId);
    int AddAmpEffect(int nAmpId);
    void RegisterSlotEffect(unsigned char nSlotIndex, CVisualEffectInstance* pEffect);

    int AddVisualEffect(
        unsigned short nVfxId,
        int bForceNew,
        int nArg3,
        int nArg4,
        int nYawDegrees,
        int nArg6,
        int nArg7,
        const char* szNodeName,
        const CVector* pPos
    );
};

int CVisualEffectList::AddVisualEffect(
    unsigned short nVfxId,
    int bForceNew,
    int nArg3,
    int nArg4,
    int nYawDegrees,
    int nArg6,
    int nArg7,
    const char* szNodeName,
    const CVector* pPos
) {
    if (m_pOwner->IsHidden() != 0) {
        return 0;
    }

    int nPixelFlare = 0;
    int nRow = g_pRules->ResolveVisualEffectRow(nVfxId);
    { CExoStringLocal s("PixelFlare"); C2DAArray* p2DA1 = g_pRules->m_p2DAArray; p2DA1->Get2DA(7)->GetIntEntry(nRow, s, &nPixelFlare); }
    if (nPixelFlare > 0) {
        return AddPixelFlare(nPixelFlare);
    }

    int nAmpEffect = 0;
    { CExoStringLocal s("AmpEffect"); C2DAArray* p2DA2 = g_pRules->m_p2DAArray; p2DA2->Get2DA(7)->GetIntEntry(nRow, s, &nAmpEffect); }
    if (nAmpEffect > 0) {
        return AddAmpEffect(nAmpEffect);
    }

    CExoLinkedListNode* pPosNode;
    if (bForceNew == 0 && nVfxId != 4 && nVfxId != 3) {
        pPosNode = m_listEffects.GetHeadPos();
        CVisualEffectInstance* pCur = m_listEffects.GetHead();
        while (pPosNode != 0) {
            if (pCur->GetVfxId() == nVfxId &&
                pCur->GetAttachNode() == szNodeName &&
                pCur->m_nActive == 1 &&
                pCur->m_nField6C == 0) {
                if (pCur->RefreshDuration(nArg4) != 0) {
                    return 1;
                }
                break;
            }
            pCur = m_listEffects.GetNext(pPosNode);
        }
    }

    CVisualEffectInstance* pNew = new CVisualEffectInstance(this);
    if (pNew == 0) {
        return 0;
    }

    int nOwnerId = m_pOwner->m_nObjectId;
    if (pNew->Initialize(
            nVfxId,
            bForceNew,
            nArg4,
            nArg3,
            nOwnerId,
            nArg6,
            nArg7,
            szNodeName,
            *pPos,
            CVector(0.0f, 0.0f, 0.0f)) == 0) {
        delete pNew;
        return 0;
    }

    m_listEffects.AddTail(pNew);

    CQuaternion qRot;
    qRot.SetFromAxisAngle(CVector(0.0f, 0.0f, 1.0f), (float)nYawDegrees * 0.017453292f);
    if (pNew->m_pModel != 0) {
        pNew->m_pModel->SetOrientation(&qRot);
    }

    pNew->Start(0);
    pNew->Update();

    if (pNew->m_nSlotIndex != 0xff) {
        pNew->RegisterAttachment();
        RegisterSlotEffect(pNew->m_nSlotIndex, pNew);
    }

    return 1;
}

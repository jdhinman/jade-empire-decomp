// Function: je_crt_00504870
// Address:  0x00504870 (935 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:58:41.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00504870
/*
 * Notes:
 * CVisualEffectManager::AttachVisualEffect (0x00504870, 935 bytes, __thiscall) creates, attaches, scales, and optionally ground-aligns a visual/particle effect on a target game object's model node. Parameters: CGameObject* pTargetObj ([esp+0x124]), int nEffectType ([esp+0x128]), int nEffectParam ([esp+0x12c]), and const CExoString& sNodeName ([esp+0x130]); returns 1 on success and 0 on failure.
 * 
 * Key struct offsets & fields:
 * - CVisualEffectManager: CExoArrayList<CVisualEffect*> m_aEffects at +0x00; unsigned int m_nFlags at +0x54 (bit 0 suppresses SetArea).
 * - CGameObject: virtual GetModel() at vtable +0xCC; CAppearanceInfo* m_pAppearance at +0x524.
 * - CAppearanceInfo: float m_fScale at +0x10; int m_nRow at +0x28.
 * - CVisualEffect: CParticleSystem* m_pPartSystem at +0x00; CExoString m_sNodeName at +0x40; int m_bAlignToGround at +0x4C.
 * - CCollisionHitInfo (0xAC = 172 bytes): int m_nField00 at +0x00; Vector3 m_vNormal at +0x84.
 * 
 * Algorithm:
 * 1. Returns 0 if pTargetObj is null. If nEffectType == 1, looks up the effect ResRef string in g_pRules->m_pTables->GetVisualEffectTable() (0x00501EB0) using pTargetObj->GetAppearance()->GetRow() and sNodeName, converts to CResRef (16-byte /GS buffer at esp+0x100), and creates the effect via CreateEffectFromResRef (0x005022E0) if valid; otherwise calls CreateEffectByType (0x00501F30).
 * 2. Assigns pEffect->m_sNodeName = sNodeName, resolves pModel = pTargetObj->GetModel()->GetSubModel(0xFF) (vtable +0x0C), and locates pNode = pModel->FindNode(sNodeName.CStr()) (vtable +0x188). If any lookup fails, deletes pEffect and returns 0.
 * 3. If (m_nFlags & 1) == 0, binds pEffect->m_pPartSystem->SetArea(pModel->GetArea(), 3) (vtable +0x180 / +0x8C). Calls AttachToNode(pModel, pNode, 0, m_nFlags) (vtable +0x94); on failure returns 0.
 * 4. Applies pTargetObj->GetAppearance()->m_fScale via SetScale(fScale, 1) (vtable +0x148). If pEffect->m_bAlignToGround is set, constructs SEH-tracked CCollisionHitInfo hitInfo(0, 0) (0x005F1110), raycasts vertically from GetPosition() + (0,0,+10) to GetPosition() + (0,0,-10) via pModel->GetArea()->Raycast (vtable +0x34), and aligns orientation with QuaternionFromVectors(Vector3(0,0,1), hitInfo.m_vNormal) (0x005C14D0) passed to SetOrientation (vtable +0xA0).
 * 5. Appends pEffect to m_aEffects via CExoArrayList::Add (0x0049FF40) and returns 1.
 * 
 * Compiler notes: Under MSVC 7.1 (/O2 /GS /EHsc), defining CExoArrayList::Add as same-TU noinline prevents pEffect from escaping, separate Vector3 declarations with assignment match the exact 0x104-byte stack-slot overlaps, and inline GetAppearance/GetRow/GetTables getters reproduce the exact ebx/ebp coloring and scratch-register phase across all 258 instructions.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    Quaternion() {}
};

Quaternion __cdecl QuaternionFromVectors(Vector3 vFrom, Vector3 vTo);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    const char* CStr() const;
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CExoString& sName);
    int IsEmpty();
};

class C2DA {
public:
    void GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOutValue);
};

class C2DATableList {
public:
    C2DA* GetVisualEffectTable();
};

class CRules {
public:
    C2DATableList* m_pTables;
    C2DATableList* GetTables() { return m_pTables; }
};

extern CRules* g_pRules;

struct CCollisionHitInfo {
    int m_nField00;
    int m_f04;
    int m_f08;
    int m_f0c;
    int m_f10;
    int m_f14;
    int m_f18;
    int m_f1c;
    int m_f20;
    int m_f24;
    int m_f28;
    int m_f2c;
    int m_f30;
    int m_f34;
    int m_f38;
    int m_f3c;
    int m_f40;
    int m_f44;
    int m_f48;
    int m_f4c;
    int m_f50;
    int m_f54;
    int m_f58;
    int m_f5c;
    int m_f60;
    int m_f64;
    int m_f68;
    int m_f6c;
    int m_f70;
    int m_f74;
    int m_f78;
    int m_f7c;
    int m_f80;
    Vector3 m_vNormal;   // +0x84..+0x8F
    int m_f90;
    int m_f94;
    int m_f98;
    int m_f9c;
    int m_fa0;
    int m_fa4;
    int m_fa8;

    CCollisionHitInfo(int a, int b);
    ~CCollisionHitInfo();
};

class CAreaCollision {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual int Raycast(Vector3 vStart, Vector3 vEnd, Vector3* pHitPos, CCollisionHitInfo* pHitInfo);
};

class CAuroraModel {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CAuroraModel* GetSubModel(int nMask); // +0x0C
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8C();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9C();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual Vector3 GetPosition(); // +0xAC
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBC();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCC();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual void PadDC();
    virtual void PadE0();
    virtual void PadE4();
    virtual void PadE8();
    virtual void PadEC();
    virtual void PadF0();
    virtual void PadF4();
    virtual void PadF8();
    virtual void PadFC();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10C();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11C();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12C();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13C();
    virtual void Pad140();
    virtual void Pad144();
    virtual void Pad148();
    virtual void Pad14C();
    virtual void Pad150();
    virtual void Pad154();
    virtual void Pad158();
    virtual void Pad15C();
    virtual void Pad160();
    virtual void Pad164();
    virtual void Pad168();
    virtual void Pad16C();
    virtual void Pad170();
    virtual void Pad174();
    virtual void Pad178();
    virtual void Pad17C();
    virtual CAreaCollision* GetArea(); // +0x180
    virtual void Pad184();
    virtual void* FindNode(const char* sName); // +0x188
};

class CParticleSystem {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void SetArea(CAreaCollision* pArea, int nMode); // +0x8C
    virtual void Pad90();
    virtual int AttachToNode(CAuroraModel* pModel, void* pNode, int nParam, unsigned int nFlags); // +0x94
    virtual void Pad98();
    virtual void Pad9C();
    virtual Quaternion SetOrientation(Quaternion qRot); // +0xA0
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAC();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBC();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCC();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual void PadDC();
    virtual void PadE0();
    virtual void PadE4();
    virtual void PadE8();
    virtual void PadEC();
    virtual void PadF0();
    virtual void PadF4();
    virtual void PadF8();
    virtual void PadFC();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10C();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11C();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12C();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13C();
    virtual void Pad140();
    virtual void Pad144();
    virtual void SetScale(float fScale, int bFlag); // +0x148
};

struct CAppearanceInfo {
    int m_pad00[4];
    float m_fScale;  // +0x10
    int m_pad14[5];
    int m_nRow;      // +0x28
    int GetRow() { return m_nRow; }
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8C();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9C();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAC();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBC();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual CAuroraModel* GetModel(); // +0xCC

    int m_pad04[0x148];
    CAppearanceInfo* m_pAppearance; // +0x524
    CAppearanceInfo* GetAppearance() { return m_pAppearance; }
};

class CVisualEffect {
public:
    CParticleSystem* m_pPartSystem; // +0x00
    int m_pad04[15];
    CExoString m_sNodeName;         // +0x40
    int m_bAlignToGround;           // +0x4C

    ~CVisualEffect();
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElement;

    __declspec(noinline) void Add(const T& item) {
        if (m_nNumElements < m_nArraySize) {
            m_pElement[m_nNumElements++] = item;
        }
    }
};

class CVisualEffectManager {
public:
    CExoArrayList<CVisualEffect*> m_aEffects; // +0x00
    int m_pad0C[18];
    unsigned int m_nFlags;                    // +0x54

    CVisualEffect* CreateEffectFromResRef(CResRef* pResRef, int nParam);
    CVisualEffect* CreateEffectByType(int nType, int nParam, int nExtra);

    int AttachVisualEffect(CGameObject* pTargetObj, int nEffectType, int nEffectParam, const CExoString& sNodeName);
};

int CVisualEffectManager::AttachVisualEffect(CGameObject* pTargetObj, int nEffectType, int nEffectParam, const CExoString& sNodeName)
{
    if (!pTargetObj) {
        return 0;
    }

    CVisualEffect* pEffect = 0;

    if (nEffectType == 1) {
        CExoString sResName;
        CResRef resRef;

        g_pRules->GetTables()->GetVisualEffectTable()->GetCExoStringEntry(
            pTargetObj->GetAppearance()->GetRow(),
            sNodeName,
            &sResName);

        resRef = sResName;
        if (resRef.IsEmpty()) {
            pEffect = CreateEffectFromResRef(&resRef, nEffectParam);
        }
    } else {
        pEffect = CreateEffectByType(nEffectType, nEffectParam, 0);
    }

    if (!pEffect) {
        return 0;
    }

    pEffect->m_sNodeName = sNodeName;

    CAuroraModel* pModel = 0;
    void* pNode = 0;
    if (pTargetObj->GetModel()) {
        pModel = pTargetObj->GetModel()->GetSubModel(0xFF);
        if (pModel) {
            pNode = pModel->FindNode(sNodeName.CStr());
        }
    }

    if (!pNode) {
        delete pEffect;
        return 0;
    }

    if ((m_nFlags & 1) == 0) {
        pEffect->m_pPartSystem->SetArea(pModel->GetArea(), 3);
    }

    if (pEffect->m_pPartSystem->AttachToNode(pModel, pNode, 0, m_nFlags)) {

    CAppearanceInfo* pApp = pTargetObj->GetAppearance();
    float fScale = pApp->m_fScale;
    pEffect->m_pPartSystem->SetScale(fScale, 1);

    if (pEffect->m_bAlignToGround) {
        CCollisionHitInfo hitInfo(0, 0);
        Vector3 vHitPos(0.0f, 0.0f, 0.0f);
        hitInfo.m_nField00 = 1;

        Vector3 vStart;
        Vector3 vEnd;
        vStart = pModel->GetPosition();
        vStart.z += 10.0f;
        vEnd = pModel->GetPosition();
        vEnd.z -= 10.0f;

        if (pModel->GetArea()->Raycast(vStart, vEnd, &vHitPos, &hitInfo)) {
            Quaternion qRot = QuaternionFromVectors(Vector3(0.0f, 0.0f, 1.0f), hitInfo.m_vNormal);
            pEffect->m_pPartSystem->SetOrientation(qRot);
        }
    }

    m_aEffects.Add(pEffect);
    return 1;
    }
    return 0;
}

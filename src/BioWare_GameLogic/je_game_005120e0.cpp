// Function: je_game_005120e0
// Address:  0x005120e0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:48:17.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005120e0
/*
 * Notes:
 * CEntityPositionProxy::GetPosition resolves and returns a 3D world-space CVector position by value for a tracked game entity. Key offsets on CEntityPositionProxy are m_nObjectId (+0x3c) and m_pProvider (+0x130).
 * 
 * If m_pProvider is non-null, it delegates directly to m_pProvider->GetPosition() (virtual slot 17 at vtable +0x44), passing through the caller's hidden return-value buffer. Otherwise, it resolves m_nObjectId via g_pGameApp->GetWorld()->GetObjectById(SObjectId(m_nObjectId)). If found, it queries the object again and invokes the inlined CGameObject::GetPosition() helper (cgameobject.h line 0xe3), which asserts that virtual slot 29 (GetPositionalData() at vtable +0x74) returns non-null and copies the 12-byte CVector at +0x04 into the return slot. If no matching world object exists, it returns the zero vector (0, 0, 0). Marking CGameObject::GetPosition() with __forceinline and accessing CGameWorld through an inline CGameApp::GetWorld() getter reproduces MSVC 7.1's exact inline expansion and edx/eax register ordering.
 */

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SObjectId {
    int m_nId;
    SObjectId(int nId) : m_nId(nId) {}
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SPositionalData {
    unsigned char m_pad00[0x4];
    CVector m_vPosition;
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28();
    virtual SPositionalData* GetPositionalData();

    __forceinline CVector GetPosition() {
        if (!GetPositionalData()) {
            g_pExoBase->m_pDebug->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData()->m_vPosition;
    }
};

class CGameWorld {
public:
    CGameObject* GetObjectById(const SObjectId& id);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CPositionProvider {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual CVector GetPosition();
};

class CEntityPositionProxy {
public:
    unsigned char m_pad00[0x3c];
    int m_nObjectId;
    unsigned char m_pad40[0xf0];
    CPositionProvider* m_pProvider;

    CVector GetPosition();
};

CVector CEntityPositionProxy::GetPosition() {
    if (m_pProvider) {
        return m_pProvider->GetPosition();
    }

    if (g_pGameApp->GetWorld()->GetObjectById(SObjectId(m_nObjectId))) {
        return g_pGameApp->GetWorld()->GetObjectById(SObjectId(m_nObjectId))->GetPosition();
    }

    return CVector(0.0f, 0.0f, 0.0f);
}

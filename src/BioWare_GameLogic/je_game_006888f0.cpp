// Function: je_game_006888f0
// Address:  0x006888f0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:42:09.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006888f0
/*
 * Notes:
 * CEffectSpawner::SpawnEffectsAtPoints spawns a visual effect instance at every configured offset point relative to its owner object's world position. On CEffectSpawner, m_aPoints (+0x54) is a CExoArrayList<SSpawnPoint*> (elements pointer at +0x54, count at +0x58) where each SSpawnPoint holds a 3D offset CVector at +0x08, and m_pOwner (+0xe0) points to the owning game object.
 * 
 * The function initializes a default orientation vector vUp = (0, 1, 0) on the stack and returns immediately if m_aPoints.m_nCount <= 0. Otherwise, for each index i in [0, m_aPoints.m_nCount), it computes the world spawn position m_aPoints[i]->m_vOffset + m_pOwner->GetPosition() and passes it by const CVector& to g_pVisualEffectManager->m_Pool.SpawnEffect(nEffectId, vPos, 1, 0) (pool at manager +0x448). When SpawnEffect returns a non-null CVisualEffect*, it assigns pFx->m_vOrientation = vUp (+0x40), activates the effect via virtual slot 11 (SetActive(1) at vtable +0x2c), and attaches it to m_pOwner via virtual slot 10 (AttachToOwner(m_pOwner, 0) at vtable +0x28). Using CExoArrayList<SSpawnPoint*>::operator[] returning a reference together with a free inline operator+ matches MSVC 7.1's exact lea esi before GetPosition() and x87 fld/fadd/fstp interleaving.
 */

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(b.x + a.x, b.y + a.y, b.z + a.z);
}

struct SSpawnPoint {
    unsigned char m_pad00[0x8];
    CVector m_vOffset;
};

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;

    T& operator[](int nIndex) {
        return m_pElements[nIndex];
    }
};

class CVisualEffect {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9();
    virtual void AttachToOwner(void* pOwner, int nFlags);
    virtual void SetActive(int bActive);

    unsigned char m_pad04[0x3c];
    CVector m_vOrientation;
};

class COwnerObject {
public:
    CVector GetPosition();
};

class CVisualEffectPool {
public:
    CVisualEffect* SpawnEffect(int nEffectId, const CVector& vPos, int bFlag1, int bFlag2);
};

struct CVisualEffectManager {
    unsigned char m_pad00[0x448];
    CVisualEffectPool m_Pool;
};

extern CVisualEffectManager* g_pVisualEffectManager;

class CEffectSpawner {
public:
    unsigned char m_pad00[0x54];
    CExoArrayList<SSpawnPoint*> m_aPoints;
    unsigned char m_pad5c[0x84];
    COwnerObject* m_pOwner;

    void SpawnEffectsAtPoints(int nEffectId);
};

void CEffectSpawner::SpawnEffectsAtPoints(int nEffectId) {
    CVector vUp(0.0f, 1.0f, 0.0f);

    for (int i = 0; i < m_aPoints.m_nCount; ++i) {
        CVisualEffect* pFx = g_pVisualEffectManager->m_Pool.SpawnEffect(
            nEffectId,
            m_aPoints[i]->m_vOffset + m_pOwner->GetPosition(),
            1,
            0);
        if (pFx) {
            pFx->m_vOrientation = vUp;
            pFx->SetActive(1);
            pFx->AttachToOwner(m_pOwner, 0);
        }
    }
}

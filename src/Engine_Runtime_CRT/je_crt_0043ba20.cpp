// Function: je_crt_0043ba20
// Address:  0x0043ba20 (475 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:41:48.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043ba20
/*
 * Notes:
 * Checks for a nearby hazard and starts an evade, __thiscall with no stack arguments, returning 1 if an evade was started and 0 otherwise. It only runs when the dword at +0x644 of the owner (this+4) is 1, the dword at this+0xf0 is zero and the float at this+0x3c is greater than zero. It gets an object from the manager at +0xa0 of a global and walks the pointer list at +0x22c of that object. Entries count only if the dword at +0x70 is 1 and the dword at +0x78 is nonzero. For those, the vector from the owner's position (+0x44) to the entry's position (+0x10) is measured by 0x005c0960, and the first one under 20.0 is used. It then calls 0x00438eb0 with 1 and, if that returns nonzero, 0x00437d00. Finally 0x00437770 picks a direction from the entry position and the owner's vector at +0x50, and 0x0043b130 receives the position and that direction. The first match in list order wins, not the closest. Names are inferred from this behaviour.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

float VectorLength(const Vector* pVec);

class CExoDebug {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    T& GetAt(int nIndex);
};

class CAreaHazard {
public:
    unsigned char m_pad00[0x10];
    Vector m_vPosition;
    Vector& GetPosition() { return m_vPosition; }
    unsigned char m_pad1c[0x54];
    int m_nType;
    int m_nField74;
    int m_bActive;
};

class CArea {
public:
    unsigned char m_pad000[0x22c];
    CExoArrayList<CAreaHazard*> m_aHazards;
};

class CAreaManager {
public:
    CArea* GetCurrentArea();
};

class CGameRoot {
public:
    unsigned char m_pad00[0xa0];
    CAreaManager* m_pAreaManager;
};

extern CGameRoot* g_pGameRoot;

class CCreature {
public:
    unsigned char m_pad000[0x44];
    Vector m_vPosition;
    Vector& GetPosition() { return m_vPosition; }
    Vector m_vOrientation;
    unsigned char m_pad05c[0x5e8];
    int m_nCombatState;
};

class CCombatController {
public:
    unsigned int m_nField00;
    CCreature* m_pCreature;
    unsigned char m_pad08[0x34];
    float m_fReactionTime;
    unsigned char m_pad40[0xb0];
    int m_bEvading;

    int CanInterrupt(int bForce);
    void CancelCurrentAction();
    int GetRelativeDirection(Vector vTarget, Vector vForward, int bSideOnly);
    void StartEvade(Vector vTarget, int nDirection);
    int CheckNearbyHazard();
};

int CCombatController::CheckNearbyHazard() {
    int bResult = 0;
    if (m_pCreature->m_nCombatState == 1 && !m_bEvading && m_fReactionTime > 0.0f) {
        CArea* pArea = g_pGameRoot->m_pAreaManager->GetCurrentArea();
        Vector vDiff(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < pArea->m_aHazards.m_nNum; i++) {
            if (pArea->m_aHazards[i]->m_nType == 1 && pArea->m_aHazards[i]->m_bActive) {
                Vector vPosition = pArea->m_aHazards.GetAt(i)->GetPosition();
                vDiff = vPosition - m_pCreature->GetPosition();
                if (VectorLength(&vDiff) < 20.0f) {
                    bResult = 1;
                    if (CanInterrupt(1)) {
                        CancelCurrentAction();
                    }
                    StartEvade(vPosition, GetRelativeDirection(vPosition, m_pCreature->m_vOrientation, 0));
                    break;
                }
            }
        }
    }
    return bResult;
}

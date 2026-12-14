// Function: je_crt_004bbbb0
// Address:  0x004bbbb0 (470 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:41:34.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbbb0
/*
 * Notes:
 * Updates per-frame area hazard/trap proximity detection and NPC alert countdown state for a creature (CCreature).
 * 
 * Class & Fields (CCreature):
 * - vtable+0x28: virtual int IsPlayer() distinguishing player-controlled characters from NPCs.
 * - +0x44 m_vPosition: Vector world position.
 * - +0x644 m_bHazardAlerted: int flag set to 1 once the alert countdown expires while near an active hazard, or reset to 0 if no active hazard kept the creature alerted.
 * - +0x648 m_bCanDetectHazards: int flag enabling hazard scanning for non-player creatures.
 * - +0x654 m_nHazardAlertTimer: int countdown timer initialized to 165 (0xA5) frames before flagging m_bHazardAlerted.
 * 
 * Algorithm & Side Effects:
 * - Initializes local bFoundAlert = 0; only scans hazards when m_bCanDetectHazards != 0 or IsPlayer() returns non-zero.
 * - Retrieves the current CArea via g_pAppManager->m_pWorld->GetCurrentArea() (0x004246d0) and iterates over pArea->m_aHazards (+0x22C, bounds-checked with line 0x72b in exobase.h).
 * - Filters for hazards with m_nType (+0x70) == 1 where either IsPlayer() is true or m_bActive (+0x78) != 0.
 * - Computes vDiff = m_vPosition - hazard->m_vPosition and evaluates planar distance via VectorLength2D (0x005c09a0).
 * - If distance < 0.5f, triggers the hazard on this creature via CHazard::TriggerOnCreature (0x00458420).
 * - Otherwise, for NPCs (!IsPlayer()) encountering an active hazard (bActive == 1), marks bFoundAlert = 1, starts the 165-frame alert timer if both timer and alerted flag are 0 (or decrements the timer while > 0), and sets m_bHazardAlerted = 1 when the timer reaches 0.
 * - After the scan, clears m_bHazardAlerted = 0 if bFoundAlert remained 0.
 * 
 * Compiler Codegen Notes:
 * - Inline Vector operator- returning Vector(...) by constructor emits the exact 0x10-byte stack frame and z/y/x x87 subtraction order before pushing &vDiff.
 */

struct CExoAssert {
    void Fail(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssert* m_pAssert;
};

extern CExoBase* g_pExoBase;

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" float VectorLength2D(const Vector* pVec);

class CCreature;

struct CHazard {
    unsigned char m_pad00[0x10];
    Vector m_vPosition; // +0x10
    unsigned char m_pad1C[0x54];
    int m_nType;        // +0x70
    unsigned char m_pad74[0x04];
    int m_bActive;      // +0x78

    void TriggerOnCreature(CCreature* pCreature);
};

struct CHazardArray {
    int m_nCount;
    int m_nCapacity;
    CHazard** m_pElements;

    inline CHazard*& At(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssert->Fail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CArea {
    unsigned char m_pad00[0x22C];
    CHazardArray m_aHazards; // +0x22C
};

struct CWorld {
    CArea* GetCurrentArea();
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CCreature {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsPlayer();          // +0x28

    unsigned char m_pad04[0x40];
    Vector m_vPosition;              // +0x44
    unsigned char m_pad50[0x5F4];
    int m_bHazardAlerted;            // +0x644
    int m_bCanDetectHazards;         // +0x648
    unsigned char m_pad64C[0x08];
    int m_nHazardAlertTimer;         // +0x654

    void UpdateHazardDetection();
};

void CCreature::UpdateHazardDetection() {
    int bFoundAlert = 0;

    if (m_bCanDetectHazards != 0 || IsPlayer()) {
        CArea* pArea = g_pAppManager->m_pWorld->GetCurrentArea();
        for (int i = 0; i < pArea->m_aHazards.m_nCount; ++i) {
            if (pArea->m_aHazards.At(i)->m_nType == 1) {
                int bActive = pArea->m_aHazards.At(i)->m_bActive;
                if (IsPlayer() || bActive != 0) {
                    Vector vDiff = m_vPosition - pArea->m_aHazards.At(i)->m_vPosition;
                    if (VectorLength2D(&vDiff) < 0.5f) {
                        pArea->m_aHazards.At(i)->TriggerOnCreature(this);
                    } else if (!IsPlayer() && bActive == 1) {
                        bFoundAlert = 1;
                        if (m_nHazardAlertTimer == 0 && m_bHazardAlerted == 0) {
                            m_nHazardAlertTimer = 165;
                        } else if (m_nHazardAlertTimer > 0) {
                            --m_nHazardAlertTimer;
                        }
                        if (m_nHazardAlertTimer == 0) {
                            m_bHazardAlerted = 1;
                        }
                    }
                }
            }
        }
    }

    if (!bFoundAlert) {
        m_bHazardAlerted = 0;
    }
}

// Function: je_crt_0053f160
// Address:  0x0053f160 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:55:53.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f160
/*
 * Notes:
 * GUI confirm handler, __thiscall with two stack arguments (control, event id) and ret 8. The control argument is never read. It reacts to event id 1 and to a message identified by the address of a global, and ignores everything else. On a match it calls 0x0051bf00 on the object at +0x28 with 0xb, then sets the dword at +0x456c to 1. If the +0x28 pointer is non-null and its virtual slot 0 returns an object, it calls slot 0 again and invokes 0x0055d840 on the result with (0, 0, 2.0f, zero vector), the vector being passed by value. The +0x28 pointer is dereferenced by the first call before the later null check, so that check does not protect the earlier call. The meaning of the two integer arguments is not known from this listing. Class, method and member names are inferred and not recovered symbols.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CAurObject {
public:
    void SetMotion(int nA, int nB, float fScale, Vector vPos);
};

class CGuiScene {
public:
    virtual CAurObject* GetObject();
    void PlayGuiSound(int nSound);
};

extern int g_msgConfirm;

class CGuiPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiScene* m_pScene;
    unsigned char m_pad2c[0x4540];
    int m_bClosing;

    void HandleConfirm(void* pControl, int nEvent);
};

void CGuiPanel::HandleConfirm(void* pControl, int nEvent) {
    if (nEvent == 1 || nEvent == (int)&g_msgConfirm) {
        m_pScene->PlayGuiSound(0xb);
        m_bClosing = 1;
        if (m_pScene && m_pScene->GetObject()) {
            m_pScene->GetObject()->SetMotion(0, 0, 2.0f, Vector(0.0f, 0.0f, 0.0f));
        }
    }
}

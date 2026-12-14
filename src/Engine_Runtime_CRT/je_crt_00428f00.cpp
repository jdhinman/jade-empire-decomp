// Function: je_crt_00428f00
// Address:  0x00428f00 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:29.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00428f00
/*
 * Notes:
 * Per-frame update for the world/cutscene camera override subsystem (CWorld::UpdateCameraOverride), updating active camera effects, animation-driven Z-height, target look-at tracking, override expiration, creature camera-lock decrement, and HUD overlay controller.
 * 
 * Class & Layout (CWorld):
 * - +0x120 m_pEffectMgr: CEffectManager* updated unconditionally when non-null via CEffectManager::Update (0x00683e20).
 * - +0x124 m_pCamera: CCamera* (GetCameraImpl at vtable+0x04, GetForwardVector at vtable+0x34, SetHeight at vtable+0x54).
 * - +0x1E4 m_pFocusCreature: CCreature* (GetState at vtable+0x7C, returning CCreatureState with unsigned lock count m_nLockCount at +0x90).
 * - +0x1EC m_nActiveOverrideCount: uint32; skips override processing when 0.
 * - +0x204 m_pTargetObject: CTargetObject* (GetPosition at vtable+0xAC).
 * - +0x208 m_pAnimNode: CAnimNode* (GetWorldTransform at vtable+0x0C).
 * - +0x218 m_fOverrideTimer: float remaining override duration in seconds.
 * - +0x21C m_bCameraLocked: int flag tracking whether m_pFocusCreature has an active lock increment.
 * - +0x310 m_pOverlayController: COverlayController* updated via UpdateForCreature (0x004521d0).
 * 
 * Algorithm & Side Effects:
 * - While m_fOverrideTimer > 0.0f:
 *   - If m_pAnimNode is set, queries its world transform into (vPos, qRot) and sets camera Z-up height via m_pCamera->SetHeight(vPos.z).
 *   - If m_pTargetObject is set, sets the camera scene node look-at target (vtable+0x40) to m_pCamera->GetForwardVector() * 10.0f + m_pTargetObject->GetPosition().
 *   - Subtracts g_pAppManager->m_fDeltaTime (+0x20 on 0x0076c924) from m_fOverrideTimer.
 * - When m_fOverrideTimer <= 0.0f:
 *   - If m_bCameraLocked is non-zero, clears it and decrements m_pFocusCreature->GetState()->m_nLockCount by 1 with unsigned clamping at 0.
 *   - Zeroes m_fOverrideTimer and calls ClearCameraOverride (0x00424920).
 * - Finally updates m_pOverlayController with m_pFocusCreature if present.
 * 
 * Compiler Codegen Notes:
 * - Passing m_pCamera->GetForwardVector() * 10.0f + m_pTargetObject->GetPosition() as a single temporary expression reproduces the exact 0x34-byte stack frame and direct fadd DWORD PTR [eax+offset] instructions.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline Vector operator*(const Vector& a, float s) {
    return Vector(a.x * s, a.y * s, a.z * s);
}

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CEffectManager {
    void Update();
};

struct CAnimNode {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void GetWorldTransform(Vector* pPos, Quaternion* pRot); // +0x0C
};

struct CCameraSceneNode {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void SetLookAtTarget(Vector vTarget); // +0x40
};

struct CCameraImpl {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual void VFunc83();
    virtual void VFunc84();
    virtual void VFunc85();
    virtual void VFunc86();
    virtual void VFunc87();
    virtual void VFunc88();
    virtual void VFunc89();
    virtual void VFunc90();
    virtual void VFunc91();
    virtual void VFunc92();
    virtual void VFunc93();
    virtual void VFunc94();
    virtual void VFunc95();
    virtual CCameraSceneNode* GetSceneNode(); // +0x180
};

struct CCamera {
    virtual void VFunc00();
    virtual CCameraImpl* GetCameraImpl(); // +0x04
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual Vector GetForwardVector();    // +0x34
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void SetHeight(float fHeight); // +0x54
};

struct CTargetObject {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual Vector GetPosition(); // +0xAC
};

struct CCreatureState {
    unsigned char m_pad00[0x90];
    unsigned int m_nLockCount;
};

struct CCreature {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CCreatureState* GetState(); // +0x7C
};

struct COverlayController {
    void UpdateForCreature(CCreature* pCreature);
};

struct CAppManager {
    unsigned char m_pad00[0x20];
    float m_fDeltaTime;
};

extern CAppManager* g_pAppManager;

class CWorld {
public:
    unsigned char m_pad00[0x120];
    CEffectManager* m_pEffectMgr;        // +0x120
    CCamera* m_pCamera;                  // +0x124
    unsigned char m_pad128[0xBC];
    CCreature* m_pFocusCreature;         // +0x1E4
    unsigned char m_pad1E8[0x04];
    unsigned int m_nActiveOverrideCount; // +0x1EC
    unsigned char m_pad1F0[0x14];
    CTargetObject* m_pTargetObject;      // +0x204
    CAnimNode* m_pAnimNode;              // +0x208
    unsigned char m_pad20C[0x0C];
    float m_fOverrideTimer;              // +0x218
    int m_bCameraLocked;                 // +0x21C
    unsigned char m_pad220[0xF0];
    COverlayController* m_pOverlayController; // +0x310

    void ClearCameraOverride();
    void UpdateCameraOverride();
};

void CWorld::UpdateCameraOverride() {
    if (m_pEffectMgr) {
        m_pEffectMgr->Update();
    }

    if (m_nActiveOverrideCount > 0) {
        if (m_fOverrideTimer > 0.0f) {
            if (m_pAnimNode) {
                Vector vPos;
                Quaternion qRot;
                m_pAnimNode->GetWorldTransform(&vPos, &qRot);
                m_pCamera->SetHeight(vPos.z);
            }

            if (m_pTargetObject) {
                CCameraSceneNode* pCamNode = m_pCamera->GetCameraImpl()->GetSceneNode();
                pCamNode->SetLookAtTarget(m_pCamera->GetForwardVector() * 10.0f + m_pTargetObject->GetPosition());
            }

            m_fOverrideTimer -= g_pAppManager->m_fDeltaTime;
        }

        if (m_fOverrideTimer <= 0.0f) {
            if (m_bCameraLocked) {
                m_bCameraLocked = 0;
                if (m_pFocusCreature) {
                    CCreatureState* pState = m_pFocusCreature->GetState();
                    unsigned int nDec = (pState->m_nLockCount < 1) ? pState->m_nLockCount : 1;
                    pState->m_nLockCount -= nDec;
                }
            }
            m_fOverrideTimer = 0.0f;
            ClearCameraOverride();
        }

        if (m_pOverlayController) {
            m_pOverlayController->UpdateForCreature(m_pFocusCreature);
        }
    }
}

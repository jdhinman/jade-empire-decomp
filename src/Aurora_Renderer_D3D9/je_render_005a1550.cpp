// Function: je_render_005a1550
// Address:  0x005a1550 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:53:24.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1550
/*
 * Notes:
 * CAurAnimController::SetOverrideEnabled toggles the transform override state on an Aurora animation controller node. Parameters: implicit this pointer in ecx (CAurAnimController*) and integer flag bEnable. When bEnable is non-zero and m_nOverrideState (offset 0x120) is currently negative (disabled), the method initializes the override snapshot by copying the 12-byte m_vBasePos (offset 0x78) into m_vOverridePos (offset 0xb0), setting m_nOverrideState to 0 (active), and copying the 16-byte m_qBaseRot (offset 0x84) into m_qOverrideRot (offset 0xe0). In all other cases (either disabling override or calling enable while already active), it resets m_nOverrideState to -1 without touching the cached transform fields. The function has no external calls and uses only a single callee-saved push esi inside the active branch.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;
};

struct CAurAnimController {
    unsigned int m_pad00[30];
    SVector3 m_vBasePos;
    SQuaternion m_qBaseRot;
    unsigned int m_pad94[7];
    SVector3 m_vOverridePos;
    unsigned int m_padBC[9];
    SQuaternion m_qOverrideRot;
    unsigned int m_padF0[12];
    int m_nOverrideState;

    void SetOverrideEnabled(int bEnable);
};

void CAurAnimController::SetOverrideEnabled(int bEnable) {
    if (bEnable != 0 && m_nOverrideState < 0) {
        m_vOverridePos = m_vBasePos;
        m_nOverrideState = 0;
        m_qOverrideRot = m_qBaseRot;
    } else {
        m_nOverrideState = -1;
    }
}

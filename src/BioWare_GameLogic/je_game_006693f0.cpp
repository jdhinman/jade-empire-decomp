// Function: je_game_006693f0
// Address:  0x006693f0 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:39:45.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006693f0
/*
 * Notes:
 * CSoundSystem::SetListenerOrientation updates the 3D audio listener's forward and up orientation vectors when the audio system is initialized (m_bInitialized at +0x260 is non-zero). It compares the incoming by-value SVector3 arguments (vForward and vUp) against the cached listener orientation vectors m_vForward (+0x274) and m_vUp (+0x280) via VectorsEqual; if both match, the function returns early without touching the audio backend. Otherwise, it stores the new orientation vectors into m_vForward and m_vUp, prepares temporary copies of m_vPosition (+0x268), a zero velocity vector (0, 0, 0), vForward, and vUp, and invokes the cdecl backend entry SetAudioListener3D with three double-precision 1.0 unit scale factors (0x48-byte argument block cleaned by add esp, 0x48).
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SAudioVec {
    float x;
    float y;
    float z;

    SAudioVec(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

int VectorsEqual(const SVector3* pA, const SVector3* pB);
void SetAudioListener3D(SAudioVec vPosition, SAudioVec vVelocity, SAudioVec vForward, SAudioVec vUp, double dScaleX, double dScaleY, double dScaleZ);

struct CSoundSystem {
    unsigned int m_pad00[152];
    int m_bInitialized;
    unsigned int m_pad264;
    SVector3 m_vPosition;
    SVector3 m_vForward;
    SVector3 m_vUp;

    void SetListenerOrientation(SVector3 vForward, SVector3 vUp);
};

void CSoundSystem::SetListenerOrientation(SVector3 vForward, SVector3 vUp) {
    if (m_bInitialized != 0) {
        if (!VectorsEqual(&vForward, &m_vForward) || !VectorsEqual(&m_vUp, &vUp)) {
            m_vForward = vForward;
            m_vUp = vUp;
            SAudioVec aPos(m_vPosition.x, m_vPosition.y, m_vPosition.z);
            SAudioVec aFwd(vForward.x, vForward.y, vForward.z);
            SAudioVec aUp(vUp.x, vUp.y, vUp.z);
            SetAudioListener3D(aPos, SAudioVec(0.0f, 0.0f, 0.0f), aFwd, aUp, 1.0, 1.0, 1.0);
        }
    }
}

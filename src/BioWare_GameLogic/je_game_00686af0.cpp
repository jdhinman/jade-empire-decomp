// Function: je_game_00686af0
// Address:  0x00686af0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:18:21.631Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686af0
/*
 * Notes:
 * Initializes a directional 3D audio channel instance in the Aurora sound engine (CAudioDirectionalChannel::InitDirectionalChannel, __thiscall, 4 stack parameters, returns int status). First delegates common voice setup to CAudioBaseChannel::InitChannel(pSoundDef, nFlags, nChannelGroup, nFadeMode) and retains its integer success status to return at exit. It then resets the playback stream offset m_nStreamOffset at offset +0xf4 to zero and caches the channel scheduling priority m_nPriority at offset +0xf8 directly from pSoundDef->m_nPriority at offset +0xc of the sound definition descriptor. Finally, it assigns a default unit Y-axis orientation vector SVector3(0.0f, 1.0f, 0.0f) into m_vOrientation at offset +0x40..+0x48 so directional attenuation starts facing forward until updated by the spatializer. Edge cases: pSoundDef must be non-null since m_nPriority is dereferenced unconditionally after InitChannel returns. Compiler notes: MSVC 7.1 reserves 12 stack bytes for the temporary SVector3 constructed inline, stores the IEEE-754 immediates 0.0f, 1.0f (0x3f800000), and 0.0f into the stack temporary, and copies the three dwords into m_vOrientation via esi+0x40.
 */

struct SVector3 {
    float m_fX;
    float m_fY;
    float m_fZ;

    SVector3(float fX, float fY, float fZ) {
        m_fX = fX;
        m_fY = fY;
        m_fZ = fZ;
    }
};

struct CAudioSoundDef {
    int m_nPad00[3];
    int m_nPriority;
};

class CAudioBaseChannel {
public:
    int InitChannel(CAudioSoundDef* pSoundDef, int nFlags, int nChannelGroup, int nFadeMode);
};

class CAudioDirectionalChannel : public CAudioBaseChannel {
public:
    int m_nPad00[16];
    SVector3 m_vOrientation;
    int m_nPad4C[42];
    int m_nStreamOffset;
    int m_nPriority;

    int InitDirectionalChannel(CAudioSoundDef* pSoundDef, int nFlags, int nChannelGroup, int nFadeMode);
};

int CAudioDirectionalChannel::InitDirectionalChannel(CAudioSoundDef* pSoundDef, int nFlags, int nChannelGroup, int nFadeMode) {
    int nResult = InitChannel(pSoundDef, nFlags, nChannelGroup, nFadeMode);
    m_nStreamOffset = 0;
    m_nPriority = pSoundDef->m_nPriority;
    m_vOrientation = SVector3(0.0f, 1.0f, 0.0f);
    return nResult;
}

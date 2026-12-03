// Function: je_audio_004b5de0
// Address:  0x004b5de0 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:44:32.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_004b5de0
/*
 * Notes:
 * Purpose: this is the GFF attenuation-loading step for a Vorbis-decoded sound source in Jade Empire SE. When the engine instantiates or reloads a sound resource it hands the object a parsed GFF node; the function first runs the shared/common field parser (je_game_004d8540) over that node, bails out returning 0 if the node is missing or unreadable, then reads exactly two named FLOAT properties from the node - stored at this+0x40 and this+0x44. In the audio subsystem those two floats are the distance-attenuation pair for the emitter: the near/full-volume radius and the far/cutoff radius that the 3D panning code uses to scale volume by listener distance. Because they come out of the generic GFF float reader, a bad or mistyped field silently yields the 0.0f default while leaving the success flag at 0 - the caller can detect that through bSuccess rather than through the return value.
 * 
 * Inputs/outputs: ECX = CVorbisSoundSource* this; stack = CResGFF* pGff then CResStruct* pStruct. Returns 1 on success (fields written), 0 when the common parser rejects the node. Writes two floats at this+0x40 and this+0x44; also clobbers the caller-supplied bSuccess int32 through the reference (starts at 1, becomes 0 if either read misses or hits a non-FLOAT field - the helper also fires an assert through g_pAssertSystem->logger->Report in that case).
 * 
 * Invariants and edge cases: the early return path leaves this+0x40/+0x44 untouched, so a failed load must not leave half-written attenuation state - callers should treat a 0 return as "the object's previous values still stand". The function is not reentrant-safe to call twice in a row with different nodes without re-initialising, since both reads share one bSuccess flag: the second read's flag overwrites the first's, so only the last field's validity survives. There is no bounds or null check on pGff or pStruct inside this function - that validation lives in ParseCommonFields and in ReadFieldFLOAT, so passing a null pStruct here is safe only because the inner helper checks it (it writes bSuccess=0 and returns the default).
 * 
 * Engine role and modding hooks: to widen or narrow a sound's audible range, patch the GFF field these two reads resolve (the labels are literal strings in the binary at the dir32 pushes, so they are visible in IDA's string list) or simply post-process the two floats after this call returns - they are plain IEEE-754 floats at fixed offsets +0x40/+0x44 of the sound-source object, which makes them an easy target for a runtime hook. Recompiling this function requires je_common.h plus a declaration of the two helpers; note that the struct layout must keep the Vorbis source's own members below +0x40 untouched, since the audio code reads other offsets in the same object. The compiler idiom worth remembering for anyone extending it: both GFF reads reuse one stack slot for the success flag with a recomputed lea, which is why adding a third float read in the middle would change register allocation for the remaining ones and break a byte-exact rebuild.
 */

// Audio_Vorbis_Sound.cpp
// CVorbisSoundSource::LoadAttenuationFromGFF - pulls the two FLOAT
// attenuation properties out of a GFF node through the shared
// CResGFF::ReadFieldFLOAT helper.

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger* logger;
};

extern AssertSystem* g_pAssertSystem;
extern const char g_szAssertFile[];

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResStruct;

struct CResGFF {
    uint32_t m_unk00;
    uint32_t m_unk04;
    AssertLogger* m_logger;

    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldID);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szFieldID, int32_t& bSuccess, float fDefault);
};

struct CVorbisSoundSource {
    uint32_t m_vtbl;
    char m_pad04[0x3c];
    float m_flt40;   // +0x40
    float m_flt44;   // +0x44
    char m_pad48[0x100];

    uint32_t ParseCommonFields(CResGFF* pGff, CResStruct* pStruct);
    uint32_t LoadAttenuationFromGFF(CResGFF* pGff, CResStruct* pStruct);
};

uint32_t CVorbisSoundSource::LoadAttenuationFromGFF(CResGFF* pGff, CResStruct* pStruct) {
    int32_t bOk = 1;

    if (this->ParseCommonFields(pGff, pStruct) == 0)
        return 0;

    m_flt40 = pGff->ReadFieldFLOAT(pStruct, "f40", bOk, 0.0f);
    m_flt44 = pGff->ReadFieldFLOAT(pStruct, "f44", bOk, 0.0f);
    return 1;
}

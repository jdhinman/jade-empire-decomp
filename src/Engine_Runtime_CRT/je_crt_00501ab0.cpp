// Function: je_crt_00501ab0
// Address:  0x00501ab0 (754 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:57:07.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501ab0
/*
 * Notes:
 * Subsystem & Role:
 * CCrustEffect::Init2DAColumns (ccrusteffect.cpp) initializes the static cached column-index globals used throughout the visual crust/VFX effect system when reading rows from visualeffects.2da (2DA ID 7) and the amplitude/blend effect table (2DA ID 0x6e / 110).
 * 
 * Parameters & Key Offsets:
 * - Static void function with no parameters (cdecl).
 * - Reads g_pRules->m_p2DAManager (+0x00) to fetch C2DA pointers via Get2DA(7) and Get2DA(0x6e).
 * - C2DA::GetColumnIndex(const CExoString&) resolves each column header string to an integer column index stored into 13 consecutive static 32-bit globals (0x76ca78..0x76caa8).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves 2DA table 7 (visualeffects.2da) and caches 11 column indices: "Model", "RumblePattern", "RumbleCutOff", "RumbleRadius", "ShakeType", "ShakeDelay", "ShakeDuration", "Sound", "AmpEffect", "OrientWithGround", and "LowGoreModel" (used by CCrustEffect::Create for low-gore model substitution).
 * 2. Retrieves 2DA table 0x6e (110) and caches 2 column indices: "File" and "BlendTime".
 * 3. Straight-line initialization with no branches; assumes both 2DA tables are loaded and valid in the global 2DA manager.
 * 
 * Compiler Codegen Notes:
 * Each GetColumnIndex(const char*) call constructs a 12-byte temporary CExoString on the stack guarded by its own SEH unwind state (states 0..12, resetting to -1 via edi = 0xffffffff after each call). MSVC 7.1 allocates a 0x18-byte frame (two 12-byte CExoString slots), reusing slot [esp+0x8] for the first 12 temporaries and placing the 13th ("BlendTime") at [esp+0x14], matching all 181 instructions byte-for-byte.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nHash;

    CExoString(const char* szStr);
    ~CExoString();
};

struct C2DA {
    int GetColumnIndex(const CExoString& sColName);
};

struct C2DAManager {
    C2DA* Get2DA(int nTableId);
};

struct CRulesManager {
    C2DAManager* m_p2DAManager;
};

extern CRulesManager* g_pRules;

extern int g_nModelCol;
extern int g_nRumblePatternCol;
extern int g_nRumbleCutOffCol;
extern int g_nRumbleRadiusCol;
extern int g_nShakeTypeCol;
extern int g_nShakeDelayCol;
extern int g_nShakeDurationCol;
extern int g_nSoundCol;
extern int g_nAmpEffectCol;
extern int g_nOrientWithGroundCol;
extern int g_nLowGoreModelCol;
extern int g_nFileCol;
extern int g_nBlendTimeCol;

struct CCrustEffect {
    static void Init2DAColumns();
};

void CCrustEffect::Init2DAColumns() {
    C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(7);
    g_nModelCol = p2DA->GetColumnIndex("Model");
    g_nRumblePatternCol = p2DA->GetColumnIndex("RumblePattern");
    g_nRumbleCutOffCol = p2DA->GetColumnIndex("RumbleCutOff");
    g_nRumbleRadiusCol = p2DA->GetColumnIndex("RumbleRadius");
    g_nShakeTypeCol = p2DA->GetColumnIndex("ShakeType");
    g_nShakeDelayCol = p2DA->GetColumnIndex("ShakeDelay");
    g_nShakeDurationCol = p2DA->GetColumnIndex("ShakeDuration");
    g_nSoundCol = p2DA->GetColumnIndex("Sound");
    g_nAmpEffectCol = p2DA->GetColumnIndex("AmpEffect");
    g_nOrientWithGroundCol = p2DA->GetColumnIndex("OrientWithGround");
    g_nLowGoreModelCol = p2DA->GetColumnIndex("LowGoreModel");

    p2DA = g_pRules->m_p2DAManager->Get2DA(0x6e);
    g_nFileCol = p2DA->GetColumnIndex("File");
    g_nBlendTimeCol = p2DA->GetColumnIndex("BlendTime");
}

// Function: je_anim_004a79a0
// Address:  0x004a79a0 (813 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:03:17.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a79a0
/*
 * Notes:
 * Implements CResPlaceable::LoadTemplate (0x004a79a0, 813 bytes), the GFF placeable blueprint loader (deriving from CResGFF) that populates placeable appearance, dialog, audio, health, interaction flags, and all 11 script event bindings.
 * 
 * Parameters & Key Struct Layout:
 * - this (CResPlaceable*, inherits from CResGFF):
 *   - CResGFF::m_bLoaded (+0x94)
 *   - uint32_t m_nAppearanceType (+0xa0)
 *   - CObjectScriptTable m_scripts (+0xa4, 0x78 bytes)
 *   - CResRef m_resConversation (+0x11c, 16 bytes)
 *   - CResRef m_resSoundAppType (+0x12c, 16 bytes)
 *   - int32_t m_nHitPoints (+0x13c)
 *   - CExoString m_sSoundCue (+0x140, 12 bytes)
 *   - int32_t m_bIndestructible (+0x14c)
 *   - int32_t m_bDisableAutoUse (+0x150)
 * - nParam (int32_t): unused flag parameter (ret 0x4).
 * - Local CResStruct (4-byte index initialized to -1), CExoString sTemp (SEH state 0), and int32_t bSuccess (initialized to 1).
 * 
 * Algorithm & Side Effects:
 * 1. Validates m_bLoaded != 0 and fetches the GFF root struct via GetTopLevelStruct(&rootStruct); returns 0 if either fails.
 * 2. Reads "AppearanceType" (DWORD, default 0xffffffff), "Conversation" (CResRef, default ""), "SoundAppType" (CResRef, default ""), "HitPoints" (INT, default 0), "SoundCue" (CExoString, default ""), "Indestructible" (BYTE, default 0), and "DisableAutoUse" (BYTE, default 0).
 * 3. Looks up the nested "Scripts" struct via GetStructFromStruct(&scriptStruct, &rootStruct, "Scripts"); returns 0 if missing.
 * 4. Loads 11 placeable event scripts into m_scripts via LoadScript(nEventId, this, &scriptStruct, szName): OnDamaged (4), OnDeath (5), OnDisarm (6), OnHeartBeat (0), OnUserDefined (3), OnClicked (7), OnActivate (14), OnOpen (9), OnClose (10), OnUse (25), and OnStateChange (27), assigning each result to bSuccess, and returns 1.
 * 
 * Compiler Codegen Notes:
 * - Default-argument empty-string conversions on ReadFieldCResRef/ReadFieldCExoString plus 12-byte CExoString and 4-dword CResRef (avoiding /GS array cookie) reproduce the exact 0x48 frame, 3-state SEH unwind table, shrink-wrapped edi push/pop, and 245/245 instructions on the first compile.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

struct CResRef {
    int32_t m_nData[4];

    CResRef();
    CResRef(const char* szStr);
    CResRef operator=(const CResRef& resOther);
};

struct CResStruct {
    int32_t m_nIndex;

    inline CResStruct() : m_nIndex(-1) {}
};

struct CResGFF {
    unsigned char m_pad00[0x94];
    int32_t m_bLoaded; // +0x94

    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* szField);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint8_t nDefault);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, int32_t nDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, const CResRef& resDefault = "");
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, const CExoString& sDefault = "");
};

struct CObjectScriptTable {
    unsigned char m_data[0x78];

    int32_t LoadScript(int32_t nEventId, CResGFF* pRes, CResStruct* pStruct, const char* szField);
};

struct CResPlaceable : public CResGFF {
    unsigned char m_pad98[0x08];
    uint32_t m_nAppearanceType;   // +0xa0
    CObjectScriptTable m_scripts; // +0xa4 (+0xa4..+0x11b)
    CResRef m_resConversation;    // +0x11c
    CResRef m_resSoundAppType;    // +0x12c
    int32_t m_nHitPoints;         // +0x13c
    CExoString m_sSoundCue;       // +0x140
    int32_t m_bIndestructible;    // +0x14c
    int32_t m_bDisableAutoUse;    // +0x150

    int32_t LoadTemplate(int32_t nParam);
};

int32_t CResPlaceable::LoadTemplate(int32_t nParam) {
    CExoString sTemp;
    int32_t bSuccess = 1;
    CResStruct rootStruct;
    CResStruct scriptStruct;

    if (!m_bLoaded) {
        return 0;
    }
    if (!GetTopLevelStruct(&rootStruct)) {
        return 0;
    }

    m_nAppearanceType = ReadFieldDWORD(&rootStruct, "AppearanceType", &bSuccess, 0xffffffff);
    m_resConversation = ReadFieldCResRef(&rootStruct, "Conversation", &bSuccess);
    m_resSoundAppType = ReadFieldCResRef(&rootStruct, "SoundAppType", &bSuccess);
    m_nHitPoints = ReadFieldINT(&rootStruct, "HitPoints", &bSuccess, 0);
    m_sSoundCue = ReadFieldCExoString(&rootStruct, "SoundCue", &bSuccess);
    m_bIndestructible = ReadFieldBYTE(&rootStruct, "Indestructible", &bSuccess, 0);
    m_bDisableAutoUse = ReadFieldBYTE(&rootStruct, "DisableAutoUse", &bSuccess, 0);

    if (!GetStructFromStruct(&scriptStruct, &rootStruct, "Scripts")) {
        return 0;
    }

    bSuccess = m_scripts.LoadScript(4, this, &scriptStruct, "OnDamaged");
    bSuccess = m_scripts.LoadScript(5, this, &scriptStruct, "OnDeath");
    bSuccess = m_scripts.LoadScript(6, this, &scriptStruct, "OnDisarm");
    bSuccess = m_scripts.LoadScript(0, this, &scriptStruct, "OnHeartBeat");
    bSuccess = m_scripts.LoadScript(3, this, &scriptStruct, "OnUserDefined");
    bSuccess = m_scripts.LoadScript(7, this, &scriptStruct, "OnClicked");
    bSuccess = m_scripts.LoadScript(0xe, this, &scriptStruct, "OnActivate");
    bSuccess = m_scripts.LoadScript(9, this, &scriptStruct, "OnOpen");
    bSuccess = m_scripts.LoadScript(0xa, this, &scriptStruct, "OnClose");
    bSuccess = m_scripts.LoadScript(0x19, this, &scriptStruct, "OnUse");
    bSuccess = m_scripts.LoadScript(0x1b, this, &scriptStruct, "OnStateChange");

    return 1;
}

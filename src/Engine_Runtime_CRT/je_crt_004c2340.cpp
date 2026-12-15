// Function: je_crt_004c2340
// Address:  0x004c2340 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:47:10.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c2340
/*
 * Notes:
 * CSWCreature::CheckStuntSupermodel(const CExoString& sStuntModel, CAurModelInstance* pHeadModel, int bPrintWarning) verifies that a creature's head model inherits from the same Aurora supermodel as a requested stunt animation model before applying the stunt.
 * 
 * Parameters & Layout:
 * - `this` (ECX/ESI): `CSWCreature` with 12-byte `CExoString m_sName` at +0x20 and `CCreatureAnimState m_AnimState` at +0x678.
 * - `sStuntModel` ([esp+0x28], EDI): `const CExoString&` naming the stunt model to look up via `FindAuroraModel`.
 * - `pHeadModel` ([esp+0x2c]): `CAurModelInstance*` pointing to `CAurModel* m_pModel` at +0x44; each `CAurModel` links to its parent `CAurModel* m_pSuperModel` at +0x64.
 * - `bPrintWarning` ([esp+0x30]): Non-zero enables on-screen debug banner and log-file diagnostics on mismatch.
 * 
 * Algorithm & Side Effects:
 * 1. Looks up `pStuntModel = FindAuroraModel(sStuntModel.CStr())`; if null, returns 0 via the tail epilogue.
 * 2. Walks `pHeadModel->m_pModel->m_pSuperModel` through the `m_pSuperModel` parent chain, setting `bMatch = 1` and breaking if `pStuntModel->m_pSuperModel` is encountered.
 * 3. On mismatch (`!bMatch`), checks `!m_AnimState.HasState(0x1d)` and triggers fallback `PlayAnimation(0x10, 0, -1, 2.0f)` if absent.
 * 4. If `bPrintWarning` is non-zero, formats `"HEAD %s loading stunt model %s. Supermodels don't match!"` into a local `CExoString`, displays it framed by asterisk banners via `PrintScreenDebug(..., 3, 4..8, 10.0f)`, and logs it via `g_pExoBase->m_pExoDebug->WriteToLogFile`.
 * 5. Returns `bMatch`.
 * 
 * Codegen Notes:
 * Wrapping the body in `if (pStuntModel) { ... return bMatch; } return 0;` places the null-model `xor eax, eax` epilogue at the function tail and matches all 116 instructions with the exact 0x0c-byte SEH frame.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString();
    ~CExoString();
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

class CExoDebug {
public:
    void WriteToLogFile(const char* szFmt, ...);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CAurModel {
    unsigned char m_pad00[0x64];
    CAurModel* m_pSuperModel;
};

struct CAurModelInstance {
    unsigned char m_pad00[0x44];
    CAurModel* m_pModel;
};

extern "C" {
    CAurModel* FindAuroraModel(const char* szModelName);
    void PrintScreenDebug(const char* szText, int nCol, int nRow, float fDuration);
}

class CCreatureAnimState {
public:
    int HasState(int nState);
};

class CSWCreature {
public:
    unsigned char m_pad000[0x20];
    CExoString m_sName;                 // +0x20
    unsigned char m_pad02c[0x64c];
    CCreatureAnimState m_AnimState;     // +0x678

    void PlayAnimation(int nAnim, int bLoop, int nDuration, float fSpeed);
    int CheckStuntSupermodel(const CExoString& sStuntModel, CAurModelInstance* pHeadModel, int bPrintWarning);
};

int CSWCreature::CheckStuntSupermodel(const CExoString& sStuntModel, CAurModelInstance* pHeadModel, int bPrintWarning) {
    CAurModel* pStuntModel = FindAuroraModel(sStuntModel.CStr());
    if (pStuntModel) {
        int bMatch = 0;
        CAurModel* pStuntSuper = pStuntModel->m_pSuperModel;
        CAurModel* pHeadSuper = pHeadModel->m_pModel->m_pSuperModel;
        while (pHeadSuper) {
            if (pStuntSuper == pHeadSuper) {
                bMatch = 1;
                break;
            }
            pHeadSuper = pHeadSuper->m_pSuperModel;
        }

        if (!bMatch) {
            if (!m_AnimState.HasState(0x1d)) {
                PlayAnimation(0x10, 0, -1, 2.0f);
            }

            if (bPrintWarning) {
                PrintScreenDebug("************************************************", 3, 4, 10.0f);
                PrintScreenDebug("************************************************", 3, 5, 10.0f);
                CExoString sMsg;
                sMsg.Format("HEAD %s loading stunt model %s. Supermodels don't match!", m_sName.CStr(), sStuntModel.CStr());
                PrintScreenDebug(sMsg.CStr(), 3, 6, 10.0f);
                CExoDebug* pDebug = g_pExoBase->m_pExoDebug;
                pDebug->WriteToLogFile(sMsg.CStr());
                PrintScreenDebug("************************************************", 3, 7, 10.0f);
                PrintScreenDebug("************************************************", 3, 8, 10.0f);
            }
        }

        return bMatch;
    }

    return 0;
}

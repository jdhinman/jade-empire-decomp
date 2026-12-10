// Function: je_game_00478000
// Address:  0x00478000 (1014 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:00:42.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00478000
/*
 * Notes:
 * CStateMachineGff::LoadStateMachine (VA 0x00478000, 1,014 bytes, BioWare_GameLogic.cpp) deserializes a finite state machine definition (state names, input names, transition matrix, per-state sound indices, and machine class ID) from a loaded GFF resource into the embedded CStateMachine member at offset +0xA0.
 * 
 * Parameters and key structures:
 * - __thiscall on CStateMachineGff (this in EDI) taking one unused 4-byte stack argument (ret 0x4).
 * - Key fields: m_pGffData (+0x94, checked non-null before reading), m_Machine (+0xA0, CStateMachine), and m_nMachineClass (+0xC0).
 * - /GS-protected SEH frame (sub esp, 0x4C) holding local CExoStringLocal sTemp (EH state 0), int bSuccess = 1, two 4-byte CResStruct handles (rootStruct and subStruct initialized to -1), and char szKey[16] formatted via _snprintf (0x006B2ED4).
 * 
 * Algorithm and side effects:
 * 1. Validates m_pGffData != 0 and fetches the GFF top-level struct via GetTopLevelStruct (0x00651120); returns 0 on failure.
 * 2. Reads "StateCount" and "InputCount" via ReadFieldINT (0x00651BF0), returning 0 if either bSuccess flag fails, then allocates state/input tables via m_Machine.Allocate (0x004747B0).
 * 3. Reads sub-struct "StateNames" via GetStruct (0x00651960) and loads keys "S%d" (0..nStateCount-1) via ReadFieldCExoString (0x00651E90) -> m_Machine.SetStateName (0x00474C40).
 * 4. Reads sub-struct "InputNames" and loads keys "I%d" (0..nInputCount-1) -> m_Machine.SetInputName (0x00474CA0).
 * 5. Reads sub-struct "StateTrans" and populates the 2D transition table for keys "S%d_I%d" via ReadFieldINT -> m_Machine.SetTransition (0x004748E0).
 * 6. Reads sub-struct "Sound" and loads keys "Sound%d" (default -1) -> m_Machine.SetStateSound (0x00474C10). On any field-read failure inside steps 3-6, clears the machine via m_Machine.Allocate(0, 0) and returns 0.
 * 7. Reads "Class" from rootStruct into m_nMachineClass (+0xC0) and returns 1.
 * 
 * Compiler codegen details:
 * - Splitting the initial guard into separate if (m_pGffData == 0) return 0; and if (!GetTopLevelStruct(&rootStruct)) return 0; keeps the early-return cleanup inline at L28-L32 and places the shared epilogue immediately after return 1, matching all 305/305 instructions and 5 SEH unwind states.
 */

#include "je_common.h"
#include <stdio.h>

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    const char* CStr() const;
};

struct CResStruct {
    int m_nId;
    CResStruct() : m_nId(-1) {}
};

class CStateMachine {
public:
    int m_nPad00[8];

    void Allocate(int nStates, int nInputs);
    void SetStateName(int nState, const char* szName);
    void SetInputName(int nInput, const char* szName);
    void SetTransition(int nState, int nInput, int nNextState);
    void SetStateSound(int nState, int nSoundId);
};

class CStateMachineGff {
public:
    int m_nPad00[37];
    void* m_pGffData;
    int m_nPad98[2];
    CStateMachine m_Machine;
    int m_nMachineClass;

    int GetTopLevelStruct(CResStruct* pRoot);
    int GetStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* szLabel);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int* pSuccess, int nDefault);
    CExoStringLocal ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CExoStringLocal& sDefault);

    int LoadStateMachine(int nUnused);
};

int CStateMachineGff::LoadStateMachine(int nUnused) {
    (void)nUnused;
    CExoStringLocal sTemp;
    int bSuccess = 1;
    CResStruct rootStruct;
    CResStruct subStruct;

    if (m_pGffData == 0) {
        return 0;
    }
    if (!GetTopLevelStruct(&rootStruct)) {
        return 0;
    }

    int nStateCount = ReadFieldINT(&rootStruct, "StateCount", &bSuccess, 0);
    if (!bSuccess) {
        return 0;
    }

    int nInputCount = ReadFieldINT(&rootStruct, "InputCount", &bSuccess, 0);
    if (!bSuccess) {
        return 0;
    }

    m_Machine.Allocate(nStateCount, nInputCount);

    if (!GetStruct(&subStruct, &rootStruct, "StateNames")) {
        return 0;
    }

    char szKey[16];
    for (int i = 0; i < nStateCount; i++) {
        _snprintf(szKey, 16, "S%d", i);
        sTemp = ReadFieldCExoString(&subStruct, szKey, &bSuccess, "");
        if (!bSuccess) {
            m_Machine.Allocate(0, 0);
            return 0;
        }
        m_Machine.SetStateName(i, sTemp.CStr());
    }

    if (!GetStruct(&subStruct, &rootStruct, "InputNames")) {
        return 0;
    }

    for (int i = 0; i < nInputCount; i++) {
        _snprintf(szKey, 16, "I%d", i);
        sTemp = ReadFieldCExoString(&subStruct, szKey, &bSuccess, "");
        if (!bSuccess) {
            m_Machine.Allocate(0, 0);
            return 0;
        }
        m_Machine.SetInputName(i, sTemp.CStr());
    }

    if (!GetStruct(&subStruct, &rootStruct, "StateTrans")) {
        return 0;
    }

    for (int s = 0; s < nStateCount; s++) {
        for (int in = 0; in < nInputCount; in++) {
            _snprintf(szKey, 16, "S%d_I%d", s, in);
            int nNext = ReadFieldINT(&subStruct, szKey, &bSuccess, 0);
            m_Machine.SetTransition(s, in, nNext);
            if (!bSuccess) {
                m_Machine.Allocate(0, 0);
                return 0;
            }
        }
    }

    if (!GetStruct(&subStruct, &rootStruct, "Sound")) {
        return 0;
    }

    for (int i = 0; i < nStateCount; i++) {
        _snprintf(szKey, 16, "Sound%d", i);
        int nSound = ReadFieldINT(&subStruct, szKey, &bSuccess, -1);
        m_Machine.SetStateSound(i, nSound);
        if (!bSuccess) {
            m_Machine.Allocate(0, 0);
            return 0;
        }
    }

    m_nMachineClass = ReadFieldINT(&rootStruct, "Class", &bSuccess, 0);
    return 1;
}

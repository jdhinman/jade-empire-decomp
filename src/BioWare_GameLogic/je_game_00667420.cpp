// Function: je_game_00667420
// Address:  0x00667420 (489 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:48:33.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667420
/*
 * Notes:
 * Polls Xbox/gamepad controller input for the GUI subsystem (CXbInput::GetGUIInput in xbinput.cpp), populating and returning a pointer to CXbInput::m_GUIInput (+0xD388, size 0x32C).
 * 
 * Class & Layout (CXbInput):
 * - +0x4D0 m_aPorts[4]: array of 4 CControllerPort objects (size 0x33A8 each; m_bConnected at +0x32F8, PollPort at 0x006678e0).
 * - +0xD384 m_nPrimaryPort: int storing the first controller port that pressed Start/Confirm (action 5 or 9) during all-port scanning.
 * - +0xD388 m_GUIInput: SGUIInputState (17 SGUIActionState entries of 0x1C bytes at +0x00, m_nActivePort at +0x1DC -> +0xD564).
 * - +0xD6B8 m_aButtonToAction[44]: maps each of the 44 physical button indices to a GUI action index (-1 if unmapped).
 * - +0xD768 m_aButtonFlags[44]: per-button flag word passed to ReadButtonInput (0x00666aa0).
 * 
 * Algorithm & Port Modes:
 * - Zeroes m_GUIInput via memset and sets m_GUIInput.m_nActivePort = -1.
 * - All-ports mode (nPort == -1): iterates ports 0..3; for each connected port, calls PollPort(i, 1) and scans all 44 mapped buttons. For each action not yet marked pressed, calls ReadButtonInput(&m_GUIInput.m_aActions[nAction], i, j, m_aButtonFlags[j]). If action 5 or 9 transitions to pressed (== 1) and no port was claimed yet, records i in both m_GUIInput.m_nActivePort and m_nPrimaryPort.
 * - Single-port mode (0 <= nPort < 4): if connected, polls that port, reads all mapped buttons, and sets m_nActivePort = nPort; otherwise logs "CXbInput::GetGUIInput(): No controller connected" (xbinput.cpp:0x249).
 * - Out-of-range port: logs "CXbInput::GetGUIInput(): Invalid controller port" (xbinput.cpp:0x24e).
 * 
 * Compiler Codegen Notes:
 * - Declaring int bFoundPort = 0 before memset(&m_GUIInput, 0, sizeof(m_GUIInput)) prevents MSVC 7.1 from hoisting xor edi, edi across rep stosd and keeps cmp ebp, -1 scheduled before rep stosd.
 */

#include <string.h>

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SGUIActionState {
    int m_bPressed;
    int m_aData[6]; // total size 0x1C (28 bytes)
};

struct SGUIInputState {
    SGUIActionState m_aActions[17]; // +0x00 .. +0x1DC
    int m_nActivePort;              // +0x1DC
    unsigned char m_pad1E0[0x14C];  // total size 0x32C (0xCB dwords)
};

struct CControllerPort {
    unsigned char m_pad00[0x32F8];
    int m_bConnected;               // +0x32F8
    unsigned char m_pad32FC[0xAC];  // total size 0x33A8

    void PollPort(int nPort, int bGUI);
};

class CXbInput {
public:
    unsigned char m_pad00[0x4D0];
    CControllerPort m_aPorts[4];    // +0x4D0 .. +0xD370
    unsigned char m_padD370[0x14];
    int m_nPrimaryPort;             // +0xD384
    SGUIInputState m_GUIInput;      // +0xD388 .. +0xD6B4
    unsigned char m_padD6B4[0x04];
    int m_aButtonToAction[0x2C];    // +0xD6B8
    int m_aButtonFlags[0x2C];       // +0xD768

    void ReadButtonInput(SGUIActionState* pAction, int nPort, int nButtonIdx, int nButtonFlag);
    SGUIInputState* GetGUIInput(int nPort);
};

SGUIInputState* CXbInput::GetGUIInput(int nPort) {
    int bFoundPort = 0;
    memset(&m_GUIInput, 0, sizeof(m_GUIInput));
    m_GUIInput.m_nActivePort = -1;

    if (nPort == -1) {
        for (int i = 0; i < 4; ++i) {
            if (m_aPorts[i].m_bConnected) {
                m_aPorts[i].PollPort(i, 1);
                for (int j = 0; j < 0x2C; ++j) {
                    int nAction = m_aButtonToAction[j];
                    if (nAction != -1) {
                        if (!m_GUIInput.m_aActions[nAction].m_bPressed) {
                            ReadButtonInput(&m_GUIInput.m_aActions[nAction], i, j, m_aButtonFlags[j]);
                            if ((nAction == 5 || nAction == 9) && m_GUIInput.m_aActions[nAction].m_bPressed == 1 && !bFoundPort) {
                                m_GUIInput.m_nActivePort = i;
                                m_nPrimaryPort = i;
                                bFoundPort = 1;
                            }
                        }
                    }
                }
            }
        }
        return &m_GUIInput;
    } else if (nPort > -1 && nPort < 4) {
        if (m_aPorts[nPort].m_bConnected) {
            m_aPorts[nPort].PollPort(nPort, 1);
            for (int j = 0; j < 0x2C; ++j) {
                int nAction = m_aButtonToAction[j];
                if (nAction != -1) {
                    ReadButtonInput(&m_GUIInput.m_aActions[nAction], nPort, j, m_aButtonFlags[j]);
                }
            }
            m_GUIInput.m_nActivePort = nPort;
            return &m_GUIInput;
        } else {
            g_pExoBase->m_pDebug->LogError(0x249, ".\\xbinput.cpp", "CXbInput::GetGUIInput(): No controller connected");
            return &m_GUIInput;
        }
    } else {
        g_pExoBase->m_pDebug->LogError(0x24e, ".\\xbinput.cpp", "CXbInput::GetGUIInput(): Invalid controller port");
        return &m_GUIInput;
    }
}

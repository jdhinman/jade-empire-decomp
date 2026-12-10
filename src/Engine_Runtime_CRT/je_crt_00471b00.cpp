// Function: je_crt_00471b00
// Address:  0x00471b00 (970 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:16:34.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471b00
/*
 * Notes:
 * Role & Subsystem:
 * CTutorialOverlay::DispatchTutorialEvent (0x00471b00, 970 bytes, UI / Tutorial & Controller Prompt subsystem) decodes a packed 32-bit tutorial event ID into its high-byte command category (nEvent & 0xff000000) and 24-bit TLK StrRef payload (nEvent & 0x00ffffff), routing it to the appropriate tutorial banner, single-button prompt, dual-button prompt, or text hint handler.
 * 
 * Parameters & Key Structs:
 * - this (CTutorialOverlay*, __thiscall): tutorial/HUD prompt controller implementing ShowTopicById (0x471830), ShowBanner (0x470f70), ShowHintById (0x471000), ShowPromptById (0x4710f0), ShowButtonPrompt (0x471200), and ShowDualButtonPrompt (0x471340).
 * - nEvent (int): bit-packed event code where bits 24..31 select the prompt type (0x02..0x16) and bits 0..23 store the TLK string reference ID.
 * - CExoStringLocal (12 bytes): passed by value to banner and button prompt methods, implicitly constructed from const char* literals via 0x6534b0.
 * 
 * Algorithm & Side Effects:
 * Switches on signed `int nType = nEvent & 0xff000000` across 21 cases:
 * - 0x02000000: ShowTopicById(nStrRef)
 * - 0x03000000..0x07000000: ShowBanner with E3 tutorial icon strings ("ui_e3_focus", "ui_e3_cycle", "ui_e3_evade", "ui_e3_switch", "ui_e3_demon")
 * - 0x08000000: ShowHintById(nStrRef)
 * - 0x09000000 & 0x11000000: ShowPromptById(nStrRef)
 * - 0x0a..0x0d, 0x10, 0x12..0x16 (high byte): ShowButtonPrompt with controller button icon ResRefs ("ui_button_a/b/x/y/dpad/black/white/back/start" or "") and nStrRef
 * - 0x0e000000 & 0x0f000000: ShowDualButtonPrompt("ui_button_a", "ui_button_x" / "ui_button_b", nStrRef).
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /EHsc /GS) with a binary-search decision tree over signed 32-bit case values (`jg` branches). Storing `nEvent & 0xff000000` into a signed `int` prevents unsigned promotion from `0xff000000` (`ja` -> `jg`), and keeping `case 0x09000000` and `case 0x11000000` as separate cases triggers MSVC's exact tail-merge jump (`jmp 0x471de0`) and EH unwind states 0..1 on dual-button CExoString value arguments (254/254 instructions).
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();
};

class CTutorialOverlay {
public:
    void ShowBanner(CExoStringLocal sIcon);
    void ShowHintById(int nStrRef);
    void ShowPromptById(int nStrRef);
    void ShowButtonPrompt(CExoStringLocal sButton, int nStrRef);
    void ShowDualButtonPrompt(CExoStringLocal sButtonA, CExoStringLocal sButtonB, int nStrRef);
    void ShowTopicById(int nStrRef);

    void DispatchTutorialEvent(int nEvent);
};

void CTutorialOverlay::DispatchTutorialEvent(int nEvent) {
    int nType = nEvent & 0xff000000;
    switch (nType) {
    case 0x02000000:
        ShowTopicById(nEvent & 0x00ffffff);
        break;
    case 0x03000000:
        ShowBanner("ui_e3_focus");
        break;
    case 0x04000000:
        ShowBanner("ui_e3_cycle");
        break;
    case 0x05000000:
        ShowBanner("ui_e3_evade");
        break;
    case 0x06000000:
        ShowBanner("ui_e3_switch");
        break;
    case 0x07000000:
        ShowBanner("ui_e3_demon");
        break;
    case 0x08000000:
        ShowHintById(nEvent & 0x00ffffff);
        break;
    case 0x09000000:
        ShowPromptById(nEvent & 0x00ffffff);
        break;
    case 0x0a000000:
        ShowButtonPrompt("ui_button_a", nEvent & 0x00ffffff);
        break;
    case 0x0b000000:
        ShowButtonPrompt("ui_button_b", nEvent & 0x00ffffff);
        break;
    case 0x0c000000:
        ShowButtonPrompt("ui_button_x", nEvent & 0x00ffffff);
        break;
    case 0x0d000000:
        ShowButtonPrompt("ui_button_y", nEvent & 0x00ffffff);
        break;
    case 0x0e000000:
        ShowDualButtonPrompt("ui_button_a", "ui_button_x", nEvent & 0x00ffffff);
        break;
    case 0x0f000000:
        ShowDualButtonPrompt("ui_button_a", "ui_button_b", nEvent & 0x00ffffff);
        break;
    case 0x10000000:
        ShowButtonPrompt("ui_button_dpad", nEvent & 0x00ffffff);
        break;
    case 0x11000000:
        ShowPromptById(nEvent & 0x00ffffff);
        break;
    case 0x12000000:
        ShowButtonPrompt("ui_button_black", nEvent & 0x00ffffff);
        break;
    case 0x13000000:
        ShowButtonPrompt("ui_button_white", nEvent & 0x00ffffff);
        break;
    case 0x14000000:
        ShowButtonPrompt("ui_button_back", nEvent & 0x00ffffff);
        break;
    case 0x15000000:
        ShowButtonPrompt("ui_button_start", nEvent & 0x00ffffff);
        break;
    case 0x16000000:
        ShowButtonPrompt("", nEvent & 0x00ffffff);
        break;
    }
}

// Function: je_crt_0055bf20
// Address:  0x0055bf20 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:51:17.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bf20
/*
 * Notes:
 * sub_0055bf20 is a tiny GUI event handler (OnEvent(void* pSender, int nEvent), __thiscall, ret 8). It reacts to event codes 1 and 3: 1 is click/activate in this UI framework, and 3 appears alongside 1 as an alternate confirm, probably keyboard/gamepad accept. It forwards to the panel's embedded polymorphic helper at +0xd4 by calling that object's 7th virtual function (slot 6, +0x18) with arguments (0x19, 1). Given the constant pair, the helper is most likely a UI sound/feedback player and the call plays UI sound id 0x19 with an 'interrupt/force' flag; it could also be an animation trigger. MSVC compiles it as a sibling tail call that overwrites the two argument slots and jumps through the helper's vtable, so the helper's 'ret 8' returns directly to the event dispatcher. To change the feedback for this control, patch the 0x19 immediate or hook slot 6 of the helper class.
 */

#define PAD1(a) virtual void Pad##a();

struct CGuiSoundPlayer
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3) PAD1(a4) PAD1(a5)
    virtual void PlaySound(int nSoundId, int bInterrupt);
};

struct CGuiPanel
{
    char            m_aData[0xd4];
    CGuiSoundPlayer m_SoundPlayer;

    void OnEvent(void* pSender, int nEvent);
};

void CGuiPanel::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == 1 || nEvent == 3) {
        m_SoundPlayer.PlaySound(0x19, 1);
    }
}

// Function: je_ui_0043d7b0
// Address:  0x0043d7b0 (615 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:57:00.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043d7b0
/*
 * Notes:
 * CClientGuiContext::CClientGuiContext (UI_GUI_Menus.cpp) constructs and initializes the 0x178-byte client GUI/menu state manager.
 * 
 * Parameters (__thiscall, 0 stack args):
 * - this (ecx -> esi): Newly allocated CClientGuiContext instance (returned in eax).
 * 
 * Key Fields & Initialization:
 * 1. Member initializer list copies global defaults into +0x00 and +0x08, default-constructs six SEH-guarded CExoArrayListInt members (+0x18, +0x24, +0x84, +0x10c, +0x128, +0x138, unwind states 0..5), and zero-initializes two 12-byte vector structs (+0xa8, +0xb4).
 * 2. Seeds CRT rand via srand(time(0)), appends default key codes 0x7f and 0x6f to m_aPrimaryKeys (+0x18) and m_aSecondaryKeys (+0x24), and allocates a 0x18-byte CGuiEventQueue at +0x80 (SEH state 6).
 * 3. Sets sentinel/default scalars: m_nActivePanelId (+0xc8) = -1, m_bInputEnabled (+0xcc) = 1, key masks (+0xd0/+0xd4) = 0x100/0x101, m_nMaxSlots (+0x7c) = 5, m_nFocusedSlot (+0xf4) = -1, m_nDifficultyLevel (+0x168) = 3, and volume/percent defaults (+0x16c, +0x174) = 100.
 * 4. Computes m_fBlinkInterval (+0xe4) = ((float)(rand() % 60) + 60.0f) * 0.01f (0.60..1.19s) and zeroes the 6-element m_aSlotTimers (+0x60..+0x74) array via an unrolled loop.
 * 
 * Codegen: The 6-iteration loop for m_aSlotTimers[6] naturally reproduces the exact 0x8 frame, [esp+0x10] fild slot reuse, and tail store scheduling.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" {
    int32_t __cdecl time(int32_t* pOut);
    void __cdecl srand(uint32_t seed);
    int32_t __cdecl rand();
}

class CGuiEventQueue {
public:
    uint8_t m_pad00[0x18];
    CGuiEventQueue();
};

class CExoArrayListInt {
public:
    uint32_t m_pElements;
    uint32_t m_nCount;
    uint32_t m_nAllocated;
    CExoArrayListInt() : m_pElements(0), m_nCount(0), m_nAllocated(0) {}
    ~CExoArrayListInt();
    void Add(const int32_t& rValue);
};

struct CExoVector3i {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    CExoVector3i() : x(0), y(0), z(0) {}
};

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nDefaultGuiChannel;

class CClientGuiContext {
public:
    uint32_t m_oidPrimary;
    uint32_t m_nStateFlags;
    uint32_t m_nChannelId;
    uint32_t m_nActiveMode;
    uint32_t m_nSubMode;
    uint32_t m_nPendingAction;
    CExoArrayListInt m_aPrimaryKeys;
    CExoArrayListInt m_aSecondaryKeys;
    uint32_t m_pad30[12];
    uint32_t m_aSlotTimers[6];
    uint32_t m_nCursorState;
    uint32_t m_nMaxSlots;
    CGuiEventQueue* m_pEventQueue;
    CExoArrayListInt m_aQueuedEvents;
    uint32_t m_nHoverIndex;
    uint32_t m_nSelectIndex;
    uint32_t m_nScrollOffset;
    uint32_t m_nScrollMax;
    uint32_t m_nDragState;
    uint32_t m_nDropTarget;
    CExoVector3i m_vLastClickPos;
    CExoVector3i m_vDragOrigin;
    uint32_t m_padc0[2];
    int32_t m_nActivePanelId;
    uint32_t m_bInputEnabled;
    uint32_t m_nDefaultKeyMaskA;
    uint32_t m_nDefaultKeyMaskB;
    uint32_t m_nKeyModifiers;
    uint32_t m_nTooltipTimer;
    uint32_t m_nTooltipState;
    float m_fBlinkInterval;
    uint32_t m_nAnimFrame;
    uint32_t m_nAnimFlags;
    uint32_t m_nFocusWidget;
    int32_t m_nFocusedSlot;
    uint32_t m_nModalDepth;
    uint32_t m_nDialogFlags;
    uint32_t m_nOverlayState;
    uint32_t m_nTransitionState;
    uint32_t m_pad108;
    CExoArrayListInt m_aPanelStack;
    uint32_t m_pad118[4];
    CExoArrayListInt m_aModalStack;
    uint32_t m_pad134;
    CExoArrayListInt m_aHistoryStack;
    uint32_t m_nHudFlags;
    uint32_t m_nHudMode;
    uint32_t m_nHudSubState;
    uint32_t m_nFadeState;
    uint32_t m_nFadeAlpha;
    uint32_t m_nFadeTarget;
    uint32_t m_nCameraMode;
    uint32_t m_nCameraFlags;
    uint32_t m_nSubtitleMode;
    uint32_t m_nDifficultyLevel;
    uint32_t m_nVolumeMaster;
    uint32_t m_nMuteFlags;
    uint32_t m_nVolumeMusic;

    CClientGuiContext();
};

CClientGuiContext::CClientGuiContext()
    : m_oidPrimary(g_nInvalidObjectId), m_nChannelId(g_nDefaultGuiChannel)
{
    srand((uint32_t)time(0));
    m_nStateFlags = 0;
    m_nActiveMode = 0;
    m_nSubMode = 0;
    m_aPrimaryKeys.Add(0x7f);
    m_aSecondaryKeys.Add(0x6f);
    m_nHoverIndex = 0;
    m_nSelectIndex = 0;
    m_pEventQueue = new CGuiEventQueue();
    m_nAnimFrame = 0;
    m_nAnimFlags = 0;
    m_nActivePanelId = -1;
    m_bInputEnabled = 1;
    m_nDefaultKeyMaskA = 0x100;
    m_nDefaultKeyMaskB = 0x101;
    m_nKeyModifiers = 0;
    m_nFocusWidget = 0;
    m_nModalDepth = 0;
    m_nDialogFlags = 0;
    m_nOverlayState = 0;
    m_nCursorState = 0;
    m_nMaxSlots = 5;
    m_nScrollOffset = 0;
    m_nScrollMax = 0;
    m_nTooltipTimer = 0;
    m_nTooltipState = 0;
    m_nPendingAction = 0;
    m_nDragState = 0;
    m_nDropTarget = 0;
    m_fBlinkInterval = ((float)(rand() % 60) + 60.0f) * 0.01f;
    m_nTransitionState = 0;
    m_nFocusedSlot = -1;
    m_nHudFlags = 0;
    m_nHudSubState = 0;
    m_nHudMode = 0;
    m_nFadeState = 0;
    m_nFadeTarget = 0;
    m_nCameraMode = 0;
    m_nCameraFlags = 0;
    m_nSubtitleMode = 0;
    m_nMuteFlags = 0;
    m_nFadeAlpha = 0;
    m_nDifficultyLevel = 3;
    m_nVolumeMaster = 100;
    m_nVolumeMusic = 100;
    for (int i = 0; i < 6; ++i)
    {
        m_aSlotTimers[i] = 0;
    }
}

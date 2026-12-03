// Function: je_crt_00511bd0
// Address:  0x00511bd0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:02:21.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511bd0
/*
 * Notes:
 * Resets all mutable layout, text-selection, handle, and rendering fields across a 328-byte (0x148) Odyssey engine widget/control state block while preserving base object sub-fields (+0x00..+0x3B) and embedded fixed buffers (+0x94..+0xFB, +0x104..+0x123): sets parent/focus handles (+0x3C, +0x40) to -1, default font weight (+0x48) to 400 (regular), blend mask (+0x85) to 0xFF (opaque), and default alignment mode (+0x144) to 3.
 */

#include "je_common.h"

struct EngineRenderWidgetState {
    uint8_t pad00[0x3C];
    int32_t parentHandle;
    int32_t focusHandle;
    uint32_t stateFlags;
    uint16_t defaultWeight;
    uint16_t pad4A;
    uint32_t cursorIndex;
    uint32_t scrollOffset;
    uint32_t selectionStart;
    uint32_t selectionEnd;
    uint32_t layoutDirty;
    uint32_t childCount;
    uint32_t childCapacity;
    uint32_t stylePtr;
    uint32_t fontPtr;
    uint16_t glyphCount;
    uint8_t isClipped;
    uint8_t isReadOnly;
    uint8_t pad74[0x0C];
    uint32_t tintColor;
    uint8_t alphaOverride;
    uint8_t blendMask;
    uint16_t pad86;
    uint32_t animTimer;
    uint32_t pad8C;
    uint32_t callbackPtr;
    uint8_t pad94[0x68];
    uint32_t userData0;
    uint32_t userData1;
    uint8_t pad104[0x20];
    uint32_t boundsLeft;
    uint32_t boundsTop;
    uint32_t boundsRight;
    uint32_t boundsBottom;
    uint32_t zOrder;
    uint32_t pad138;
    uint32_t renderPass;
    uint32_t pad140;
    uint32_t alignmentMode;

    void sub_00511bd0();
};

void EngineRenderWidgetState::sub_00511bd0() {
    parentHandle = -1;
    focusHandle = -1;
    cursorIndex = 0;
    stateFlags = 0;
    defaultWeight = 400;
    layoutDirty = 0;
    glyphCount = 0;
    blendMask = 0xFF;
    childCount = 0;
    childCapacity = 0;
    selectionStart = 0;
    selectionEnd = 0;
    isClipped = 0;
    isReadOnly = 0;
    scrollOffset = 0;
    stylePtr = 0;
    fontPtr = 0;
    tintColor = 0;
    alphaOverride = 0;
    animTimer = 0;
    callbackPtr = 0;
    userData0 = 0;
    userData1 = 0;
    boundsBottom = 0;
    zOrder = 0;
    renderPass = 0;
    alignmentMode = 3;
    boundsLeft = 0;
    boundsTop = 0;
    boundsRight = 0;
}

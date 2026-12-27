// pi/ui/ui_size.h - the screen sizes the UI has a layout for (docs/pi-display.md "Screen sizes"), in one place for
// res= (kernel.cpp) and for the display's choice (sidecar_display.cpp). No Circle here: pi/engine/tests/test_ui_size.cpp.
#ifndef UI_SIZE_H
#define UI_SIZE_H

namespace uisize {

#define UISIZE_NAMES	"800x480, 1024x600, 1280x720, 1600x600"

// res= may ask for it
inline bool known (unsigned w, unsigned h)
{
	return (w == 800 && h == 480) || (w == 1024 && h == 600) || (w == 1280 && h == 720) || (w == 1600 && h == 600);
}

// an HDMI frame buffer of this size is drawn 1:1 with its own layout, without res= (1280x720 is not: only by res= or on
// Touch Display 2, as before)
inline bool native (unsigned w, unsigned h)
{
	return known (w, h) && !(w == 1280 && h == 720);
}

// Pi 5, a frame buffer bigger than the UI: the layout the panel behind the firmware's mode suits (its EDID's preferred
// mode, 0x0: unknown), else 800x480
inline void for_panel (unsigned nEdidW, unsigned nEdidH, unsigned *pW, unsigned *pH)
{
	const bool b = native (nEdidW, nEdidH);
	*pW = b ? nEdidW : 800;
	*pH = b ? nEdidH : 480;
}

}

#endif

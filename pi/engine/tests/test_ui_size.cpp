// pi/engine/tests/test_ui_size.cpp - pi/ui/ui_size.h: which sizes have a layout, which a frame buffer picks by itself,
// and what the Pi 5 scales up for a panel's EDID.
#include "../../ui/ui_size.h"
#include <cstdio>

static int s_nFail;
#define CHECK(c) do { if (!(c)) { printf ("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); s_nFail++; } } while (0)

static bool panel (unsigned ew, unsigned eh, unsigned w, unsigned h)
{
	unsigned W = 0, H = 0;
	uisize::for_panel (ew, eh, &W, &H);
	return W == w && H == h;
}

int main ()
{
	CHECK (uisize::known (800, 480) && uisize::known (1024, 600) && uisize::known (1280, 720) && uisize::known (1600, 600));
	CHECK (!uisize::known (600, 1600) && !uisize::known (1600, 720) && !uisize::known (1920, 1080) && !uisize::known (0, 0));
	CHECK (uisize::native (800, 480) && uisize::native (1024, 600) && uisize::native (1600, 600));
	CHECK (!uisize::native (1280, 720) && !uisize::native (1920, 1080));
	CHECK (panel (1600, 600, 1600, 600) && panel (1024, 600, 1024, 600) && panel (800, 480, 800, 480));
	CHECK (panel (1920, 1080, 800, 480) && panel (1280, 720, 800, 480) && panel (0, 0, 800, 480));
	if (!s_nFail) printf ("ui_size: ok\n");
	return s_nFail != 0;
}

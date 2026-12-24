#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Gfx\\SRC\\Scale.cpp"
#include "D2gfx.h"
#include "Macros.h"

static int sgnPerspectiveX;
static int sgnPerspectiveY;

void __stdcall D2GfxScaleSetPerspectiveCenter(int nX, int nY)
{
#line 96
	D2ASSERT(gtGfxSystem.eDispType == DISPLAYTYPE_GLIDE || gtGfxSystem.eDispType == DISPLAYTYPE_OPENGL ||
		gtGfxSystem.eDispType == DISPLAYTYPE_RAVE || gtGfxSystem.eDispType == DISPLAYTYPE_DIRECT3D);
#line 98
	D2ASSERT(gtGfxOptions.fPerspective);
	sgnPerspectiveX = nX;
	sgnPerspectiveY = nY;
	gpfnGraphics->field_60(nX, nY);
}

BOOL __stdcall D2GfxScaleTestPerspectiveRange(int nX, int nY)
{
	int nDistance;

#line 115
	D2ASSERT(gtGfxSystem.eDispType == DISPLAYTYPE_GLIDE || gtGfxSystem.eDispType == DISPLAYTYPE_OPENGL ||
		gtGfxSystem.eDispType == DISPLAYTYPE_RAVE || gtGfxSystem.eDispType == DISPLAYTYPE_DIRECT3D);
#line 117
	D2ASSERT(gtGfxOptions.fPerspective);
	nDistance = nX - sgnPerspectiveX;
	if (nDistance < 0)
		nDistance = -nDistance;
	if (nDistance > 3276800)
		return FALSE;
	nDistance = nY - sgnPerspectiveY;
	if (nDistance < 0)
		nDistance = -nDistance;
	return nDistance <= 3276800;
}

void __stdcall D2GfxScaleProjectPoint(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY)
{
#line 139
	D2ASSERT(IsDisplayTypeAccelerated(gtGfxSystem.eDispType));
#line 140
	D2ASSERT(gtGfxOptions.fPerspective);
	gpfnGraphics->field_64(nX, nY, nZ, pnScreenX, pnScreenY);
}

void __stdcall D2GfxScaleProjectPointDepth(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY, BOOL fFar)
{
#line 151
	D2ASSERT(gtGfxSystem.eDispType == DISPLAYTYPE_GLIDE || gtGfxSystem.eDispType == DISPLAYTYPE_OPENGL ||
		gtGfxSystem.eDispType == DISPLAYTYPE_RAVE || gtGfxSystem.eDispType == DISPLAYTYPE_DIRECT3D);
#line 153
	D2ASSERT(gtGfxOptions.fPerspective);
	gpfnGraphics->field_68(nX, nY, 0, pnScreenX, pnScreenY, fFar);
}

DWORD __fastcall D2GfxScaleResetPerspectiveDepth(void)
{
#line 167
	D2ASSERT(gtGfxSystem.eDispType == DISPLAYTYPE_GLIDE || gtGfxSystem.eDispType == DISPLAYTYPE_OPENGL ||
		gtGfxSystem.eDispType == DISPLAYTYPE_RAVE || gtGfxSystem.eDispType == DISPLAYTYPE_DIRECT3D);
#line 169
	D2ASSERT(gtGfxOptions.fPerspective);
	return gpfnGraphics->field_6c();
}

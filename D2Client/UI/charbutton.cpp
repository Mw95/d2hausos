#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\charbutton.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "UI/char.h"

#pragma pack(push, 1)

struct ButtonImplementation : UIWIDGET
{
	ButtonImplementation(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer);
	BOOL IsOver(_PARAMS *ptMsg);
	virtual ~ButtonImplementation();
	virtual void Draw(void);
	virtual DWORD OnMouseWheel(_PARAMS *ptMsg);
	virtual int OnMouseDown(_PARAMS *ptMsg);
	virtual int OnMouseUp(_PARAMS *ptMsg);
	virtual DWORD OnMouseMove(_PARAMS *ptMsg);
	virtual DWORD OnChar(_PARAMS *ptMsg);
	virtual int OnArrowUp(_PARAMS *ptMsg);
	virtual int OnArrowDown(_PARAMS *ptMsg);
	virtual int OnArrowRight(_PARAMS *ptMsg);
	virtual int OnArrowLeft(_PARAMS *ptMsg);
	virtual int GetSelection(void);
	virtual DWORD SetEnterKey(DWORD dwArg);
 	DWORD		unobserved_04;
 	int			nButtonX;
 	int			nButtonY;
 	DWORD		unobserved_10[2];
 	int			nCelHeight;
 	int			nCelWidth;
 	DWORD		dwPressed;
 	DWORD		dwEnterKey;
 	PFNUIWIDGET	pfnCallback;
 	DWORD		field_2c;
 	WORD		wFrame;
 	DWORD		dwButtonKind;
};

#pragma pack(pop)

static CHARBUTTONKIND sgatCharButtonKinds[2] = { { 16, 3401 }, { 10, 4142 } };

#line 247

#line 207
int ButtonWrapper::OnMouseDown(_PARAMS *ptMsg)
{
	return ptInner->OnMouseDown(ptMsg);
}

#line 45
ButtonImplementation::ButtonImplementation(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
{
	D2CELCONTEXT tCelContext;
	D2CEL *hCel;
	int i;

	wFrame = sgatCharButtonKinds[dwKind].wFrame;
	dwButtonKind = dwKind;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	pfnCallback = pfnAnswer;
	dwPressed = 0;
	field_2c = 0;
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = wFrame;
	hCel = (D2CEL *)D2CMPCelContextGetCel(&tCelContext);
	nButtonX = nX;
	nButtonY = nY;
	dwEnterKey = 0;
	nCelHeight = (int)D2CMPCelGetHeight(hCel);
	nCelWidth = (int)D2CMPCelGetWidth(hCel);
}

#line 212

#line 176

#line 222

#line 237

#line 202

#line 217
DWORD ButtonWrapper::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

#line 69
ButtonImplementation::~ButtonImplementation()
{
}

#line 232
int ButtonWrapper::OnArrowDown(_PARAMS *ptMsg)
{
	return ptInner->OnArrowDown(ptMsg);
}

#line 247
int ButtonWrapper::OnArrowLeft(_PARAMS *ptMsg)
{
	return ptInner->OnArrowLeft(ptMsg);
}

#line 161
DWORD ButtonImplementation::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

#line 73
void ButtonImplementation::Draw(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwX;
	DWORD dwPos;
	int nCursorX;
	int nCursorY;
	DWORD dwFont;
	const WORD *pwszText;
	int nWidth;
	int i;

	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (DWORD)wFrame + dwPressed;
	tCelContext.dwDirection = 0;
	D2gfxScaleDrawCel(&tCelContext, nButtonX, nButtonY, -1, 5, 0);
	dwX = CursorGetX();
	dwPos = ((DWORD)(WORD)CursorGetY() << 16) | (dwX & 65535);
	nCursorX = (int)(dwPos & 65535);
	nCursorY = (int)(dwPos >> 16);
	if (nCursorX >= nButtonX && nCursorX <= nCelWidth + nButtonX && nCursorY >= nButtonY - nCelHeight && nCursorY <= nButtonY)
	{
		dwFont = D2WinFontSet(1);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(sgatCharButtonKinds[dwButtonKind].wString);
		nWidth = D2WinFontGetTextWidth(pwszText);
		D2WinFontDrawText(pwszText, (nCelWidth - nWidth) / 2 + nButtonX, nButtonY - nCelHeight - 5, 0, 0);
		D2WinFontSet(dwFont);
	}
}

#line 186
DWORD ButtonImplementation::OnMouseWheel(_PARAMS *ptMsg)
{
	return 0;
}

#line 122
DWORD ButtonImplementation::SetEnterKey(DWORD dwArg)
{
	dwEnterKey = dwArg;
	return dwArg;
}

#line 117
int ButtonImplementation::GetSelection(void)
{
	return 0;
}

#line 227
DWORD ButtonWrapper::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

#line 252
int ButtonWrapper::GetSelection(void)
{
	return ptInner->GetSelection();
}

#line 128
int ButtonImplementation::OnMouseDown(_PARAMS *ptMsg)
{
	if (IsOver(ptMsg))
	{
		dwPressed = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		return 1;
	}
	return 0;
}

int ButtonImplementation::OnMouseUp(_PARAMS *ptMsg)
{
	if (dwPressed)
	{
		if (IsOver(ptMsg))
		{
			dwPressed = 0;
			return (DWORD)pfnCallback();
		}
		field_2c = 0;
		dwPressed = 0;
	}
	return 0;
}

#line 166
int ButtonImplementation::OnArrowUp(_PARAMS *ptMsg)
{
	return 0;
}

#line 222
void ButtonWrapper::Draw(void)
{
	ptInner->Draw();
}

#line 154
DWORD ButtonImplementation::OnChar(_PARAMS *ptMsg)
{
	if (dwEnterKey && !(ptMsg->dwLParam & 1073741824) && ptMsg->dwWParam == VK_RETURN)
		return (DWORD)pfnCallback();
	return 0;
}

#line 171

#line 176

#line 186

#line 212
int ButtonWrapper::OnMouseUp(_PARAMS *ptMsg)
{
	return ptInner->OnMouseUp(ptMsg);
}

#line 105
BOOL ButtonImplementation::IsOver(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX >= nButtonX && nX <= nCelWidth + nButtonX && nY >= nButtonY - nCelHeight && nY <= nButtonY)
		return TRUE;
	return FALSE;
}

#line 176
int ButtonImplementation::OnArrowRight(_PARAMS *ptMsg)
{
	return 0;
}

#line 202
DWORD ButtonWrapper::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

#line 181
int ButtonImplementation::OnArrowLeft(_PARAMS *ptMsg)
{
	return 0;
}

#line 237
int ButtonWrapper::OnArrowUp(_PARAMS *ptMsg)
{
	return ptInner->OnArrowUp(ptMsg);
}

#line 257
DWORD ButtonWrapper::SetEnterKey(DWORD dwArg)
{
	return ptInner->SetEnterKey(dwArg);
}

#line 242
int ButtonWrapper::OnArrowRight(_PARAMS *ptMsg)
{
	return ptInner->OnArrowRight(ptMsg);
}

#line 191
ButtonWrapper::~ButtonWrapper()
{
	if (ptInner)
		delete ptInner;
}

#line 232

#line 171
int ButtonImplementation::OnArrowDown(_PARAMS *ptMsg)
{
	return 0;
}

#line 197
ButtonWrapper::ButtonWrapper(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
{
	ptInner = new ButtonImplementation(nX, nY, dwKind, pfnAnswer);
}

#line 237

#line 232

#line 212

#line 222

#line 232

#line 237

#line 242

#line 202

#line 217

#line 247

#line 207

#line 181

#line 227

#line 252

#line 166

#line 257

#line 242

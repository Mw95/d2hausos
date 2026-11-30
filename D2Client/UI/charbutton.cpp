#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\charbutton.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "UI/char.h"

#pragma pack(push, 1)

struct UICHARBUTTONINNER : UIWIDGET
{
	UICHARBUTTONINNER(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer);
	BOOL IsOver(_PARAMS *ptMsg);
	virtual ~UICHARBUTTONINNER();
	virtual void Draw(void);
	virtual DWORD OnMouseWheel(_PARAMS *ptMsg);
	virtual DWORD OnButtonDown(_PARAMS *ptMsg);
	virtual DWORD OnButtonUp(_PARAMS *ptMsg);
	virtual DWORD OnMouseMove(_PARAMS *ptMsg);
	virtual DWORD OnChar(_PARAMS *ptMsg);
	virtual DWORD OnUpKey(DWORD dwArg);
	virtual DWORD OnDownKey(DWORD dwArg);
	virtual DWORD OnRightKey(DWORD dwArg);
	virtual DWORD OnLeftKey(DWORD dwArg);
	virtual DWORD GetValue(void);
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

UICHARBUTTONINNER::UICHARBUTTONINNER(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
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

UICHARBUTTONINNER::~UICHARBUTTONINNER()
{
}

void UICHARBUTTONINNER::Draw(void)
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
	if (nCursorX >= nButtonX && nCursorX <= nCelWidth + nButtonX && nCursorY >= nButtonY - nCelHeight
		&& nCursorY <= nButtonY)
	{
		dwFont = D2WinFontSet(1);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(sgatCharButtonKinds[dwButtonKind].wString);
		nWidth = D2WinFontGetTextWidth(pwszText);
		D2WinFontDrawText(pwszText, (nCelWidth - nWidth) / 2 + nButtonX,
			nButtonY - nCelHeight - 5, 0, 0);
		D2WinFontSet(dwFont);
	}
}

BOOL UICHARBUTTONINNER::IsOver(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX >= nButtonX && nX <= nCelWidth + nButtonX && nY >= nButtonY - nCelHeight && nY <= nButtonY)
		return TRUE;
	return FALSE;
}

DWORD UICHARBUTTONINNER::GetValue(void)
{
	return 0;
}

DWORD UICHARBUTTONINNER::SetEnterKey(DWORD dwArg)
{
	dwEnterKey = dwArg;
	return dwArg;
}

DWORD UICHARBUTTONINNER::OnButtonDown(_PARAMS *ptMsg)
{
	if (IsOver(ptMsg))
	{
		dwPressed = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		return 1;
	}
	return 0;
}

DWORD UICHARBUTTONINNER::OnButtonUp(_PARAMS *ptMsg)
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

DWORD UICHARBUTTONINNER::OnChar(_PARAMS *ptMsg)
{
	if (dwEnterKey && !(ptMsg->dwLParam & 1073741824) && ptMsg->dwWParam == VK_RETURN)
		return (DWORD)pfnCallback();
	return 0;
}

DWORD UICHARBUTTONINNER::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

DWORD UICHARBUTTONINNER::OnUpKey(DWORD dwArg)
{
	return 0;
}

DWORD UICHARBUTTONINNER::OnDownKey(DWORD dwArg)
{
	return 0;
}

DWORD UICHARBUTTONINNER::OnRightKey(DWORD dwArg)
{
	return 0;
}

DWORD UICHARBUTTONINNER::OnLeftKey(DWORD dwArg)
{
	return 0;
}

DWORD UICHARBUTTONINNER::OnMouseWheel(_PARAMS *ptMsg)
{
	return 0;
}

UICHARBUTTON::~UICHARBUTTON()
{
	if (ptInner)
		delete ptInner;
}

UICHARBUTTON::UICHARBUTTON(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
{
	ptInner = new UICHARBUTTONINNER(nX, nY, dwKind, pfnAnswer);
}

DWORD UICHARBUTTON::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

DWORD UICHARBUTTON::OnButtonDown(_PARAMS *ptMsg)
{
	return ptInner->OnButtonDown(ptMsg);
}

DWORD UICHARBUTTON::OnButtonUp(_PARAMS *ptMsg)
{
	return ptInner->OnButtonUp(ptMsg);
}

DWORD UICHARBUTTON::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

void UICHARBUTTON::Draw(void)
{
	ptInner->Draw();
}

DWORD UICHARBUTTON::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

DWORD UICHARBUTTON::OnDownKey(DWORD dwArg)
{
	return ptInner->OnDownKey(dwArg);
}

DWORD UICHARBUTTON::OnUpKey(DWORD dwArg)
{
	return ptInner->OnUpKey(dwArg);
}

DWORD UICHARBUTTON::OnRightKey(DWORD dwArg)
{
	return ptInner->OnRightKey(dwArg);
}

DWORD UICHARBUTTON::OnLeftKey(DWORD dwArg)
{
	return ptInner->OnLeftKey(dwArg);
}

DWORD UICHARBUTTON::GetValue(void)
{
	return ptInner->GetValue();
}

DWORD UICHARBUTTON::SetEnterKey(DWORD dwArg)
{
	return ptInner->SetEnterKey(dwArg);
}

#include "D2Client.h"

struct UISPINNER : UIWIDGET
{
	UISPINNER(int nX, int nY, DWORD dwLayout, PFNUIWIDGET pfnAnswer);
	BOOL IsOnUp(_PARAMS *ptMsg);
	BOOL IsOnDown(_PARAMS *ptMsg);
	virtual ~UISPINNER();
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
	virtual DWORD GetStep(void);
 	DWORD		unobserved_04;
 	int			field_08;
 	int			field_0c;
 	int			nUpX;
 	int			nUpY;
 	int			nDownX;
 	int			nDownY;
 	DWORD		dwWheelStep;
 	int			nArrowHeight;
 	int			nArrowWidth;
 	DWORD		dwSideBySide;
 	DWORD		dwButtonDown;
 	DWORD		dwUpHeld;
 	DWORD		dwDownHeld;
 	PFNUIWIDGET	pfnCallback;
 	DWORD		dwHeldFrames;
 	DWORD		dwPressTick;
 	DWORD		dwLastStepTick;
 	DWORD		dwInPress;
 	HCELFILE	hSpinner;
};

UISPINNER::UISPINNER(int nX, int nY, DWORD dwLayout, PFNUIWIDGET pfnAnswer)
{
	D2CELCONTEXT tCelContext;
	char szPath[260];
	HCELFILE hCelFile;
	D2CEL *hCel;
	int i;

	sprintf(szPath, "%s\\ui\\menu\\spinner", "DATA\\GLOBAL");
	hCelFile = ArchiveLoadCel(szPath, 0);
	field_08 = nX;
	field_0c = nY;
	pfnCallback = pfnAnswer;
	dwSideBySide = dwLayout;
	hSpinner = hCelFile;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hCelFile;
	dwUpHeld = 0;
	dwDownHeld = 0;
	dwButtonDown = 0;
	dwInPress = 0;
	dwHeldFrames = 0;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	hCel = (D2CEL *)D2CMPCelContextGetCel(&tCelContext);
	nArrowHeight = (int)D2CMPCelGetHeight(hCel);
	nArrowWidth = (int)D2CMPCelGetWidth(hCel);
	if (dwSideBySide)
	{
		nUpX = nX + 1;
		nUpY = nY;
		nDownY = nY;
		nDownX = nArrowWidth + nX;
	}
	else
	{
		nUpY = nY;
		nUpX = nX + 1;
		nDownX = nX + 1;
		nDownY = nArrowHeight + nY + 1;
	}
}

UISPINNER::~UISPINNER()
{
	ArchiveFreeCel(hSpinner);
}

void UISPINNER::Draw(void)
{
	D2CELCONTEXT tCelContext;
	int i;

	if (dwDownHeld || dwUpHeld)
	{
		dwHeldFrames++;
		pfnCallback();
	}
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hSpinner;
	tCelContext.dwFrame = dwUpHeld * 2;
	tCelContext.dwDirection = 0;
	D2gfxScaleDrawCel(&tCelContext, nUpX, nUpY, -1, 5, 0);
	tCelContext.dwFrame = dwDownHeld * 2 + 1;
	D2gfxScaleDrawCel(&tCelContext, nDownX, nDownY, -1, 5, 0);
}

BOOL UISPINNER::IsOnUp(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > nUpX && nX < nArrowWidth + nUpX && nY > nUpY - nArrowHeight && nY <= nUpY)
		return TRUE;
	return FALSE;
}

BOOL UISPINNER::IsOnDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > nDownX && nX < nArrowWidth + nDownX && nY > nDownY - nArrowHeight && nY < nDownY)
		return TRUE;
	return FALSE;
}

DWORD UISPINNER::GetValue(void)
{
	if (dwUpHeld)
		return 1;
	return dwDownHeld ? 2 : 0;
}

DWORD UISPINNER::GetStep(void)
{
	DWORD dwTick;
	DWORD dwHeld;

	if (!dwUpHeld && !dwDownHeld)
		return 0;
	if (dwWheelStep)
	{
		dwUpHeld = 0;
		dwDownHeld = 0;
		dwWheelStep = 0;
		return 1;
	}
	dwTick = GetTickCount();
	if (dwInPress)
	{
		dwLastStepTick = dwTick;
		return 1;
	}
	dwHeld = dwTick - dwPressTick;
	if (dwTick - dwLastStepTick < 70)
		return 0;
	dwLastStepTick = dwTick;
	if (dwHeld > 4096)
		return dwHeldFrames * (dwHeld >> 11);
	if (dwHeld > 3000)
		return dwHeldFrames >> 2;
	if (dwHeld > 2000)
		return dwHeldFrames >> 4;
	if (dwHeld > 1000)
		return dwHeldFrames >> 5;
	return 1;
}

DWORD UISPINNER::OnMouseWheel(_PARAMS *ptMsg)
{
	short sDelta;

	sDelta = (short)(ptMsg->dwWParam >> 16);
	if (sDelta > 0)
	{
		dwUpHeld = 1;
		dwDownHeld = 0;
		dwWheelStep = 1;
	}
	else if (sDelta < 0)
	{
		dwUpHeld = 0;
		dwDownHeld = 1;
		dwWheelStep = 1;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
	return 1;
}

DWORD UISPINNER::OnButtonDown(_PARAMS *ptMsg)
{
	dwButtonDown = 1;
	if (IsOnUp(ptMsg))
	{
		dwPressTick = GetTickCount();
		dwUpHeld = 1;
		dwInPress = 1;
		pfnCallback();
		dwInPress = 0;
		return 1;
	}
	if (IsOnDown(ptMsg))
	{
		dwPressTick = GetTickCount();
		dwDownHeld = 1;
		dwInPress = 1;
		pfnCallback();
		dwInPress = 0;
		return 1;
	}
	return 0;
}

DWORD UISPINNER::OnButtonUp(_PARAMS *ptMsg)
{
	if (dwButtonDown)
	{
		dwHeldFrames = 0;
		dwButtonDown = 0;
		if (dwUpHeld == 1)
		{
			dwUpHeld = 0;
			return 1;
		}
		if (dwDownHeld == 1)
		{
			dwDownHeld = 0;
			return 1;
		}
	}
	return 0;
}

DWORD UISPINNER::OnChar(_PARAMS *ptMsg)
{
	return 0;
}

DWORD UISPINNER::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

DWORD UISPINNER::OnUpKey(DWORD dwArg)
{
	return 0;
}

DWORD UISPINNER::OnDownKey(DWORD dwArg)
{
	return 0;
}

DWORD UISPINNER::OnRightKey(DWORD dwArg)
{
	return 0;
}

DWORD UISPINNER::OnLeftKey(DWORD dwArg)
{
	return 0;
}

UITEXTBOX::~UITEXTBOX()
{
	if (ptInner)
		delete ptInner;
}

UITEXTBOX::UITEXTBOX(int nX, int nY, DWORD dwSideBySide, PFNUIWIDGET pfnAnswer)
{
	ptInner = new UISPINNER(nX, nY, dwSideBySide, pfnAnswer);
}

DWORD UITEXTBOX::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

DWORD UITEXTBOX::OnButtonDown(_PARAMS *ptMsg)
{
	return ptInner->OnButtonDown(ptMsg);
}

DWORD UITEXTBOX::OnButtonUp(_PARAMS *ptMsg)
{
	return ptInner->OnButtonUp(ptMsg);
}

DWORD UITEXTBOX::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

void UITEXTBOX::Draw(void)
{
	ptInner->Draw();
}

DWORD UITEXTBOX::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

DWORD UITEXTBOX::OnDownKey(DWORD dwArg)
{
	return ptInner->OnDownKey(dwArg);
}

DWORD UITEXTBOX::OnUpKey(DWORD dwArg)
{
	return ptInner->OnUpKey(dwArg);
}

DWORD UITEXTBOX::OnRightKey(DWORD dwArg)
{
	return ptInner->OnRightKey(dwArg);
}

DWORD UITEXTBOX::OnLeftKey(DWORD dwArg)
{
	return ptInner->OnLeftKey(dwArg);
}

DWORD UITEXTBOX::GetValue(void)
{
	return ptInner->GetValue();
}

DWORD UITEXTBOX::GetStep(DWORD dwArg)
{
	return ptInner->GetStep();
}

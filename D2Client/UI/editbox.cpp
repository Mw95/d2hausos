#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Ui\\editbox.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "D2Lang.h"
#pragma pack(push, 2)
struct EditBoxImplementation : UIWIDGET
{
	EditBoxImplementation(int nX, int nY, int nWidth, int nLines, DWORD dwMax, DWORD dwMaxLength, PFNUIWIDGET pfnAnswer, DWORD dwFont);
	void SetKeyFilter(PFNEDITBOXKEY pfnFilter);
	virtual ~EditBoxImplementation();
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
	virtual DWORD GetText(char *pszText);
	virtual DWORD Nothing(void);
	virtual DWORD SetText(const char *pszText);
	virtual DWORD SetValue(DWORD dwArg);
	virtual DWORD SetWidth(DWORD dwArg);
	virtual DWORD SetKeyRepeat(DWORD dwArg);
	virtual DWORD SetDigitsOnly(DWORD dwArg);
	PFNEDITBOXKEY pfnEditKey;
	int nBoxX;
	int nBoxY;
	int nTextX;
	int nTextY;
	int nBoxWidth;
	int nMaxLines;
	DWORD dwDigitsOnly;
	DWORD dwKeyRepeat;
	Unicode *pwszText;
	Unicode *pwszCursorText;
	DWORD dwMaxValue;
	WORD wMaxTextLength;
	int nCaretPos;
	int nTextLength;
	DWORD dwMouseDown;
	PFNUIWIDGET pfnEditReturn;
	DWORD dwBlinkFrames;
	BOOL fCaretShown;
	DWORD dwBoxFont;
	HCELFILE hCelFile;
	DWORD dwBordered;
};

#pragma pack(pop)

EditBoxImplementation::EditBoxImplementation(int nX, int nY, int nWidth, int nLines, DWORD dwMax, DWORD dwMaxLength, PFNUIWIDGET pfnAnswer, DWORD dwFont)
{
	char szPath[260];

	int nLength;
	int nSize;

	sprintf(szPath, "%s\\ui\\menu\\textslid", "DATA\\GLOBAL");
	hCelFile = ArchiveLoadCel(szPath, 0);
	nLength = (dwMaxLength & 65535);
	nSize = nLength * 2 + 2;
	nBoxX = nX;
	nBoxY = nY;
	dwMouseDown = 0;
	pfnEditReturn = pfnAnswer;
	dwBlinkFrames = 0;
#line 93
	pwszText = (Unicode *)D2ALLOC2(nSize);
	pwszCursorText = (Unicode *)D2ALLOC2(nSize);
	memset(pwszText, 0, (size_t)nSize);
	memset(pwszCursorText, 0, (size_t)nSize);
	nCaretPos = 0;
	nTextLength = 0;
	dwMaxValue = dwMax;
	wMaxTextLength = (WORD)dwMaxLength;
	dwBoxFont = dwFont;
	nTextX = nX + 1;
	nTextY = nY;
	dwDigitsOnly = 1;
	fCaretShown = 1;
	char szDigits[11] = "0000000000";
	Unicode wszDigits[11];
	D2WinFontSet(dwBoxFont);
	Unicode::win2Unicode(wszDigits, szDigits, 11);
	if (nWidth <= 0)
		nBoxWidth = D2WinFontGetTextWidth(wszDigits) / 10 * (nLength + 2);
	else
		nBoxWidth = nWidth;
	if (nLines <= 0)
	{
		nMaxLines = 1;
		dwBordered = 1;
	}
	else
	{
		nMaxLines = nLines;
		dwBordered = 0;
	}
	dwKeyRepeat = 0;
	pfnEditKey = NULL;
}

EditBoxImplementation::~EditBoxImplementation()
{
	if (pwszText)
	{
#line 142
		D2FREE2(pwszText);
		pwszText = NULL;
	}
	if (pwszCursorText)
	{
		D2FREE2(pwszCursorText);
		pwszCursorText = NULL;
	}
	ArchiveFreeCel(hCelFile);
}

DWORD EditBoxImplementation::SetDigitsOnly(DWORD dwArg)
{
	dwDigitsOnly = dwArg;
	return dwArg;
}

void EditBoxImplementation::Draw(void)
{
	char szCursor[2];
	DWORD dwLines;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	int nDrawn;
	BOOL fCursor;
	int nChars;
	int nLength;
	int nCut;
	int nFirst;

	dwBlinkFrames++;
	if (dwBordered)
		GfxDrawRect(nTextX - 10, nTextY - 16, nBoxWidth, 18, 0, 2);
	D2WinFontSet(dwBoxFont);
	Unicode wszCursor[2];
	szCursor[1] = 0;
	szCursor[0] = '_';
	Unicode wszLine[200];
	Unicode::win2Unicode(wszCursor, szCursor, 2);
	if ((fCaretShown && dwBlinkFrames % 20 == 0) || (!fCaretShown && dwBlinkFrames % 10 == 0))
		fCaretShown = !fCaretShown;
	if (nMaxLines == 1)
	{
		nFirst = 0;
		if (D2WinFontGetTextWidth(pwszText) > nBoxWidth)
		{
			nLength = Unicode::strlen(pwszText);
			for (nFirst = 0; nFirst < nLength; nFirst++)
			{
				if (D2WinFontGetTextWidth(&pwszText[nFirst]) <= nBoxWidth)
					break;
			}
		}
		D2WinFontDrawText(&pwszText[nFirst], nTextX, nTextY, 0, 0);
		if (nCaretPos < wMaxTextLength && fCaretShown && nCaretPos <= nTextLength)
		{
			if (Unicode::strlen(&pwszText[nFirst]))
			{
				Unicode::strcpy(pwszCursorText, pwszText);
				pwszCursorText[nCaretPos] = 0;
				D2WinFontDrawText(wszCursor, D2WinFontGetTextWidth(pwszCursorText) + nTextX, nTextY, 0, 0);
			}
			else
				D2WinFontDrawText(wszCursor, nTextX, nTextY, 0, 0);
		}
		return;
	}
	ptLine = (TEXTLINE *)D2WinFontBreakText(pwszText, (int *)&dwLines, nBoxWidth);
	nChars = 0;
	nDrawn = 0;
	fCursor = FALSE;
	while (ptLine)
	{
		D2WinFontDrawText(ptLine->pwszText, nTextX, nTextY + 20 * nDrawn, 0, 0);
		nLength = Unicode::strlen(ptLine->pwszText);
		ptNext = ptLine->ptNext;
		nChars += nLength;
		nDrawn++;
		if (nCaretPos < wMaxTextLength && fCaretShown && nChars >= nCaretPos && !fCursor)
		{
			fCursor = TRUE;
			nCut = nCaretPos - nChars + nLength;
			if (nCut < 0)
				nCut = 0;
			if (Unicode::strlen(ptLine->pwszText))
			{
				if (Unicode::strlen(ptLine->pwszText) > 199)
					return;
				Unicode::strcpy(wszLine, ptLine->pwszText);
				wszLine[nCut] = 0;
				D2WinFontDrawText(wszCursor, D2WinFontGetTextWidth(wszLine) + nTextX, nTextY + 20 * (nDrawn - 1), 0, 0);
			}
			else
				D2WinFontDrawText(wszCursor, nTextX, nTextY + 20 * (nDrawn - 1), 0, 0);
		}
#line 259
		D2FREE2(ptLine->pwszText);
		D2FREE2(ptLine);
		ptLine = ptNext;
	}
	if (nDrawn == 0 && fCaretShown)
		D2WinFontDrawText(wszCursor, nTextX, nTextY, 0, 0);
}

DWORD EditBoxImplementation::SetValue(DWORD dwArg)
{
	char szNumber[20];
	DWORD dwLength;

	sprintf(szNumber, "%d", dwArg);
	dwLength = strlen(szNumber);
	if (dwLength > wMaxTextLength)
		szNumber[wMaxTextLength - 1] = 0;
	Unicode::win2Unicode(pwszText, szNumber, wMaxTextLength);
	nCaretPos = Unicode::strlen(pwszText);
	nTextLength = nCaretPos;
	return nTextLength;
}

DWORD EditBoxImplementation::SetText(const char *pszText)
{
	Unicode::win2Unicode(pwszText, pszText, wMaxTextLength);
	nCaretPos = Unicode::strlen(pwszText);
	nTextLength = nCaretPos;
	return nTextLength;
}

int EditBoxImplementation::GetSelection(void)
{
	char szText[100];
	int nValue;

	if (!Unicode::strlen(pwszText))
		return 0;
	Unicode::toUtf(szText, pwszText, wMaxTextLength);
	nValue = atoi(szText);
	return (nValue > (int)dwMaxValue ? 0 : nValue);
}

DWORD EditBoxImplementation::GetText(char *pszText)
{
	const Unicode *pwszSrc = pwszText;

	return (DWORD)Unicode::toUtf(pszText, pwszSrc, wMaxTextLength);
}

DWORD EditBoxImplementation::Nothing(void)
{
	return 0;
}

int EditBoxImplementation::OnMouseDown(_PARAMS *ptMsg)
{
	dwMouseDown = 1;
	return 0;
}

DWORD EditBoxImplementation::OnMouseWheel(_PARAMS *ptMsg)
{
	return 0;
}

int EditBoxImplementation::OnMouseUp(_PARAMS *ptMsg)
{
	if (dwMouseDown)
	{
		dwBlinkFrames = 0;
		dwMouseDown = 0;
	}
	return 0;
}

DWORD EditBoxImplementation::OnChar(_PARAMS *ptMsg)
{
	DWORD dwLines;
	char szText[2048];
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	BYTE bKey;
	DWORD dwTaken;
	int i;

	if (!dwKeyRepeat && (ptMsg->dwLParam & 1073741824))
		return 1;
	if (ptMsg->dwWParam > 127)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return 1;
	}
	bKey = (BYTE)ptMsg->dwWParam;
	if (pfnEditKey)
		dwTaken = pfnEditKey(this, ptMsg);
	else if (dwDigitsOnly)
		dwTaken = isdigit((char)bKey);
	else
	{
		dwTaken = D2WinFontIsValidChar(bKey);
		if (bKey == 13 || bKey == 27)
		{
			pfnEditReturn();
			ptMsg->dwResult = 0;
			ptMsg->dwHandled = 1;
			SMsgBreakHandlerChain(ptMsg);
			return 1;
		}
	}
	if (bKey == 8)
	{
		if (nTextLength > 0)
		{
			if (nCaretPos != nTextLength && nCaretPos != 0)
			{
				for (i = nCaretPos - 1; i < (nTextLength < wMaxTextLength ? nTextLength : wMaxTextLength) - 1; i++)
					pwszText[i] = pwszText[i + 1];
			}
			pwszText[nTextLength - 1] = 0;
			nTextLength--;
		}
		if (nCaretPos != 0)
			nCaretPos--;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return 1;
	}
	if (bKey == 46)
	{
		if (nTextLength > 0 && nCaretPos != nTextLength)
		{
			for (i = nCaretPos; i < (nTextLength < wMaxTextLength ? nTextLength : wMaxTextLength); i++)
				pwszText[i] = pwszText[i + 1];
			pwszText[nTextLength - 1] = 0;
			nTextLength--;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return 1;
	}
	if (dwTaken)
	{
		if (nTextLength < wMaxTextLength - 1)
		{
			if (nCaretPos == nTextLength)
			{
				pwszText[nCaretPos] = (WORD)(short)(char)bKey;
				nCaretPos++;
				pwszText[nCaretPos] = 0;
				nTextLength++;
			}
			else
			{
				i = nTextLength < wMaxTextLength ? nTextLength : wMaxTextLength;
				for (; i >= nCaretPos; i--)
					pwszText[i] = pwszText[i - 1];
				if (nTextLength < wMaxTextLength)
					nTextLength++;
				pwszText[nTextLength] = 0;
				pwszText[nCaretPos] = (WORD)(short)(char)bKey;
			}
		}
		if (nTextLength != 0)
		{
			D2WinFontSet(dwBoxFont);
			ptLine = (TEXTLINE *)D2WinFontBreakText(pwszText, (int *)&dwLines, nBoxWidth);
			while (ptLine)
			{
				ptNext = ptLine->ptNext;
#line 515
				D2FREE2(ptLine->pwszText);
				D2FREE2(ptLine);
				ptLine = ptNext;
			}
			if ((int)dwLines > nMaxLines)
			{
				nTextLength--;
				nCaretPos--;
				pwszText[nTextLength] = 0;
			}
		}
		if (!pfnEditKey && Unicode::strlen(pwszText))
		{
			if (dwDigitsOnly)
			{
				Unicode::toUtf(szText, pwszText, wMaxTextLength);
				if ((DWORD)atoi(szText) > dwMaxValue)
				{
					sprintf(szText, "%d", dwMaxValue);
					memset(pwszText, 0, (size_t)wMaxTextLength * 2);
					Unicode::win2Unicode(pwszText, szText, wMaxTextLength);
					nTextLength = Unicode::strlen(pwszText);
					nCaretPos = nTextLength;
				}
			}
			else
				nTextLength = Unicode::strlen(pwszText);
		}
	}
	if (!dwTaken && (bKey == 32 || bKey == 27 || bKey == 13))
		return 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	return 1;
}

DWORD EditBoxImplementation::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

int EditBoxImplementation::OnArrowUp(_PARAMS *ptMsg)
{
	return 0;
}

int EditBoxImplementation::OnArrowDown(_PARAMS *ptMsg)
{
	return 0;
}

void EditBoxImplementation::SetKeyFilter(PFNEDITBOXKEY pfnFilter)
{
	pfnEditKey = pfnFilter;
}

DWORD EditBoxImplementation::SetWidth(DWORD dwArg)
{
	nBoxWidth = dwArg;
	return dwArg;
}

DWORD EditBoxImplementation::SetKeyRepeat(DWORD dwArg)
{
	dwKeyRepeat = dwArg;
	return dwArg;
}

int EditBoxImplementation::OnArrowRight(_PARAMS *ptMsg)
{
	if (nCaretPos < nTextLength)
		nCaretPos++;
	return 1;
}

int EditBoxImplementation::OnArrowLeft(_PARAMS *ptMsg)
{
	if (nCaretPos > 0)
		nCaretPos--;
	return 1;
}

EditBoxWrapper::~EditBoxWrapper()
{
	if (ptInner)
		delete ptInner;
}

EditBoxWrapper::EditBoxWrapper(int nX, int nY, int nWidth, int nLines, DWORD dwMax, DWORD dwMaxLength, PFNUIWIDGET pfnAnswer, DWORD dwFont)
{
	ptInner = new EditBoxImplementation(nX, nY, nWidth, nLines, dwMax, dwMaxLength, pfnAnswer, dwFont);
}

DWORD EditBoxWrapper::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

int EditBoxWrapper::OnMouseDown(_PARAMS *ptMsg)
{
	return ptInner->OnMouseDown(ptMsg);
}

int EditBoxWrapper::OnMouseUp(_PARAMS *ptMsg)
{
	return ptInner->OnMouseUp(ptMsg);
}

DWORD EditBoxWrapper::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

void EditBoxWrapper::Draw(void)
{
	ptInner->Draw();
}

DWORD EditBoxWrapper::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

int EditBoxWrapper::OnArrowDown(_PARAMS *ptMsg)
{
	return ptInner->OnArrowDown(ptMsg);
}

int EditBoxWrapper::OnArrowUp(_PARAMS *ptMsg)
{
	return ptInner->OnArrowUp(ptMsg);
}

int EditBoxWrapper::OnArrowRight(_PARAMS *ptMsg)
{
	return ptInner->OnArrowRight(ptMsg);
}

int EditBoxWrapper::OnArrowLeft(_PARAMS *ptMsg)
{
	return ptInner->OnArrowLeft(ptMsg);
}

int EditBoxWrapper::GetSelection(void)
{
	return ptInner->GetSelection();
}

DWORD EditBoxWrapper::Nothing(DWORD dwArg)
{
	return ptInner->Nothing();
}

DWORD EditBoxWrapper::SetValue(DWORD dwArg)
{
	return ptInner->SetValue(dwArg);
}

DWORD EditBoxWrapper::SetText(const char *pszText)
{
	return ptInner->SetText(pszText);
}

DWORD EditBoxWrapper::GetText(char *pszText)
{
	return ptInner->GetText(pszText);
}

void EditBoxWrapper::SetKeyFilter(PFNEDITBOXKEY pfnFilter)
{
	ptInner->pfnEditKey = pfnFilter;
}

DWORD EditBoxWrapper::SetWidth(DWORD dwArg)
{
	return ptInner->SetWidth(dwArg);
}

DWORD EditBoxWrapper::SetKeyRepeat(DWORD dwArg)
{
	return ptInner->SetKeyRepeat(dwArg);
}

DWORD EditBoxWrapper::SetDigitsOnly(DWORD dwArg)
{
	return ptInner->SetDigitsOnly(dwArg);
}

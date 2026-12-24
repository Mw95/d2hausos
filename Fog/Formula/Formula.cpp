/* The statement logic of FogFormulaEval follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <windows.h>
#include <ctype.h>
#include "FogLocal.h"
#include "Formula/Formula.h"

void __cdecl ErrorManagerLog(const char *pszFormat, ...);

#define FORMULA_MAX_STACK 64
#define FORMULA_MAX_NAME 256

enum
{
	OP_END = 0,
	OP_CALL = 1,
	OP_OPEN = 2,
	OP_COMMA = 3,
	OP_VALUE8 = 4,
	OP_VALUE16 = 5,
	OP_VALUE32 = 6,
	OP_CONST8 = 7,
	OP_CONST16 = 8,
	OP_CONST32 = 9,
	OP_LESS = 10,
	OP_GREATER = 11,
	OP_LESSEQUAL = 12,
	OP_GREATEREQUAL = 13,
	OP_EQUAL = 14,
	OP_NOTEQUAL = 15,
	OP_ADD = 16,
	OP_SUBTRACT = 17,
	OP_MULTIPLY = 18,
	OP_DIVIDE = 19,
	OP_POWER = 20,
	OP_NEGATE = 21,
	OP_SELECT = 22,
	OP_COLON = 23
};

enum
{
	FORMULA_TOKEN_OPEN,
	FORMULA_TOKEN_CLOSE,
	FORMULA_TOKEN_COMMA,
	FORMULA_TOKEN_PLUS,
	FORMULA_TOKEN_MINUS,
	FORMULA_TOKEN_MULTIPLY,
	FORMULA_TOKEN_DIVIDE,
	FORMULA_TOKEN_SELECT,
	FORMULA_TOKEN_COLON,
	FORMULA_TOKEN_POWER,
	FORMULA_TOKEN_LESSEQUAL,
	FORMULA_TOKEN_LESS,
	FORMULA_TOKEN_GREATER,
	FORMULA_TOKEN_GREATEREQUAL,
	FORMULA_TOKEN_EQUAL,
	FORMULA_TOKEN_NOTEQUAL,
	FORMULA_TOKEN_CONST,
	FORMULA_TOKEN_VALUE,
	FORMULA_TOKEN_FUNCTION
};

struct FORMULASTACK
{
	int anValue[FORMULA_MAX_STACK];
	int nCount;
};

struct FORMULAOPS
{
	BYTE acOp[FORMULA_MAX_STACK];
	int anValue[FORMULA_MAX_STACK];
	int nCount;
	int nDepth;
};

static const BYTE sacPriority[OP_COLON] =
{
	0x17, 0x01, 0x02, 0x03, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x11, 0x11, 0x13, 0x13, 0x14, 0x15, 0x16
};

inline void FormulaPush(FORMULASTACK *pStack, int nValue)
{
	if (pStack->nCount < FORMULA_MAX_STACK)
	{
		pStack->anValue[pStack->nCount++] = nValue;
	}
}

inline int FormulaPop(FORMULASTACK *pStack)
{
	if (pStack->nCount <= 0)
		return 0;
	return pStack->anValue[--pStack->nCount];
}

int WINAPI FogFormulaEval(const BYTE *pbCode, int nSize, FORMULAVALUEPROC pfnValue, const FORMULAFUNCTION *pFunctions, int nFunctions, void *pUser)
{
	FORMULASTACK tStack;
	const BYTE *pb;

	if (nSize <= 0)
		return 0;
	tStack.nCount = 0;
	pb = pbCode;
	do
	{
		BYTE cOp;
		if (pb - pbCode >= nSize)
			break;
		cOp = *pb++;
		switch (cOp)
		{
		case OP_VALUE8:
			if (pfnValue == NULL || pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, pfnValue(*pb, pUser));
			pb++;
			break;
		case OP_VALUE16:
			if (pfnValue == NULL || pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, pfnValue(*(short *)pb, pUser));
			pb += 2;
			break;
		case OP_VALUE32:
			if (pfnValue == NULL || pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, pfnValue(*(int *)pb, pUser));
			pb += 4;
			break;
		case OP_CONST8:
			if (pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, *(char *)pb);
			pb++;
			break;
		case OP_CONST16:
			if (pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, *(short *)pb);
			pb += 2;
			break;
		case OP_CONST32:
			if (pb - pbCode >= nSize)
				return 0;
			FormulaPush(&tStack, *(int *)pb);
			pb += 4;
			break;
		case OP_CALL:
		{
			int n = *pb++;
			if (n >= nFunctions)
			{
				FormulaPush(&tStack, 0);
				break;
			}
			int nParams = pFunctions[n].nParams;
			if (nParams == 3)
			{
				int c = FormulaPop(&tStack);
				int b = FormulaPop(&tStack);
				int a = FormulaPop(&tStack);
				FormulaPush(&tStack, pFunctions[n].pfn(a, b, c, pUser));
				break;
			}
			if (nParams == 2)
			{
				int b = FormulaPop(&tStack);
				int a = FormulaPop(&tStack);
				FormulaPush(&tStack, pFunctions[n].pfn(a, b, 0, pUser));
				break;
			}
			if (nParams == 1)
			{
				int a = FormulaPop(&tStack);
				FormulaPush(&tStack, pFunctions[n].pfn(a, 0, 0, pUser));
				break;
			}
			if (nParams == 0)
			{
				FormulaPush(&tStack, pFunctions[n].pfn(0, 0, 0, pUser));
				break;
			}
			FormulaPush(&tStack, 0);
			break;
		}
		case OP_ADD:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a + b;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_SUBTRACT:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a - b;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_MULTIPLY:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a * b;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_DIVIDE:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			if (b != 0)
				FormulaPush(&tStack, a / b);
			else
				FormulaPush(&tStack, 0);
			break;
		}
		case OP_NEGATE:
		{
			int a = FormulaPop(&tStack);
			FormulaPush(&tStack, -a);
			break;
		}
		case OP_SELECT:
		{
			int c = FormulaPop(&tStack);
			int b = FormulaPop(&tStack);
			FormulaPush(&tStack, FormulaPop(&tStack) ? b : c);
			break;
		}
		case OP_POWER:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a;
			if (b > 0)
			{
				while (b > 1)
				{
					nResult *= a;
					b--;
				}
			}
			else
				nResult = 1;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_LESS:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a < b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_LESSEQUAL:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a <= b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_GREATER:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a > b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_GREATEREQUAL:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a >= b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_EQUAL:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a == b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		case OP_NOTEQUAL:
		{
			int b = FormulaPop(&tStack);
			int a = FormulaPop(&tStack);
			int nResult = a != b ? TRUE : FALSE;
			FormulaPush(&tStack, nResult);
			break;
		}
		default:
			if (tStack.nCount == 0)
				return 0;
			return FormulaPop(&tStack);
		}
	} while (TRUE);
	return 0;
}

inline BOOL FormulaCanReduce(BYTE cWaiting, BYTE cNew)
{
	if (cWaiting == OP_CALL || cNew == OP_CALL)
		return FALSE;
	if (cWaiting >= OP_COLON)
		return FALSE;
	return sacPriority[cWaiting] >= cNew;
}

inline int FormulaCountParams(FORMULAPARAMSPROC pfnParams, BYTE cOp, int nFunction)
{
	int n;
	switch (cOp)
	{
	case OP_SELECT:
		n = 3;
		break;
	case OP_LESS:
	case OP_GREATER:
	case OP_LESSEQUAL:
	case OP_GREATEREQUAL:
	case OP_EQUAL:
	case OP_NOTEQUAL:
	case OP_ADD:
	case OP_SUBTRACT:
	case OP_MULTIPLY:
	case OP_DIVIDE:
	case OP_POWER:
		n = 2;
		break;
	case OP_NEGATE:
		n = 1;
		break;
	case OP_CALL:
		if (pfnParams)
			return pfnParams(nFunction);
		n = 2;
		break;
	default:
		n = 0;
		break;
	}
	return n;
}

inline BYTE *FormulaAddOperator(BYTE *pb, BYTE *pbCode, int nSize, FORMULAOPS *pOps, BYTE cOp, FORMULAPARAMSPROC pfnParams, int nValue)
{
	while (pOps->nCount > 0)
	{
		BYTE cWaiting = pOps->acOp[pOps->nCount - 1];
		int nParams;
		if (!FormulaCanReduce(cWaiting, cOp))
			break;
		nParams = FormulaCountParams(pfnParams, cWaiting, nValue);
		if (pOps->nDepth < nParams)
		{
			*pbCode = 0;
			return NULL;
		}
		if (pb - pbCode >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = cWaiting;
		pOps->nCount--;
		pOps->nDepth += 1 - nParams;
	}
	if (cOp != OP_COLON && cOp != OP_COMMA && cOp != OP_END)
	{
		if (pOps->nCount >= FORMULA_MAX_STACK)
		{
			*pbCode = 0;
			return NULL;
		}
		pOps->acOp[pOps->nCount] = cOp;
		pOps->anValue[pOps->nCount] = nValue;
		pOps->nCount++;
	}
	if (cOp == OP_END)
	{
		if (pb == pbCode)
			return NULL;
		if (pb - pbCode >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_END;
	}
	return pb;
}

inline BYTE *FormulaAddConst(BYTE *pb, BYTE *pbCode, int nSize, FORMULAOPS *pOps, int nValue)
{
	if (nValue >= -128 && nValue <= 127)
	{
		if (pb - pbCode >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_CONST8;
		*pb++ = (BYTE)nValue;
	}
	else if (nValue >= -32768 && nValue <= 32767)
	{
		if (pb - pbCode + 3 >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_CONST16;
		*(short *)pb = (short)nValue;
		pb += 2;
	}
	else
	{
		if (pb - pbCode + 5 >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_CONST32;
		*(int *)pb = nValue;
		pb += 4;
	}
	pOps->nDepth++;
	return pb;
}

inline BYTE *FormulaAddValue(BYTE *pb, BYTE *pbCode, int nSize, FORMULAOPS *pOps, int nValue)
{
	if (nValue >= -128 && nValue <= 127)
	{
		if (pb - pbCode >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_VALUE8;
		*pb++ = (BYTE)nValue;
	}
	else if (nValue >= -32768 && nValue <= 32767)
	{
		if (pb - pbCode + 3 >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_VALUE16;
		*(short *)pb = (short)nValue;
		pb += 2;
	}
	else
	{
		if (pb - pbCode + 5 >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = OP_VALUE32;
		*(int *)pb = nValue;
		pb += 4;
	}
	pOps->nDepth++;
	return pb;
}

inline BYTE *FormulaAddFunction(BYTE *pb, BYTE *pbCode, int nSize, FORMULAOPS *pOps, FORMULAPARAMSPROC pfnParams, int nFunction)
{
	while (pOps->nCount > 0)
	{
		BYTE cWaiting = pOps->acOp[pOps->nCount - 1];
		int nParams;
		if (!FormulaCanReduce(cWaiting, OP_CALL))
			break;
		nParams = FormulaCountParams(pfnParams, cWaiting, nFunction);
		if (pOps->nDepth < nParams)
		{
			*pbCode = 0;
			return NULL;
		}
		if (pb - pbCode >= nSize)
		{
			*pbCode = 0;
			return NULL;
		}
		*pb++ = cWaiting;
		if (cWaiting == OP_CALL)
			*pb++ = (BYTE)nFunction;
		pOps->nCount--;
		pOps->nDepth += 1 - nParams;
	}
	if (pOps->nCount >= FORMULA_MAX_STACK)
	{
		*pbCode = 0;
		return NULL;
	}
	pOps->acOp[pOps->nCount] = OP_CALL;
	pOps->anValue[pOps->nCount] = nFunction;
	pOps->nCount++;
	return pb;
}

inline BYTE *FormulaAddOpen(BYTE *pb, FORMULAOPS *pOps)
{
	if (pOps->nCount >= FORMULA_MAX_STACK)
		return NULL;
	pOps->acOp[pOps->nCount] = OP_OPEN;
	pOps->nCount++;
	return pb;
}

inline const char *FormulaGetToken(const char *psz, BYTE *pcToken, int *pnValue, FORMULAOPS *pOps, FORMULAFUNCTIONPROC pfnFunction, FORMULANAMEPROC pfnName)
{
	char szName[FORMULA_MAX_NAME];
	int n, nLength, nOperator, nFunction;

	while (*psz && (isspace(*psz) || *psz == '"'))
		psz++;
	if (isdigit(*psz))
	{
		*pcToken = FORMULA_TOKEN_CONST;
		*pnValue = *psz++ - '0';
		while (isdigit(*psz))
			*pnValue = *pnValue * 10 + *psz++ - '0';
		return psz;
	}
	if (*psz == '\'')
	{
		int bConst;
		psz++;
		szName[0] = *psz++;
		nLength = 1;
		while (*psz && *psz != '\'')
		{
			if (nLength < FORMULA_MAX_NAME - 1)
			{
				szName[nLength] = *psz;
				nLength++;
			}
			psz++;
		}
		if (*psz)
			psz++;
		szName[nLength] = 0;
		bConst = FALSE;
		nOperator = pOps->acOp[pOps->nCount - 1];
		nFunction = pOps->anValue[pOps->nCount - 1];
		n = pfnName(szName, &bConst, nOperator, nFunction);
		if (n >= 0)
		{
			if (bConst)
				*pcToken = FORMULA_TOKEN_CONST;
			else
				*pcToken = FORMULA_TOKEN_VALUE;
			*pnValue = n;
			return psz;
		}
		*pcToken = FORMULA_TOKEN_CONST;
		*pnValue = 0;
		return psz;
	}
	if (isalpha(*psz))
	{
		int bConst;
		szName[0] = *psz++;
		nLength = 1;
		while (isalnum(*psz))
		{
			if (nLength < FORMULA_MAX_NAME - 1)
			{
				szName[nLength] = *psz;
				nLength++;
			}
			psz++;
		}
		szName[nLength] = 0;
		while (*psz && isspace(*psz))
			psz++;
		if (*psz && *psz == '(')
		{
			n = pfnFunction(szName);
			if (n >= 0)
			{
				*pcToken = FORMULA_TOKEN_FUNCTION;
				*pnValue = n;
				psz++;
				return psz;
			}
		}
		bConst = FALSE;
		nOperator = pOps->acOp[pOps->nCount - 1];
		nFunction = pOps->anValue[pOps->nCount - 1];
		n = pfnName(szName, &bConst, nOperator, nFunction);
		if (n >= 0)
		{
			if (bConst)
				*pcToken = FORMULA_TOKEN_CONST;
			else
				*pcToken = FORMULA_TOKEN_VALUE;
			*pnValue = n;
			return psz;
		}
		*pcToken = FORMULA_TOKEN_CONST;
		*pnValue = 0;
		return psz;
	}
	switch (*psz)
	{
	case '\0':
		return NULL;
	case '(':
		*pcToken = FORMULA_TOKEN_OPEN;
		psz++;
		return psz;
	case ')':
		*pcToken = FORMULA_TOKEN_CLOSE;
		psz++;
		return psz;
	case '+':
		*pcToken = FORMULA_TOKEN_PLUS;
		psz++;
		return psz;
	case '-':
		*pcToken = FORMULA_TOKEN_MINUS;
		psz++;
		return psz;
	case '*':
		*pcToken = FORMULA_TOKEN_MULTIPLY;
		psz++;
		return psz;
	case '/':
		*pcToken = FORMULA_TOKEN_DIVIDE;
		psz++;
		return psz;
	case '?':
		*pcToken = FORMULA_TOKEN_SELECT;
		psz++;
		return psz;
	case ':':
		*pcToken = FORMULA_TOKEN_COLON;
		psz++;
		return psz;
	case '^':
		*pcToken = FORMULA_TOKEN_POWER;
		psz++;
		return psz;
	case ',':
		*pcToken = FORMULA_TOKEN_COMMA;
		psz++;
		return psz;
	case '<':
		psz++;
		if (*psz == '=')
		{
			*pcToken = FORMULA_TOKEN_LESSEQUAL;
			psz++;
			return psz;
		}
		*pcToken = FORMULA_TOKEN_LESS;
		return psz;
	case '>':
		psz++;
		if (*psz == '=')
		{
			*pcToken = FORMULA_TOKEN_GREATEREQUAL;
			psz++;
			return psz;
		}
		*pcToken = FORMULA_TOKEN_GREATER;
		return psz;
	case '!':
		psz++;
		if (*psz == '=')
		{
			*pcToken = FORMULA_TOKEN_NOTEQUAL;
			psz++;
			return psz;
		}
		break;
	case '=':
		psz++;
		if (*psz == '=')
		{
			*pcToken = FORMULA_TOKEN_EQUAL;
			psz++;
			return psz;
		}
		break;
	case '.':
	{
		int bConst;
		psz++;
		szName[0] = *psz++;
		nLength = 1;
		while (isalnum(*psz))
		{
			if (nLength < FORMULA_MAX_NAME - 1)
			{
				szName[nLength] = *psz;
				nLength++;
			}
			psz++;
		}
		szName[nLength] = 0;
		bConst = FALSE;
		nOperator = pOps->acOp[pOps->nCount - 1];
		nFunction = pOps->anValue[pOps->nCount - 1];
		n = pfnName(szName, &bConst, nOperator, nFunction);
		if (n < 0)
			break;
		*pcToken = FORMULA_TOKEN_CONST;
		*pnValue = n;
		return psz;
	}
	default:
		return NULL;
	}
	ErrorManagerLog("Error processing BBE");
	return NULL;
}

int WINAPI FogFormulaCompile(const char *pszText, BYTE *pbCode, int nSize, FORMULAFUNCTIONPROC pfnFunction, FORMULAPARAMSPROC pfnParams, FORMULANAMEPROC pfnName)
{
	FORMULAOPS tOps;
	BYTE *pb;
	BYTE cToken;
	int nValue;
	BOOL bOperand;
	BOOL bVariable;

	tOps.nCount = 0;
	tOps.nDepth = 0;
	pb = pbCode;
	bOperand = FALSE;
	bVariable = FALSE;
	nValue = 0;
	while ((pszText = FormulaGetToken(pszText, &cToken, &nValue, &tOps, pfnFunction, pfnName)) != NULL)
	{
		switch (cToken)
		{
		case FORMULA_TOKEN_OPEN:
			pb = FormulaAddOpen(pb, &tOps);
			break;
		case FORMULA_TOKEN_CLOSE:
			while (tOps.nCount > 0)
			{
				BYTE cOp = tOps.acOp[tOps.nCount - 1];
				int nFunction, nParams;
				if (cOp == OP_OPEN)
					break;
				nFunction = tOps.anValue[tOps.nCount - 1];
				nParams = FormulaCountParams(pfnParams, cOp, nFunction);
				if (tOps.nDepth < nParams)
				{
					*pbCode = 0;
					return 0;
				}
				if (pb - pbCode >= nSize)
				{
					*pbCode = 0;
					return 0;
				}
				tOps.nDepth += 1 - nParams;
				*pb++ = cOp;
				if (cOp == OP_CALL)
				{
					if (pb - pbCode >= nSize)
					{
						*pbCode = 0;
						return 0;
					}
					*pb++ = (BYTE)nFunction;
					break;
				}
				tOps.nCount--;
			}
			if (tOps.nCount <= 0 || (tOps.acOp[tOps.nCount - 1] != OP_OPEN && tOps.acOp[tOps.nCount - 1] != OP_CALL))
			{
				*pbCode = 0;
				return 0;
			}
			tOps.nCount--;
			break;
		case FORMULA_TOKEN_CONST:
			pb = FormulaAddConst(pb, pbCode, nSize, &tOps, nValue);
			bOperand = TRUE;
			break;
		case FORMULA_TOKEN_VALUE:
			pb = FormulaAddValue(pb, pbCode, nSize, &tOps, nValue);
			bOperand = TRUE;
			bVariable = TRUE;
			break;
		case FORMULA_TOKEN_FUNCTION:
			pb = FormulaAddFunction(pb, pbCode, nSize, &tOps, pfnParams, nValue);
			bOperand = TRUE;
			bVariable = TRUE;
			break;
		case FORMULA_TOKEN_PLUS:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_ADD, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_MINUS:
			if (bOperand)
				pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_SUBTRACT, NULL, 0);
			else
				pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_NEGATE, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_MULTIPLY:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_MULTIPLY, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_DIVIDE:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_DIVIDE, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_POWER:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_POWER, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_LESS:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_LESS, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_LESSEQUAL:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_LESSEQUAL, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_GREATER:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_GREATER, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_GREATEREQUAL:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_GREATEREQUAL, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_EQUAL:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_EQUAL, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_NOTEQUAL:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_NOTEQUAL, NULL, 0);
			bOperand = FALSE;
			break;
		case FORMULA_TOKEN_SELECT:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_SELECT, NULL, 0);
			break;
		case FORMULA_TOKEN_COLON:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_COLON, NULL, 0);
			break;
		case FORMULA_TOKEN_COMMA:
			pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_COMMA, NULL, 0);
			break;
		}
		if (pb == NULL)
		{
			*pbCode = 0;
			return 0;
		}
		nValue = 0;
	}
	pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_END, NULL, 0);
	if (pb == NULL)
	{
		*pbCode = 0;
		return 0;
	}
	if (!bVariable)
	{
		nValue = FogFormulaEval(pbCode, pb - pbCode, NULL, NULL, 0, NULL);
		pb = FormulaAddConst(pbCode, pbCode, nSize, &tOps, nValue);
		pb = FormulaAddOperator(pb, pbCode, nSize, &tOps, OP_END, NULL, 0);
	}
	return pb - pbCode;
}

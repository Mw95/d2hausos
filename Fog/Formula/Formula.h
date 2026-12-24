#ifndef D2RE_FORMULA_H
#define D2RE_FORMULA_H

typedef int (*FORMULAVALUEPROC)(int nValue, void *pUser);
typedef int (*FORMULAPROC)(int nParam1, int nParam2, int nParam3, void *pUser);
typedef int (*FORMULAFUNCTIONPROC)(const char *pszName);
typedef int (*FORMULAPARAMSPROC)(int nFunction);
typedef int (*FORMULANAMEPROC)(const char *pszName, int *pbConst, int nLastOp, int nLastFunction);

struct FORMULAFUNCTION
{
	FORMULAPROC pfn;
	int nParams;
};

int WINAPI FogFormulaEval(const BYTE *pbCode, int nSize, FORMULAVALUEPROC pfnValue, const FORMULAFUNCTION *pFunctions, int nFunctions, void *pUser);
int WINAPI FogFormulaCompile(const char *pszText, BYTE *pbCode, int nSize, FORMULAFUNCTIONPROC pfnFunction, FORMULAPARAMSPROC pfnParams, FORMULANAMEPROC pfnName);

#endif

#ifndef TBLINLINES_H
#define TBLINLINES_H

#ifdef DataTblsGetSkills_IN_FILE
__inline PTSKILLSTXT DataTblsGetSkills(int nRow);
#else
__inline PTSKILLSTXT DataTblsGetSkills(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSkills)
		return NULL;
	return &sgptDataTables->ptSkillsTxt[nRow];
}
#endif

__inline PTMISSILESTXT DataTblsGetMissiles(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumMissiles)
		return NULL;
	return &sgptDataTables->ptMissilesTxt[nRow];
}

#define DataTblsGetMonStats(nRow) DataTblsGetMonStatsT((int)(nRow))
template <class T> __inline PTMONSTATS __fastcall DataTblsGetMonStatsT(T nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nMonsterStats)
		return NULL;
	return &sgptDataTables->ptMonsterStats[nRow];
}

#ifdef DataTblsGetMonStats2_IN_FILE
__inline PTMONSTATS2TXT DataTblsGetMonStats2(int nRow);
#else
__inline PTMONSTATS2TXT DataTblsGetMonStats2(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return &sgptDataTables->ptMonStats2Txt[nRow];
}
#endif

__inline PTSKILLDESCTXT DataTblsGetSkillDesc(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSkillDescs)
		return NULL;
	return &sgptDataTables->ptSkillDescTxt[nRow];
}

__inline PTSKILLDESCTXT SkillGetDescRow(int nSkill)
{
	PTSKILLSTXT ptSkillTxt;

	ptSkillTxt = DataTblsGetSkills(nSkill);
	if (ptSkillTxt == NULL)
		return NULL;
	return DataTblsGetSkillDesc(ptSkillTxt->skilldesc);
}

static __inline int SkillGetMaxLevel(int nSkill)
{
	int nMaxLevel;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 20;
	nMaxLevel = sgptDataTables->ptSkillsTxt[nSkill].maxlvl;
	if (nMaxLevel <= 0)
		return 20;
	return nMaxLevel;
}

__inline PTSTATESTXT DataTblsGetStates(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumStates)
		return NULL;
	return &sgptDataTables->ptStatesTxt[nRow];
}

__inline PTITEMSTATCOSTTXT DataTblsGetItemStatCost(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumStats)
		return NULL;
	return &sgptDataTables->ptItemStatCostTxt[nRow];
}

__inline PTCHARSTATSTXT DataTblsGetCharStats(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumCharStats)
		return NULL;
	return &sgptDataTables->ptCharStatsTxt[nRow];
}

#ifdef DataTblsGetSetItems_IN_FILE
__inline PTSETITEMSTXT DataTblsGetSetItems(int nRow);
#else
__inline PTSETITEMSTXT DataTblsGetSetItems(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSetItems)
		return NULL;
	return &sgptDataTables->ptSetItemsTxt[nRow];
}
#endif

__inline PTPETTYPETXT DataTblsGetPetType(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumPetTypes)
		return NULL;
	return &sgptDataTables->ptPetTypeTxt[nRow];
}

template <class T> struct DATATBLSROW
{
	static PTOVERLAYTXT __fastcall GetOverlay(T nRow)
	{
		if (nRow < 0 || nRow >= sgptDataTables->nNumOverlays)
			return NULL;
		return &sgptDataTables->ptOverlayTxt[nRow];
	}

	static PTUNIQUEITEMSTXT __fastcall GetUniqueItems(T nRow)
	{
		if (nRow < 0 || nRow >= sgptDataTables->nNumUniqueItems)
			return NULL;
		return &sgptDataTables->ptUniqueItemsTxt[nRow];
	}
};

#define DataTblsGetOverlay(nRow) DATATBLSROW<int>::GetOverlay((int)(nRow))
#define DataTblsGetUniqueItems(nRow) DATATBLSROW<int>::GetUniqueItems((int)(nRow))

__inline int DataTblsGetSkillParam(int nSkill, int nParam)
{
	PTSKILLSTXT ptRec;

	ptRec = DataTblsGetSkills(nSkill);
	return ptRec != NULL ? ptRec->Param[nParam] : 0;
}

__inline int DataTblsCalcSkillParam(int nSkill, int nParam, int nLevel)
{
	PTSKILLSTXT ptRec;

	ptRec = DataTblsGetSkills(nSkill);
	return ptRec != NULL ? ptRec->Param[nParam] + ptRec->Param[nParam + 1] * (nLevel - 1) : 0;
}

#define MonStatsGetBaseClass(nClass) MonStatsGetBaseClassT((int)(nClass))
template <class T> __inline int __fastcall MonStatsGetBaseClassT(T nClass)
{
	struct MONSTATS *ptRec;

	ptRec = DataTblsGetMonStats(nClass);
	if (ptRec == NULL)
		return nClass;
	return ptRec->nBaseId;
}

#endif

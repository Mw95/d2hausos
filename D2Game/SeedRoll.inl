__inline int __fastcall SeedRoll(D2SEED *ptSeed, int nRange)
{
	if (nRange <= 0)
		return 0;
	if (((DWORD)nRange & ((DWORD)nRange - 1)) != 0)
		return SeedStep(ptSeed) % (DWORD)nRange;
	return SeedStep(ptSeed) & (nRange - 1);
}

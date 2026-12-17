#ifndef D2CLIENT_UI_CHAR_H
#define D2CLIENT_UI_CHAR_H

#pragma pack(push, 1)

struct CHARBUTTONKIND
{
	WORD wFrame;
	WORD wString;
};

struct CHARLABEL
{
	int nLeft;
	int nY;
	int nRight;
	WORD wString;
	int nLength;
};

struct CHARSTAT
{
	int nLeft;
	int nY;
	int nRight;
	DWORD dwUseTotalValue;
	DWORD dwStat;
};

struct CHARSTATBUTTON
{
	int nX;
	int nY;
	DWORD fPressed;
	WORD wStat;
};

struct INVHIRELABEL
{
	int nLeft;
	int nRight;
	int nY;
	WORD wString;
};

#pragma pack(pop)

struct CHARBLOCK
{
	CHARLABEL atCharLabels[15];
	BYTE field_11e[2];
	CHARSTAT atCharStats[27];
	BYTE field_33c[4];
	CHARSTATBUTTON atCharStatButtons[4];
};
extern CHARBLOCK sgtCharBlock;

#endif

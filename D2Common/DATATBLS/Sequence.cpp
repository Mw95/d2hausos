#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\Sequence.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "DataTbls.h"
#include "../UNITS/UnitsLocal.h"

static MONSEQTXT sgatPlayerSequence00[13] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 1 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 12, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence01[14] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 1 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence02[18] =
{
	{ 0, 7, 5, 0, 0 }, { 0, 7, 6, 0, 3 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 1 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 13, 0, 0 }, { 0, 8, 6, 0, 3 }, { 0, 8, 8, 0, 0 }, { 0, 8, 9, 0, 1 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 13, 0, 0 }, { 0, 8, 6, 0, 3 }, { 0, 8, 8, 0, 0 }, { 0, 8, 9, 0, 1 }, { 0, 8, 10, 0, 0 }, { 0, 8, 13, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence03[21] =
{
	{ 0, 7, 2, 0, 0 }, { 0, 7, 7, 0, 3 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 1 }, { 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 },
	{ 0, 7, 15, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 6, 0, 3 }, { 0, 8, 9, 0, 0 }, { 0, 8, 10, 0, 1 }, { 0, 7, 12, 0, 0 },
	{ 0, 7, 13, 0, 0 }, { 0, 7, 15, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 6, 0, 3 }, { 0, 8, 9, 0, 0 }, { 0, 8, 10, 0, 1 },
	{ 0, 8, 11, 0, 0 }, { 0, 8, 13, 0, 0 }, { 0, 8, 15, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges01[14] =
{
	{ sgatPlayerSequence00, 13, 13 }, { sgatPlayerSequence02, 18, 18 }, { sgatPlayerSequence03, 21, 21 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence04[7] =
{
	{ 0, 8, 0, 0, 0 }, { 0, 8, 2, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 7, 0, 1 }, { 0, 8, 8, 0, 0 }, { 0, 8, 10, 0, 0 },
	{ 0, 8, 13, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence05[8] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 7, 8, 0, 1 }, { 0, 7, 10, 0, 0 },
	{ 0, 7, 13, 0, 0 }, { 0, 7, 15, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges02[14] =
{
	{ sgatPlayerSequence01, 14, 14 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence04, 7, 7 }, { sgatPlayerSequence05, 8, 8 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence06[16] =
{
	{ 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 0 }, { 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 },
	{ 0, 13, 10, 0, 0 }, { 0, 8, 1, 0, 0 }, { 0, 8, 2, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 6, 0, 0 }, { 0, 8, 7, 0, 1 },
	{ 0, 8, 8, 0, 0 }, { 0, 8, 10, 0, 0 }, { 0, 8, 11, 0, 0 }, { 0, 8, 13, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges03[14] =
{
	{ sgatPlayerSequence01, 14, 14 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence06, 16, 16 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence07[15] =
{
	{ 0, 3, 0, 0, 1 }, { 0, 3, 1, 0, 1 }, { 0, 3, 2, 0, 1 }, { 0, 3, 3, 0, 1 }, { 0, 3, 4, 0, 1 }, { 0, 3, 5, 0, 1 },
	{ 0, 3, 6, 0, 1 }, { 0, 3, 7, 0, 1 }, { 0, 7, 1, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 3 }, { 0, 7, 6, 0, 1 },
	{ 0, 7, 8, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 12, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges04[14] =
{
	{ sgatPlayerSequence07, 15, 15 }, { sgatPlayerSequence07, 15, 15 }, { sgatPlayerSequence07, 15, 15 },
	{ sgatPlayerSequence07, 15, 15 }, { sgatPlayerSequence07, 15, 15 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { sgatPlayerSequence07, 15, 15 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence08[6] =
{
	{ 0, 8, 5, 0, 0 }, { 0, 8, 6, 0, 0 }, { 0, 8, 7, 0, 1 }, { 0, 8, 8, 0, 0 }, { 0, 8, 10, 0, 0 }, { 0, 8, 12, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges05[14] =
{
	{ sgatPlayerSequence01, 14, 14 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence08, 6, 6 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence09[15] =
{
	{ 0, 10, 0, 0, 0 }, { 0, 10, 1, 0, 0 }, { 0, 10, 2, 0, 0 }, { 0, 10, 3, 0, 0 }, { 0, 10, 4, 0, 0 }, { 0, 10, 5, 0, 0 },
	{ 0, 10, 6, 0, 0 }, { 0, 10, 7, 0, 0 }, { 0, 10, 8, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 1 }, { 0, 10, 10, 0, 0 },
	{ 0, 10, 11, 0, 0 }, { 0, 10, 12, 0, 0 }, { 0, 10, 13, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges06[14] =
{
	{ sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 },
	{ sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 },
	{ sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 },
	{ sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 },
	{ sgatPlayerSequence09, 15, 15 }, { sgatPlayerSequence09, 15, 15 },
};

static MONSEQTXT sgatPlayerSequence10[13] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 6, 0, 1 },
	{ 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 }, { 0, 7, 12, 0, 0 },
	{ 0, 7, 13, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence11[20] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 1 },
	{ 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 }, { 0, 7, 15, 0, 0 }, { 0, 7, 16, 0, 0 }, { 0, 7, 17, 0, 0 },
	{ 0, 7, 18, 0, 0 }, { 0, 7, 19, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges07[14] =
{
	{ sgatPlayerSequence00, 13, 13 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { sgatPlayerSequence10, 13, 13 },
	{ sgatPlayerSequence11, 20, 20 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence12[21] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 2, 0, 0 },
	{ 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 1 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence13[24] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 2, 0, 0 },
	{ 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 1 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
	{ 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 }, { 0, 7, 15, 0, 0 }, { 0, 7, 16, 0, 0 }, { 0, 7, 17, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges08[14] =
{
	{ sgatPlayerSequence00, 13, 13 }, { sgatPlayerSequence12, 21, 21 }, { sgatPlayerSequence13, 24, 24 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence14[16] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 5, 0, 0 },
	{ 0, 7, 6, 0, 0 }, { 0, 8, 6, 0, 0 }, { 0, 7, 8, 0, 0 }, { 0, 8, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 8, 9, 0, 0 },
	{ 0, 7, 12, 0, 0 }, { 0, 8, 12, 0, 1 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence15[16] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 8, 2, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 8, 6, 0, 0 },
	{ 0, 7, 9, 0, 0 }, { 0, 8, 9, 0, 0 }, { 0, 7, 12, 0, 0 }, { 0, 8, 10, 0, 0 }, { 0, 7, 14, 0, 0 }, { 0, 8, 14, 0, 0 },
	{ 0, 7, 15, 0, 0 }, { 0, 7, 16, 0, 0 }, { 0, 7, 17, 0, 0 }, { 0, 0, 0, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges09[14] =
{
	{ sgatPlayerSequence00, 13, 13 }, { sgatPlayerSequence14, 16, 16 }, { sgatPlayerSequence15, 16, 16 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence16[8] =
{
	{ 0, 7, 0, 0, 0 }, { 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 3, 0, 1 }, { 0, 7, 3, 0, 0 }, { 0, 7, 4, 0, 0 },
	{ 0, 7, 5, 0, 0 }, { 0, 7, 6, 0, 1 },
};

static MONSEQRANGE sgatPlayerRanges10[14] =
{
	{ sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 },
	{ sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 },
	{ sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 },
	{ sgatPlayerSequence16, 8, 8 }, { sgatPlayerSequence16, 8, 8 },
};

static MONSEQTXT sgatPlayerSequence17[17] =
{
	{ 0, 7, 1, 0, 0 }, { 0, 7, 2, 0, 0 }, { 0, 7, 4, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 1 }, { 0, 7, 9, 0, 0 },
	{ 0, 7, 11, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 }, { 0, 15, 2, 0, 1 }, { 0, 15, 4, 0, 0 }, { 0, 15, 5, 0, 0 },
	{ 0, 15, 6, 0, 0 }, { 0, 15, 8, 0, 0 }, { 0, 15, 9, 0, 0 }, { 0, 15, 10, 0, 0 }, { 0, 15, 11, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges11[14] =
{
	{ sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 },
	{ sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 },
	{ sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 },
	{ sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 },
	{ sgatPlayerSequence17, 17, 17 }, { sgatPlayerSequence17, 17, 17 },
};

static MONSEQTXT sgatPlayerSequence18[19] =
{
	{ 0, 10, 0, 0, 0 }, { 0, 10, 1, 0, 0 }, { 0, 10, 3, 0, 0 }, { 0, 10, 4, 0, 0 }, { 0, 10, 5, 0, 0 }, { 0, 10, 7, 0, 0 },
	{ 0, 10, 8, 0, 0 }, { 0, 10, 9, 0, 1 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 10, 0, 0 },
	{ 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 10, 0, 0 }, { 0, 10, 11, 0, 0 }, { 0, 10, 12, 0, 0 },
	{ 0, 10, 13, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges12[14] =
{
	{ sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 },
	{ sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 },
	{ sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 },
	{ sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 },
	{ sgatPlayerSequence18, 19, 19 }, { sgatPlayerSequence18, 19, 19 },
};

static MONSEQTXT sgatPlayerSequence19[15] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 1 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 0 }, { 0, 13, 11, 0, 1 },
	{ 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 1 },
};

static MONSEQRANGE sgatPlayerRanges13[14] =
{
	{ sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 },
	{ sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 },
	{ sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 },
	{ sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 },
	{ sgatPlayerSequence19, 15, 15 }, { sgatPlayerSequence19, 15, 15 },
};

static MONSEQTXT sgatPlayerSequence20[22] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 1 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 0 }, { 0, 13, 11, 0, 1 },
	{ 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 0 }, { 0, 7, 5, 0, 0 }, { 0, 7, 6, 0, 1 }, { 0, 7, 7, 0, 0 },
	{ 0, 7, 8, 0, 0 }, { 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence21[25] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 1 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 0 }, { 0, 13, 11, 0, 1 },
	{ 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 1 }, { 0, 7, 8, 0, 0 },
	{ 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 }, { 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 },
	{ 0, 7, 15, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence22[28] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 1 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 0 }, { 0, 13, 11, 0, 1 },
	{ 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 0 },
	{ 0, 7, 9, 0, 1 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 }, { 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 },
	{ 0, 7, 15, 0, 0 }, { 0, 7, 16, 0, 0 }, { 0, 7, 17, 0, 0 }, { 0, 7, 18, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence23[27] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 1 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 0 }, { 0, 13, 11, 0, 1 },
	{ 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 0 }, { 0, 7, 6, 0, 0 }, { 0, 7, 7, 0, 0 }, { 0, 7, 8, 0, 1 },
	{ 0, 7, 9, 0, 0 }, { 0, 7, 10, 0, 0 }, { 0, 7, 11, 0, 0 }, { 0, 7, 12, 0, 0 }, { 0, 7, 13, 0, 0 }, { 0, 7, 14, 0, 0 },
	{ 0, 7, 15, 0, 0 }, { 0, 7, 16, 0, 0 }, { 0, 7, 17, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges14[14] =
{
	{ sgatPlayerSequence20, 22, 22 }, { sgatPlayerSequence21, 25, 25 }, { sgatPlayerSequence22, 28, 28 },
	{ sgatPlayerSequence21, 25, 25 }, { sgatPlayerSequence23, 27, 27 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { sgatPlayerSequence22, 28, 28 }, { sgatPlayerSequence20, 22, 22 },
	{ sgatPlayerSequence20, 22, 22 }, { sgatPlayerSequence20, 22, 22 }, { sgatPlayerSequence20, 22, 22 },
	{ sgatPlayerSequence20, 22, 22 }, { sgatPlayerSequence20, 22, 22 },
};

static MONSEQTXT sgatPlayerSequence24[12] =
{
	{ 0, 11, 2, 0, 0 }, { 0, 11, 3, 0, 0 }, { 0, 11, 4, 0, 0 }, { 0, 11, 6, 0, 0 }, { 0, 11, 7, 0, 0 }, { 0, 11, 8, 0, 1 },
	{ 0, 15, 2, 0, 0 }, { 0, 15, 4, 0, 0 }, { 0, 15, 5, 0, 0 }, { 0, 15, 7, 0, 1 }, { 0, 15, 8, 0, 0 }, { 0, 15, 10, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges15[14] =
{
	{ sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 },
	{ sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 },
	{ sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 },
	{ sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 },
	{ sgatPlayerSequence24, 12, 12 }, { sgatPlayerSequence24, 12, 12 },
};

static MONSEQTXT sgatPlayerSequence25[12] =
{
	{ 0, 8, 0, 0, 0 }, { 0, 8, 1, 0, 0 }, { 0, 8, 2, 0, 0 }, { 0, 8, 3, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 5, 0, 0 },
	{ 0, 8, 6, 0, 1 }, { 0, 8, 7, 0, 0 }, { 0, 8, 8, 0, 0 }, { 0, 8, 9, 0, 0 }, { 0, 8, 10, 0, 0 }, { 0, 8, 11, 0, 0 },
};

static MONSEQTXT sgatPlayerSequence26[16] =
{
	{ 0, 8, 0, 0, 0 }, { 0, 8, 1, 0, 0 }, { 0, 8, 2, 0, 0 }, { 0, 8, 3, 0, 0 }, { 0, 8, 4, 0, 0 }, { 0, 8, 5, 0, 0 },
	{ 0, 8, 6, 0, 1 }, { 0, 16, 3, 0, 0 }, { 0, 16, 4, 0, 0 }, { 0, 16, 5, 0, 0 }, { 0, 16, 6, 0, 1 }, { 0, 16, 7, 0, 0 },
	{ 0, 16, 8, 0, 0 }, { 0, 16, 9, 0, 0 }, { 0, 16, 10, 0, 0 }, { 0, 16, 11, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges16[14] =
{
	{ sgatPlayerSequence25, 12, 12 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence25, 12, 12 }, { sgatPlayerSequence26, 16, 16 },
};

static MONSEQTXT sgatPlayerSequence27[19] =
{
	{ 0, 10, 0, 0, 0 }, { 0, 10, 1, 0, 0 }, { 0, 10, 2, 0, 0 }, { 0, 10, 3, 0, 0 }, { 0, 10, 4, 0, 0 }, { 0, 10, 5, 0, 0 },
	{ 0, 10, 6, 0, 0 }, { 0, 10, 7, 0, 1 }, { 0, 10, 8, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 10, 0, 0 }, { 0, 10, 11, 0, 1 },
	{ 0, 10, 13, 0, 0 }, { 0, 10, 14, 0, 0 }, { 0, 10, 15, 0, 0 }, { 0, 10, 16, 0, 0 }, { 0, 10, 17, 0, 0 }, { 0, 10, 18, 0, 1 },
	{ 0, 0, 0, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges17[14] =
{
	{ sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 },
	{ sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 },
	{ sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence27, 19, 19 }, { sgatPlayerSequence27, 19, 19 },
};

static MONSEQTXT sgatPlayerSequence28[20] =
{
	{ 0, 12, 0, 0, 0 }, { 0, 12, 1, 0, 0 }, { 0, 12, 2, 0, 0 }, { 0, 12, 3, 0, 0 }, { 0, 12, 4, 0, 1 }, { 0, 12, 5, 0, 0 },
	{ 0, 12, 2, 0, 0 }, { 0, 12, 3, 0, 0 }, { 0, 12, 4, 0, 1 }, { 0, 12, 5, 0, 0 }, { 0, 12, 2, 0, 0 }, { 0, 12, 3, 0, 0 },
	{ 0, 12, 4, 0, 0 }, { 0, 12, 5, 0, 1 }, { 0, 12, 6, 0, 0 }, { 0, 12, 7, 0, 0 }, { 0, 12, 8, 0, 0 }, { 0, 12, 9, 0, 0 },
	{ 0, 12, 10, 0, 0 }, { 0, 12, 11, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges19[14] =
{
	{ sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 },
	{ sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 },
	{ sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence28, 20, 20 }, { sgatPlayerSequence28, 20, 20 },
};

static MONSEQTXT sgatPlayerSequence29[15] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 0 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 9, 0, 0 }, { 0, 13, 9, 0, 1 }, { 0, 13, 10, 0, 0 },
	{ 0, 13, 11, 0, 0 }, { 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges18[14] =
{
	{ sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 },
	{ sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 },
	{ sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 },
	{ sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 },
	{ sgatPlayerSequence29, 15, 15 }, { sgatPlayerSequence29, 15, 15 },
};

static MONSEQTXT sgatPlayerSequence30[17] =
{
	{ 0, 13, 0, 0, 0 }, { 0, 13, 1, 0, 0 }, { 0, 13, 2, 0, 0 }, { 0, 13, 3, 0, 0 }, { 0, 13, 4, 0, 0 }, { 0, 13, 5, 0, 0 },
	{ 0, 13, 6, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 8, 0, 1 }, { 0, 13, 9, 0, 0 }, { 0, 13, 10, 0, 1 }, { 0, 13, 11, 0, 0 },
	{ 0, 13, 12, 0, 1 }, { 0, 13, 12, 0, 0 }, { 0, 13, 13, 0, 1 }, { 0, 13, 13, 0, 0 }, { 0, 13, 14, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges20[14] =
{
	{ sgatPlayerSequence30, 17, 17 }, { sgatPlayerSequence30, 17, 17 }, { sgatPlayerSequence30, 17, 17 },
	{ sgatPlayerSequence30, 17, 17 }, { sgatPlayerSequence30, 17, 17 }, { sgatPlayerSequence30, 17, 17 },
	{ sgatPlayerSequence30, 17, 17 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ NULL, 0, 0 }, { NULL, 0, 0 }, { NULL, 0, 0 },
	{ sgatPlayerSequence30, 17, 17 }, { sgatPlayerSequence30, 17, 17 },
};

static MONSEQTXT sgatPlayerSequence31[23] =
{
	{ 0, 10, 0, 0, 0 }, { 0, 10, 1, 0, 0 }, { 0, 10, 2, 0, 0 }, { 0, 10, 3, 0, 0 }, { 0, 10, 4, 0, 0 }, { 0, 10, 5, 0, 0 },
	{ 0, 10, 6, 0, 0 }, { 0, 10, 7, 0, 0 }, { 0, 10, 8, 0, 0 }, { 0, 10, 9, 0, 1 }, { 0, 12, 0, 0, 0 }, { 0, 12, 1, 0, 0 },
	{ 0, 12, 2, 0, 0 }, { 0, 12, 3, 0, 0 }, { 0, 12, 4, 0, 1 }, { 0, 12, 5, 0, 0 }, { 0, 12, 6, 0, 0 }, { 0, 12, 7, 0, 0 },
	{ 0, 12, 8, 0, 0 }, { 0, 12, 9, 0, 0 }, { 0, 12, 10, 0, 0 }, { 0, 12, 11, 0, 0 }, { 0, 12, 12, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges21[14] =
{
	{ sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 },
	{ sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 },
	{ sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 },
	{ sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 },
	{ sgatPlayerSequence31, 23, 23 }, { sgatPlayerSequence31, 23, 23 },
};

static MONSEQTXT sgatPlayerSequence32[16] =
{
	{ 0, 13, 15, 0, 0 }, { 0, 13, 14, 0, 0 }, { 0, 13, 13, 0, 0 }, { 0, 13, 12, 0, 0 }, { 0, 13, 11, 0, 0 }, { 0, 13, 10, 0, 0 },
	{ 0, 13, 9, 0, 0 }, { 0, 13, 8, 0, 0 }, { 0, 13, 7, 0, 0 }, { 0, 13, 6, 0, 0 }, { 0, 13, 5, 0, 0 }, { 0, 13, 4, 0, 0 },
	{ 0, 13, 3, 0, 0 }, { 0, 13, 2, 0, 1 }, { 0, 13, 1, 0, 0 }, { 0, 13, 0, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges22[14] =
{
	{ sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 },
	{ sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 },
	{ sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 },
	{ sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 },
	{ sgatPlayerSequence32, 16, 16 }, { sgatPlayerSequence32, 16, 16 },
};

static MONSEQTXT sgatPlayerSequence33[19] =
{
	{ 0, 10, 0, 0, 0 }, { 0, 10, 1, 0, 0 }, { 0, 10, 2, 0, 0 }, { 0, 10, 3, 0, 0 }, { 0, 10, 4, 0, 0 }, { 0, 10, 5, 0, 0 },
	{ 0, 10, 6, 0, 0 }, { 0, 10, 7, 0, 0 }, { 0, 10, 8, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 }, { 0, 10, 9, 0, 0 },
	{ 0, 10, 10, 0, 1 }, { 0, 10, 11, 0, 0 }, { 0, 10, 12, 0, 0 }, { 0, 10, 13, 0, 0 }, { 0, 10, 14, 0, 0 }, { 0, 10, 15, 0, 0 },
	{ 0, 10, 16, 0, 0 },
};

static MONSEQRANGE sgatPlayerRanges23[14] =
{
	{ sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 },
	{ sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 },
	{ sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 },
	{ sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 },
	{ sgatPlayerSequence33, 19, 19 }, { sgatPlayerSequence33, 19, 19 },
};

static MONSEQRANGE *sgaptPlayerSequences[24] =
{
	NULL, sgatPlayerRanges01, sgatPlayerRanges02, sgatPlayerRanges03, sgatPlayerRanges04, sgatPlayerRanges05,
	sgatPlayerRanges06, sgatPlayerRanges07, sgatPlayerRanges08, sgatPlayerRanges09, sgatPlayerRanges10, sgatPlayerRanges11,
	sgatPlayerRanges12, sgatPlayerRanges13, sgatPlayerRanges14, sgatPlayerRanges15, sgatPlayerRanges16, sgatPlayerRanges17,
	sgatPlayerRanges18, sgatPlayerRanges19, sgatPlayerRanges20, sgatPlayerRanges21, sgatPlayerRanges22, sgatPlayerRanges23,
};

static struct
{
	int		nWClassIndex;
	DWORD	dwWClass;
} sgcatSequenceWClass[14] =
{
	{ 0, 0 }, { 1, 3 }, { 2, 6 }, { 3, 2 }, { 4, 5 }, { 5, 1 }, { 6, 7 },
	{ 7, 4 }, { 8, 8 }, { 9, 9 }, { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 },
};

static PTMONSEQRANGE __fastcall SequenceFindRecord(PTUNIT hUnit)
{
	HSKILL hSkill;
	int nIndex;
	DWORD eType;
	int nWClassIndex;
	PTMONSEQRANGE ptRanges;
	PTMONSEQRANGE ptRange;
	DWORD dwWClass;
	int i;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return NULL;
	nIndex = SkillsGetNodeSlot(hUnit, hSkill);
	if (nIndex <= 0)
		return NULL;
	eType = UnitGetType(hUnit);
	ptRange = NULL;
	if (eType == UNIT_PLAYER)
	{
		ptRanges = sgaptPlayerSequences[nIndex];
		COMPOSITGetUnitWeaponClass(hUnit, hUnit->ptInventory, &dwWClass, -1, 1);
		nWClassIndex = -1;
		for (i = 0; i < (int)arrsize(sgcatSequenceWClass); i++)
		{
			if (dwWClass == sgcatSequenceWClass[i].dwWClass)
			{
				nWClassIndex = sgcatSequenceWClass[i].nWClassIndex;
				break;
			}
		}
#line 1331
		D2ASSERT(nWClassIndex != -1);
		ptRange = &ptRanges[nWClassIndex];
	}
	else if (eType == UNIT_MONSTER && MonStatsGetRec(UnitGetClass(hUnit)) != NULL)
		ptRange = MonsterTblsGetMonSequence(nIndex);
	return ptRange;
}

struct MONSEQTXT * __stdcall OverlayTblsGetAnimSequence(PTUNIT hUnit)
{
	PTMONSEQRANGE ptRange;

	ptRange = SequenceFindRecord(hUnit);
	if (ptRange == NULL)
		return NULL;
	return ptRange->ptFirst;
}

DWORD __stdcall SequenceGetLengthFixed(PTUNIT hUnit)
{
	PTMONSEQRANGE ptRange;

	ptRange = SequenceFindRecord(hUnit);
	if (ptRange == NULL)
		return 0;
	return ptRange->nCount << 8;
}

DWORD __stdcall SequenceGetFrameCount(PTUNIT hUnit)
{
	PTMONSEQRANGE ptRange;

	ptRange = SequenceFindRecord(hUnit);
	if (ptRange == NULL)
		return 0;
	return ptRange->nFrames;
}

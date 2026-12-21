#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\UnitSnd.cpp"
#include "../D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "../D2Cmp.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "D2Macros.h"

UNITSNDHITCLASS sgatHitClassSounds[NUM_EHITCLASSES] =
{
	{ 0, 0 },
	{ 251, 6 },
	{ 262, 6 },
	{ 268, 6 },
	{ 274, 8 },
	{ 280, 8 },
	{ 286, 6 },
	{ 292, 8 },
	{ 268, 6 },
	{ 298, 6 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
};

static struct
{
	UNITSNDMONSTER atUnitSndMonsters[139];
	UNITSNDOBJECT atUnitSndObjects[121];
	UNITSNDOBJECT *aptUnitSndObjects[578];
	UNITSNDMONSTER *aptUnitSndMonsters[NUM_MONSTERCLASS];
	DWORD adwUnitSndPlayers[84];
	UNITSNDPLAYER *aptUnitSndPlayers[NUM_PLAYERCLASS];
	UNITSNDLEVELSONG atUnitSndLevelSongs[14];
	UNITSNDLEVELSONG *aptUnitSndLevelSongs[15];
} sgtUnitSndTableBlock =
{
	{
		{
			439, 304, 0, 5, 70, 180, 439, 304, 0, 5, 70, 180, 443, 447, 2, 1, 0, 0, 0, 0,
			0, 2874, 2, 0, 100, 0, 150, 0, 4629,
		},
		{
			504, 255, 0, 4, 100, 180, 504, 255, 0, 4, 100, 180, 509, 515, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 520, 150,
		},
		{
			532, 0, 0, 0, 100, 255, 552, 0, 0, 0, 100, 255, 537, 543, 2, 1, 0, 549, 0, 0,
			0, 1155, 2, 0, 100, 0, 150,
		},
		{
			572, 292, 0, 7, 70, 190, 572, 268, 0, 5, 70, 190, 577, 581, 2, 1, 0, 0, 0, 0,
			2720, 0, 2, 0, 100, 585, 150,
		},
		{
			555, 0, 0, 0, 100, 255, 571, 0, 0, 0, 100, 255, 559, 563, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 567, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 613, 617, 2, 1, 618, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 0, 4634,
		},
		{
			622, 0, 0, 0, 100, 255, 622, 0, 0, 0, 100, 255, 626, 633, 0, 0, 644, 0, 0, 0,
			2720, 638, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1774, 2455, 0, 0, 1802, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 668, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 667,
		},
		{
			670, 268, 5, 7, 70, 180, 670, 268, 5, 7, 70, 180, 676, 682, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 687, 150,
		},
		{
			670, 292, 5, 7, 70, 180, 670, 292, 5, 7, 70, 180, 676, 682, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 687, 150,
		},
		{
			0, 314, 0, 0, 100, 255, 0, 314, 0, 0, 100, 255, 676, 682, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 687, 150,
		},
		{
			693, 268, 5, 7, 70, 180, 693, 268, 5, 7, 70, 180, 698, 703, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 0, 4636,
		},
		{
			733, 304, 0, 6, 100, 120, 733, 304, 0, 10, 100, 120, 739, 745, 2, 0, 0, 0, 754, 766,
			2816, 0, 2, 0, 100, 748, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 756, 2, 1, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 2878, 1170, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 1166,
		},
		{
			876, 304, 0, 5, 100, 120, 876, 304, 0, 5, 100, 120, 881, 885, 2, 1, 0, 0, 0, 0,
			0, 886, 1, 6, 100, 0, 150, 0, 4640,
		},
		{
			1819, 1825, 2, 4, 100, 255, 1819, 1825, 2, 4, 100, 255, 1836, 1842, 2, 1, 0, 0, 0, 0,
			2720, 0, 3, 0, 100, 1848, 150,
		},
		{
			890, 251, 0, 5, 60, 160, 890, 251, 0, 5, 60, 160, 895, 900, 2, 1, 939, 913, 0, 0,
			2720, 0, 2, 0, 100, 907, 300, 0, 0, 917,
		},
		{
			922, 251, 3, 7, 70, 160, 922, 251, 3, 7, 70, 160, 926, 930, 2, 1, 938, 0, 0, 0,
			2720, 0, 2, 0, 100, 934, 300,
		},
		{
			941, 0, 0, 0, 100, 255, 941, 0, 0, 0, 100, 255, 945, 949, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 962,
		},
		{
			980, 0, 0, 0, 100, 255, 980, 0, 0, 0, 100, 255, 986, 991, 2, 1, 0, 0, 0, 0,
			0, 2864, 1, 0, 100, 996, 150,
		},
		{
			0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 388, 1022, 1, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			1025, 268, 5, 8, 70, 190, 1025, 268, 5, 8, 70, 190, 1029, 1033, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			1096, 280, 0, 4, 100, 190, 1128, 0, 0, 0, 100, 255, 1101, 1107, 2, 1, 1118, 1122, 1123, 0,
			2816, 2868, 2, 0, 100, 1112, 150,
		},
		{
			1143, 251, 0, 5, 70, 120, 1143, 251, 0, 5, 70, 120, 1147, 1151, 2, 1, 0, 0, 0, 0,
			0, 1155, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1163, 2, 1, 1160, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 1159,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1170, 2, 1, 0, 1166, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 2574,
		},
		{
			1201, 0, 0, 0, 100, 255, 1201, 0, 0, 0, 100, 255, 1205, 1209, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 0, 4642,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1212, 2, 1, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150, 1211,
		},
		{
			1215, 251, 0, 5, 70, 120, 1215, 251, 0, 5, 70, 120, 1225, 1229, 2, 1, 1215, 0, 0, 0,
			2720, 0, 2, 0, 100, 1234, 300,
		},
		{
			1253, 0, 0, 0, 100, 255, 1253, 0, 0, 0, 100, 255, 0, 1257, 0, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			1262, 274, 6, 8, 80, 180, 1262, 274, 6, 8, 80, 180, 1268, 1274, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 1279, 150,
		},
		{
			1284, 0, 0, 0, 100, 255, 1284, 0, 0, 0, 100, 255, 1288, 1292, 2, 1, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150, 1293, 4644,
		},
		{
			1336, 274, 0, 6, 100, 190, 1336, 274, 0, 6, 100, 190, 1342, 1346, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 1351, 150,
		},
		{
			1356, 0, 0, 0, 100, 255, 1356, 0, 0, 0, 100, 255, 1366, 1371, 2, 1, 1361, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 1375,
		},
		{
			1376, 0, 0, 0, 100, 255, 1376, 0, 0, 0, 100, 255, 1382, 1387, 2, 1, 0, 0, 0, 0,
			2720, 0, 2, 0, 100, 1391, 300,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1394, 2, 1, 2545, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 1774, 1781, 0, 0, 1802, 0, 0, 0,
			2720, 1792, 2, 0, 100, 0, 150,
		},
		{
			0, 1798, 0, 0, 100, 255, 0, 1798, 0, 0, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
			2720, 1792, 2, 0, 100, 0, 150,
		},
		{
			1433, 262, 0, 12, 60, 160, 1433, 262, 0, 12, 60, 160, 1437, 1441, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 1445, 150,
		},
		{
			0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 1437, 1441, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 1445, 150,
		},
		{
			1450, 274, 0, 4, 80, 120, 1450, 274, 0, 4, 80, 120, 1456, 1461, 2, 1, 0, 0, 0, 0,
			2816, 2871, 2, 0, 100, 1466, 150,
		},
		{
			1492, 251, 0, 5, 60, 160, 1492, 251, 0, 5, 60, 160, 1498, 1504, 2, 1, 939, 0, 0, 0,
			2720, 0, 2, 0, 100, 1510, 600,
		},
		{
			1516, 0, 0, 0, 100, 100, 1516, 0, 0, 0, 100, 100, 1498, 1504, 2, 1, 939, 0, 0, 0,
			2720, 0, 2, 0, 100, 0, 150,
		},
		{
			1543, 0, 0, 5, 60, 255, 1543, 0, 0, 5, 60, 255, 1526, 1531, 2, 1, 938, 0, 0, 0,
			2720, 0, 2, 0, 100, 1537, 300,
		},
		{
			1096, 280, 0, 4, 100, 190, 1128, 0, 0, 0, 100, 255, 1101, 1107, 2, 1, 1118, 1122, 1123, 0,
			2816, 2868, 2, 0, 100, 1112, 150, 0, 4646,
		},
		{
			1582, 0, 0, 0, 100, 255, 1582, 0, 3, 0, 100, 255, 1587, 1591, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1595, 150,
		},
		{
			1609, 0, 0, 0, 100, 255, 1609, 0, 0, 0, 100, 255, 1615, 1621, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1625, 150,
		},
		{
			1636, 0, 0, 0, 100, 255, 1636, 0, 0, 0, 100, 255, 1642, 1648, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1654, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1660, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1664, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1615, 1672, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			1683, 268, 0, 5, 100, 190, 1683, 268, 0, 5, 100, 190, 1689, 1694, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 1699, 150,
		},
		{
			1705, 0, 10, 0, 100, 255, 1705, 0, 10, 0, 100, 255, 1709, 1713, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 1721,
		},
		{
			1728, 0, 0, 0, 100, 255, 1722, 0, 3, 0, 100, 255, 1734, 1740, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1746, 150,
		},
		{
			0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 1774, 1781, 0, 0, 1802, 0, 0, 0,
			2720, 1786, 2, 0, 100, 0, 150,
		},
		{
			0, 314, 0, 4, 100, 255, 0, 314, 0, 4, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
			2720, 1786, 2, 0, 100, 0, 150,
		},
		{
			0, 1798, 0, 0, 100, 255, 0, 1798, 0, 0, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
			2720, 1786, 2, 0, 100, 0, 150,
		},
		{
			1806, 280, 0, 2, 80, 170, 1806, 280, 0, 2, 80, 170, 1812, 1816, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 1817, 150, 0, 4648,
		},
		{
			0, 0, 0, 7, 100, 190, 0, 0, 0, 7, 100, 190, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 2577,
		},
		{
			1806, 280, 0, 2, 80, 170, 1806, 280, 0, 2, 80, 170, 1812, 1816, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 1817, 150,
		},
		{
			1854, 0, 0, 0, 100, 255, 1866, 0, 0, 0, 100, 255, 1858, 1862, 5, 4, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1870, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2587, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1899, 1903, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 0, 4650,
		},
		{
			1904, 0, 0, 4, 100, 255, 1904, 0, 0, 4, 100, 255, 1908, 1908, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 1913,
		},
		{
			1914, 0, 0, 0, 100, 255, 1914, 0, 0, 0, 100, 255, 1919, 1923, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			1933, 0, 0, 0, 100, 255, 1933, 0, 0, 0, 100, 255, 1938, 1943, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1948, 150,
		},
		{
			1957, 274, 0, 3, 80, 120, 1957, 274, 0, 7, 80, 120, 1961, 1965, 2, 1, 0, 0, 0, 0,
			2816, 2871, 2, 0, 100, 1969, 300,
		},
		{
			1972, 0, 6, 0, 100, 255, 1972, 0, 6, 0, 100, 255, 1977, 1986, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1990, 150,
		},
		{
			1972, 0, 6, 0, 100, 255, 1972, 0, 6, 0, 100, 255, 1977, 1981, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 1990, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1994, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			1997, 268, 4, 8, 90, 120, 1997, 268, 4, 8, 90, 120, 2001, 2005, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 2009, 150,
		},
		{
			2267, 292, 4, 8, 100, 255, 2267, 292, 4, 8, 100, 255, 2271, 2276, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150, 2266,
		},
		{
			2013, 0, 0, 0, 100, 255, 2013, 0, 0, 0, 100, 255, 2017, 2021, 2, 1, 2030, 0, 0, 0,
			0, 0, 0, 0, 100, 2026, 150,
		},
		{
			2031, 0, 8, 0, 100, 255, 2031, 0, 8, 0, 100, 255, 2036, 2041, 2, 1, 0, 0, 0, 0,
			2720, 2046, 2, 0, 15, 0, 150,
		},
		{
			2051, 268, 0, 7, 100, 190, 2051, 268, 0, 7, 100, 190, 2056, 2061, 2, 1, 2070, 0, 0, 0,
			0, 2864, 2, 3, 100, 2065, 150,
		},
		{
			2074, 0, 0, 0, 100, 255, 2074, 0, 0, 0, 100, 255, 2079, 2085, 2, 1, 0, 0, 0, 0,
			0, 2095, 1, 0, 100, 2090, 300,
		},
		{
			2101, 0, 0, 0, 100, 255, 2101, 0, 0, 0, 100, 255, 2105, 2109, 2, 1, 2113, 2117, 0, 0,
			0, 0, 0, 0, 100, 0, 150, 2121,
		},
		{
			2122, 0, 0, 0, 100, 255, 2122, 0, 0, 0, 100, 255, 2127, 2133, 2, 1, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 2137, 150,
		},
		{
			2142, 255, 0, 3, 60, 180, 2142, 255, 0, 6, 60, 180, 2146, 2150, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 2154, 150,
		},
		{
			2158, 268, 0, 5, 80, 160, 2158, 268, 0, 5, 80, 160, 2162, 2166, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 2170, 150,
		},
		{
			2187, 268, 0, 5, 80, 160, 2187, 268, 0, 5, 80, 160, 2179, 2183, 2, 1, 2174, 0, 0, 0,
			2768, 2199, 2, 0, 10, 2199, 300,
		},
		{
			2187, 268, 0, 7, 80, 160, 2187, 268, 0, 3, 80, 160, 2191, 2195, 2, 1, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 2199, 300,
		},
		{
			2203, 0, 0, 0, 100, 255, 2203, 0, 0, 0, 100, 255, 2209, 2215, 2, 1, 2227, 0, 0, 0,
			2720, 0, 2, 0, 100, 2219, 300,
		},
		{
			2203, 0, 0, 0, 100, 255, 2203, 0, 0, 0, 100, 255, 2209, 2215, 2, 1, 2227, 0, 0, 0,
			2720, 0, 2, 0, 100, 2224, 300,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 593, 2, 1, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1243, 2, 1, 1248, 1239, 0, 0,
			0, 0, 2, 0, 100, 0, 150, 1252,
		},
		{
			0, 292, 4, 8, 100, 255, 0, 292, 4, 8, 100, 255, 2312, 2308, 2, 1, 0, 0, 0, 2317,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			768, 286, 0, 5, 80, 180, 768, 274, 0, 6, 80, 170, 779, 0, 2, 1, 784, 0, 0, 0,
			2816, 2868, 2, 0, 100, 774, 1800,
		},
		{
			816, 0, 3, 0, 100, 255, 816, 0, 3, 0, 100, 255, 0, 821, 2, 1, 0, 0, 0, 0,
			0, 1155, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 3, 0, 100, 255, 0, 0, 3, 0, 100, 255, 0, 810, 2, 1, 813, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			822, 286, 6, 3, 100, 255, 822, 286, 6, 3, 100, 255, 833, 784, 2, 1, 0, 0, 0, 0,
			2720, 0, 2, 0, 100, 828, 1600,
		},
		{
			457, 0, 0, 0, 100, 255, 458, 0, 2, 0, 100, 255, 468, 463, 2, 0, 475, 477, 476, 0,
			2816, 2874, 2, 0, 100, 0, 150, 0, 4631,
		},
		{
			457, 0, 0, 0, 100, 255, 458, 0, 2, 0, 100, 255, 468, 463, 2, 0, 475, 477, 476, 0,
			2816, 2874, 2, 0, 100, 0, 150, 0, 4633,
		},
		{
			480, 292, 2, 5, 100, 255, 480, 304, 2, 4, 100, 255, 488, 484, 2, 0, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 268, 0, 5, 100, 255, 0, 268, 0, 5, 60, 255, 2902, 2907, 2, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			492, 0, 0, 0, 100, 255, 0, 0, 0, 5, 60, 255, 388, 496, 2, 0, 500, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 0, 529, 2, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			597, 304, 0, 4, 95, 255, 597, 304, 0, 6, 95, 255, 601, 605, 2, 0, 0, 0, 0, 0,
			2816, 2871, 2, 0, 100, 1279, 150,
		},
		{
			655, 0, 0, 0, 100, 255, 0, 0, 0, 5, 60, 255, 656, 661, 2, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			706, 274, 0, 3, 80, 190, 730, 0, 5, 0, 100, 190, 711, 716, 0, 0, 0, 0, 0, 0,
			2768, 0, 1, 0, 100, 720, 90,
		},
		{
			0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 0, 1139, 2, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150, 2576,
		},
		{
			999, 274, 0, 6, 100, 190, 0, 0, 0, 6, 100, 190, 1003, 0, 0, 0, 0, 0, 0, 0,
			2816, 0, 1, 0, 100, 1013, 150,
		},
		{
			0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 388, 1139, 1, 0, 0, 0, 0, 0,
			0, 0, 2, 0, 100, 0, 150,
		},
		{
			1178, 0, 0, 4, 100, 190, 0, 0, 0, 0, 100, 255, 1179, 1183, 1, 1, 1174, 0, 0, 0,
			2720, 0, 2, 0, 100, 1190, 90,
		},
		{
			1298, 274, 7, 3, 100, 190, 1298, 274, 7, 3, 100, 190, 1302, 0, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 1324, 150,
		},
		{
			0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 1, 0, 100, 0, 150, 0, 4652,
		},
		{
			1395, 280, 0, 4, 100, 190, 1416, 1420, 0, 9, 100, 255, 1400, 1405, 2, 1, 1429, 1425, 0, 0,
			2816, 2868, 2, 0, 100, 1411, 150,
		},
		{
			1470, 251, 0, 4, 100, 190, 0, 0, 0, 0, 100, 255, 1479, 1475, 2, 1, 1485, 1491, 0, 0,
			0, 0, 0, 0, 0, 1486, 150,
		},
		{
			1549, 274, 0, 2, 80, 255, 1549, 280, 0, 2, 100, 255, 1556, 1563, 2, 1, 1570, 0, 0, 0,
			2768, 0, 2, 0, 100, 1574, 300,
		},
		{
			1749, 286, 0, 5, 100, 190, 1749, 0, 0, 0, 100, 255, 1759, 1764, 1, 1, 1749, 0, 0, 0,
			2816, 2871, 2, 0, 100, 1769, 150,
		},
		{
			1874, 0, 3, 12, 100, 190, 1874, 0, 3, 12, 100, 190, 1879, 1884, 2, 1, 0, 1889, 0, 0,
			0, 1155, 2, 0, 30, 0, 150,
		},
		{
			0, 0, 3, 12, 100, 190, 0, 0, 3, 12, 100, 190, 1302, 1163, 2, 1, 1320, 0, 0, 0,
			2816, 1332, 2, 0, 30, 0, 150,
		},
		{
			857, 255, 5, 5, 85, 150, 857, 255, 5, 5, 85, 150, 870, 0, 2, 1, 0, 0, 866, 0,
			2816, 0, 2, 0, 100, 861, 150,
		},
		{
			838, 274, 5, 4, 80, 120, 838, 274, 6, 4, 80, 120, 851, 0, 2, 1, 0, 0, 847, 0,
			2816, 2868, 2, 0, 100, 842, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2712, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 2682, 600,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2688, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 2692, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 2698, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2708, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2712, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2716, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 666, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 705, 2, 1, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 767, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 940, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 1142, 1214, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 1213, 1214, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
			2720, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
			2816, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1603, 1607, 0, 0, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			0, 292, 0, 8, 100, 255, 0, 292, 0, 8, 100, 255, 1132, 1136, 0, 0, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
		{
			1040, 0, 0, 0, 100, 255, 1040, 0, 0, 0, 100, 255, 1044, 1048, 0, 0, 1049, 0, 0, 0,
			2816, 1050, 2, 0, 100, 0, 150,
		},
		{
			1054, 0, 0, 0, 100, 255, 1054, 0, 0, 0, 100, 255, 1058, 1062, 0, 0, 1063, 0, 0, 0,
			2816, 1064, 2, 0, 100, 0, 150,
		},
		{
			1068, 0, 0, 0, 100, 255, 1068, 0, 0, 0, 100, 255, 1072, 1076, 0, 0, 1077, 0, 0, 0,
			2816, 1078, 2, 0, 100, 0, 150, 2574,
		},
		{
			1082, 0, 0, 0, 100, 255, 1082, 0, 0, 0, 100, 255, 1086, 1090, 0, 0, 1091, 0, 0, 0,
			2816, 1092, 2, 0, 100, 0, 150,
		},
		{
			0, 286, 0, 5, 100, 255, 0, 286, 0, 5, 100, 255, 1194, 1198, 0, 0, 0, 0, 0, 0,
			2768, 0, 2, 0, 100, 0, 150,
		},
	},
	{
		{ { 0 }, 2532, 8 },
		{ { 0, 0, 2533 } },
		{ { 0, 2645 } },
		{ { 0, 2623 } },
		{ { 0, 2534 } },
		{ { 0, 0, 0, 525 } },
		{ { 0, 0, 0, 526 } },
		{ { 0, 0, 0, 528 } },
		{ { 0, 2535 } },
		{ { 0, 2540 } },
		{ { 0, 2548 } },
		{ { 0, 2570 } },
		{ { 0, 2622 } },
		{ { 0 }, 2541, 8 },
		{ { 0 }, 2574, 1, 2574, 2 },
		{ { 0, 0, 2542 } },
		{ { 0, 0, 2552 } },
		{ { 0 }, 2574, 8 },
		{ { 0 }, 2544, 8 },
		{ { 0 }, 2574, 2 },
		{ { 0 }, 2574 },
		{ { 0, 413, 414, 415, 416, 417 } },
		{ { 0, 0, 0, 0, 0, 0, 418 } },
		{ { 0, 4 } },
		{ { 0, 2545 } },
		{ { 0, 2546 } },
		{ { 0, 2546 } },
		{ { 0, 2547 } },
		{ { 0, 2548 } },
		{ { 0, 2600 } },
		{ { 0, 0, 2547 } },
		{ { 0, 2548 } },
		{ { 0, 2549 } },
		{ { 0, 2552 } },
		{ { 0, 2554 } },
		{ { 0, 407 } },
		{ { 0, 2555 } },
		{ { 0, 2556 }, 2557, 2 },
		{ { 2569, 2568 } },
		{ { 0, 2558 } },
		{ { 2560, 0, 2559 } },
		{ { 0, 2561 }, 2562, 2 },
		{ { 2564, 0, 2563 } },
		{ { 0, 2565, 0, 2565 } },
		{ { 0, 2566, 0, 2566 } },
		{ { 2567, 2567 } },
		{ { 2569, 0, 2568 } },
		{ { 0, 2601 } },
		{ { 0, 2570 } },
		{ { 0, 2571 }, 2572 },
		{ { 0 }, 2576, 8 },
		{ { 0, 2579 } },
		{ { 0, 2622 } },
		{ { 0 }, 2583, 8 },
		{ { 0, 2635 } },
		{ { 0 }, 2573, 8 },
		{ { 0, 2584, 0, 2585 } },
		{ { 0 }, 2586, 1, 2586, 2 },
		{ { 0, 2590 } },
		{ { 0, 2645 } },
		{ { 0, 2593 } },
		{ { 0 }, 2575, 8 },
		{ { 0, 34 } },
		{ { 0, 1786 } },
		{ { 0 }, 45, 8 },
		{ { 0, 2601 } },
		{ { 0, 0, 2594 } },
		{ { 0, 2543 } },
		{ { 0 }, 667, 8 },
		{ { 0, 2596 } },
		{ { 0 }, 2599, 8 },
		{ { 0, 2600 } },
		{ { 0, 2603 } },
		{ { 0, 2604 } },
		{ { 0, 2605 } },
		{ { 0, 2606 } },
		{ { 0, 2607 } },
		{ { 0, 2608 } },
		{ { 0, 2609 } },
		{ { 0, 2610 }, 2611 },
		{ { 0, 2579 } },
		{ { 0, 2612 } },
		{ { 0, 2617 } },
		{ { 0, 2618 } },
		{ { 0, 2619 } },
		{ { 0, 2620 } },
		{ { 0, 2621 } },
		{ { 0, 2622 } },
		{ { 0, 2623 } },
		{ { 0, 2624 } },
		{ { 0, 2625 } },
		{ { 0, 2626 } },
		{ { 0, 2627 } },
		{ { 0, 1981, 0, 0, 0, 1981 } },
		{ { 0, 2628 } },
		{ { 0, 2629 } },
		{ { 0, 2630 }, 45, 2 },
		{ { 0 }, 2631, 8 },
		{ { 0, 2632 } },
		{ { 0 }, 2578, 8 },
		{ { 0, 2633 } },
		{ { 0, 2636 } },
		{ { 0, 2534 } },
		{ { 0, 0, 46 }, 49, 1 },
		{ { 0, 2642 } },
		{ { 0, 0, 2643 } },
		{ { 0, 2644, 2644 } },
		{ { 0, 2662 } },
		{ { 0, 0, 0, 30 }, 2555, 4 },
		{ { 0, 2650 } },
		{ { 0 }, 2661, 1, 2661, 2 },
		{ { 0, 2651 } },
		{ { 0, 2652 } },
		{ { 0, 2653 } },
		{ { 0 }, 2654, 1 },
		{ { 0, 2658 } },
		{ { 0, 2659 } },
		{ { 0, 2663 } },
		{ { 0, 2655 } },
		{ { 0 }, 2656, 1, 2656 },
		{ { 0, 2657, 0, 0, 0, 2657 } },
	},
	{
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18120), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18120), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16776),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21384), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16872),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19320), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17784), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18600),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18600), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18600), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19368), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18504),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19560), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), NULL, NULL,
		NULL, NULL, NULL, NULL,
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17352),
		NULL, NULL, NULL, NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16776), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18600),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18264), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18264), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17736), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20040), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20040), NULL,
		NULL, NULL, NULL, NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888),
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832),
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17304), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18840),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18840), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20232), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18840), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18840),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18552), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19224),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16728), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16728), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21720), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21720),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19848), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16920), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16968), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17016), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20472), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20328), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20712), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20568), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20808),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20760), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18744), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21624),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280), NULL, NULL,
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21288), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19752), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18552), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21240),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21240),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19080), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19080), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19080), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19704), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21192), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21192),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18264), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17400),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17400), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18168), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20856), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20904), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20952),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21000), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21336), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21384), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20616), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20616),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19272), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21048),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21096), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20856), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18840),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17064), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17064), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17544), NULL, NULL, NULL,
		NULL, NULL, NULL, NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20712), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18216),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18216), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20568), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280), NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18792), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18792), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18792), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20328), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20664), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18792), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18792),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17592),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19992), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17640), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19992), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17112),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17112), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18360), NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19416), NULL, NULL, NULL,
		NULL, NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20520),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20376), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19272), NULL, NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19464), NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17112), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18696), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18888),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18456), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20280), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21336), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21336), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21336), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16680), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20184), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), NULL, NULL, NULL,
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19896), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18648), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496),
		NULL, NULL, NULL, NULL,
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18168), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18168),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18168), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21384), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19608), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19608),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20088), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18984), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19032), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20616), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19800),
		NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21144), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20568), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20520), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19656), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21144), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21144), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21144),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21144), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20616), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18408), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18408), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18408), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18408),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18408), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19128),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19944), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17880), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22440), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22344), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22344),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22296), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22008), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22008), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18072), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22296),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18072), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18072), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496),
		NULL, NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22104), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21816), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22392),
		NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21576), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18024),
		NULL, NULL, NULL, NULL,
		NULL, NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17256),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17160), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21528),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21864), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21864),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21864), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 18312), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22440), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17928), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17976), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22056), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19176), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19176), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19512), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21768),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20136), NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17832), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19512),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21672),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22200), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20088), NULL, NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 20088), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22248), NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21912),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21720), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21720), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16728), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 16728),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 17496), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432), NULL,
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22248), NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21432),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 19080), NULL, NULL, (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21960),
		(UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 22152), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480), (UNITSNDOBJECT *)((BYTE *)&sgtUnitSndTableBlock + 21480), NULL,
		NULL, NULL, NULL, NULL,
		NULL, NULL, NULL, NULL,
		NULL, NULL,
	},
	{
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3000),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2160),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2160),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6240),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9360),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1080),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1080),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2760),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2280),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5760),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4800),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7680),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 360),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 360),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2880), NULL, NULL,
		NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9120),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4200),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9240),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8760),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8760),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 240),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14160), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14520),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15840), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 0), NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13920),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1200),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14280),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5880), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6000),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3120),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1920),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 720),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 720), NULL, NULL, NULL,
		NULL, NULL, NULL, NULL,
		NULL, NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5520), NULL, NULL,
		NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9720),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1560),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2520),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7560), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7800),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7920),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 600),
		NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5400),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14400),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6120),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16440),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16320), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 120),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9000),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5640),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8520),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8520), NULL, NULL, NULL,
		NULL, NULL, NULL, NULL,
		NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7080), NULL, NULL,
		NULL, NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6720), NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16560),
		NULL, NULL, NULL, NULL,
		NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14640),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1680),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3240),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 1800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16560),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4560),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4680), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 14880), NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3720),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16560), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 16560), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4080),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 4920),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5280),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5280), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 6960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8160),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15360), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 5160),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 7200), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10200), NULL, NULL,
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10680),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10920), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10800),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10800), NULL, NULL, NULL,
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 10560), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13560), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13680),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11640), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12360),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13080),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13080), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13200),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13200), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9480), NULL, NULL,
		NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13440), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13320), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12840),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12840),
		NULL, NULL, NULL, NULL,
		NULL, NULL, NULL, NULL,
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12480),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12480), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12240),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12240), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11760),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11760), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		NULL, NULL, NULL, NULL,
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 2640), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12720), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12120), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12000),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12000), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960), NULL, NULL, NULL,
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11400), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11160), NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12960),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 12960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 8880),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 13800), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 9600), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 3840), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11040),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 15960), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11520),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11520), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11520), NULL,
		NULL, NULL, (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11040), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11280),
		(UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11280), (UNITSNDMONSTER *)((BYTE *)&sgtUnitSndTableBlock + 11280), NULL,
	},
	{
		0, 2878, 2883, 2953, 2957, 2955, 2934, 2936, 2959, 2937, 2961, 2768,
		0, 2902, 2907, 3031, 3035, 3033, 3012, 3014, 3037, 3015, 3039, 2816,
		0, 2894, 2899, 3109, 3113, 3111, 3090, 3092, 3115, 3093, 3117, 2720,
		0, 2886, 2891, 3187, 3191, 3189, 3168, 3170, 3193, 3171, 3195, 2768,
		0, 2910, 2915, 3265, 3269, 3267, 3246, 3248, 3271, 3249, 3273, 2720,
		0, 2918, 2923, 3343, 3347, 3345, 3324, 3326, 3349, 3327, 3351, 2720,
		0, 2926, 2931, 3421, 3425, 3423, 3402, 3404, 3427, 3405, 3429, 2720,
	},
	{
		(UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27104), (UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27296), (UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27200), (UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27248),
		(UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27152), (UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27392), (UNITSNDPLAYER *)((BYTE *)&sgtUnitSndTableBlock + 27344),
	},
	{
		{ { 17 }, 2, 37 },
		{ { 34, 35, 36, 37 }, 6, 39 },
		{ { 8, 9, 10, 11, 12, 13, 14, 15, 16 }, 1, 40 },
		{ { 29, 30, 31 }, 6, 41 },
		{ { 26, 27 }, 3, 42 },
		{ { 20, 21, 22, 23, 24, 25 }, 5, 43 },
		{ { 38 }, 6, 45 },
		{ { 2, 3, 4, 5, 6, 7 }, 1, 46 },
		{ { 74 }, 12, 54 },
		{ { 58 }, 13, 55 },
		{ { 110 }, 31, 75 },
		{ { 120 }, 35, 77 },
		{ { 121 }, 34, 76 },
		{ { 132 }, 36, 78 },
	},
	{
		(UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27464), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27512), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27560), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27608),
		(UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27656), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27704), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27752), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27800),
		(UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27848), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27896), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27944), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 27992),
		(UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 28040), (UNITSNDLEVELSONG *)((BYTE *)&sgtUnitSndTableBlock + 28088), NULL,
	},
};
typedef UNITSNDMONSTER T_sgatUnitSndMonsters[139];
#define sgatUnitSndMonsters (*(T_sgatUnitSndMonsters *)((BYTE *)&sgtUnitSndTableBlock + 0))
typedef UNITSNDOBJECT T_sgatUnitSndObjects[121];
#define sgatUnitSndObjects (*(T_sgatUnitSndObjects *)((BYTE *)&sgtUnitSndTableBlock + 16680))
typedef UNITSNDOBJECT *T_sgaptUnitSndObjects[578];
#define sgaptUnitSndObjects (*(T_sgaptUnitSndObjects *)((BYTE *)&sgtUnitSndTableBlock + 22488))
typedef UNITSNDMONSTER *T_sgaptUnitSndMonsters[NUM_MONSTERCLASS];
#define sgaptUnitSndMonsters (*(T_sgaptUnitSndMonsters *)((BYTE *)&sgtUnitSndTableBlock + 24800))
typedef UNITSNDPLAYER *T_sgaptUnitSndPlayers[NUM_PLAYERCLASS];
#define sgaptUnitSndPlayers (*(T_sgaptUnitSndPlayers *)((BYTE *)&sgtUnitSndTableBlock + 27436))
typedef UNITSNDLEVELSONG *T_sgaptUnitSndLevelSongs[15];
#define sgaptUnitSndLevelSongs (*(T_sgaptUnitSndLevelSongs *)((BYTE *)&sgtUnitSndTableBlock + 28136))
int sganLevelSongPlayed[133] = {0};
DWORD sgdwUnitSnd10145bec = 0;
DWORD sgdwUnitSnd10145bf0 = 0;
DWORD sgdwUnitSnd10145bf4 = 0;
DWORD sgdwUnitSnd10145bf8 = 0;
DWORD sgdwUnitSnd10145bfc = 0;
DWORD sgdwUnitSnd10145c00 = 0;

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2);
int __fastcall UnitSndGetFloorKind(UNIT *ptUnit);
static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick);

#define NUM_LEVEL_IDS			133

#line 1089
static __inline DWORD UnitSndGetGfxClass(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = D2CommonUnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		D2CommonSkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwClass;
}

#line 1078
static __inline DWORD UnitSndGetGfxType(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = D2CommonUnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		D2CommonSkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return eType;
}

#line 1100
static __inline DWORD UnitSndGetGfxMode(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = D2CommonUnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		D2CommonSkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwMode;
}

extern void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick);
static UNITSNDMONSTER *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit);
static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit);
static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken);
static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode);
static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit);
static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit);
static void __fastcall UnitSndRemoveMonsterSounds(UNIT *ptUnit);
static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode);
static void __fastcall UnitSndPlaySkillSounds(UNIT *ptUnit, DWORD dwMode);

static const UNITSTATEOVERLAY sgatUnitStateOverlays[NUM_UNITSTATEOVERLAYS] =
{
	{ 32, 81 },
	{ 48, 36 },
	{ 64, 1 },
	{ 16, 54 },
	{ 112, 147 },
	{ 128, 21 },
	{ 144, 113 },
};
extern const int gnUnitSndUnused = 7;
void __fastcall UnitSndSetKeptCommand(DWORD dwCmd, UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	ptUnit->nKeptCmd = dwCmd;
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->dwKeptTargetType = eTOU;
	ptUnit->dwKeptTargetId = dwId;
}

DWORD __fastcall UnitSndGetKeptCommand(UNIT *ptUnit)
{
	return ptUnit->nKeptCmd;
}

void __fastcall UnitSndClearKeptCommand(UNIT *ptUnit)
{
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
}

void __fastcall UnitSndAddHitOverlay(UNIT *ptUnit, DWORD dwMode)
{
	int nIdx;
	DWORD dwState;
	int nOverlay;
	const UNITSTATEOVERLAY *ptRow;

	if (ptUnit->eType == UNIT_PLAYER)
	{
		if (dwMode != 0 && dwMode != 4 && dwMode != 19)
			return;
	}
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		if (dwMode != 0 && dwMode != 3 && dwMode != 13)
			return;
	}
	else
		return;
	dwState = ptUnit->dwHitClass & 240;
	if (!dwState || !(ptUnit->dwHitClass & 15))
		return;
	nOverlay = -1;
	for (nIdx = 0; nIdx < NUM_UNITSTATEOVERLAYS; nIdx++)
	{
		if (sgatUnitStateOverlays[nIdx].dwState == dwState)
			nOverlay = sgatUnitStateOverlays[nIdx].nOverlay;
	}
	if (nOverlay == -1)
		return;
	GfxUnitAddOverlay(ptUnit, (DWORD)nOverlay, 2, 0, 0, 0, 0, 0);
}

void __fastcall UnitSndChangeMode(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	ptUnit->dwFlags0 &= ~64;
	if (D2CommonUnitSetMode(ptUnit, dwMode))
	{
		GfxUnitLoadSet(ptUnit, 0);
		UnitSndAddHitOverlay(ptUnit, dwMode);
		UnitSndPlayModeSounds(ptUnit, dwMode, FALSE);
	}
}

void __fastcall UnitSndChangeModeQuiet(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	ptUnit->dwFlags0 &= ~64;
	if (D2CommonUnitSetMode(ptUnit, dwMode))
		GfxUnitLoadSet(ptUnit, 0);
}

void __fastcall UnitSndInit(void)
{
	int i;

	sgdwUnitSnd10145bec = 0;
	sgdwUnitSnd10145bf0 = 0;
	sgdwUnitSnd10145bf4 = 90;
	sgdwUnitSnd10145bf8 = 0;
	sgdwUnitSnd10145bfc = 0;
	for (i = 0; i < NUM_LEVEL_IDS; i++)
		sganLevelSongPlayed[i] = 0;
}

static __inline UNITSNDPLAYER *UnitSndPlayer(DWORD eUnitClass)
{
#line 5006
	D2ASSERT(eUnitClass < NUM_PLAYERCLASS);
	return sgaptUnitSndPlayers[eUnitClass];
}

DWORD __fastcall UnitSndGetHitClassSound(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;

#line 5037
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 5041
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	return sgatHitClassSounds[eHitClassBase].dwSound;
}

DWORD __fastcall UnitSndCalcHitClassLength(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;
	DWORD dwRate;

#line 5052
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 5056
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		dwRate = 1;
	return (((DWORD)sgatHitClassSounds[eHitClassBase].nFrames << 8) + 128) / dwRate;
}

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2)
{
	DWORD eType;
	DWORD dwHigh;

#line 5075
	D2ASSERT(ptUnit);
	{
		eType = UnitSndGetGfxType(ptUnit);
		*pdwSound = 0;
		*pdwSound2 = 0;
		if (eType == UNIT_MONSTER && ((MONSTATS *)D2CommonMonsterTblsGetStats(UnitSndGetGfxClass(ptUnit)))->bIsCritter)
			return;
		dwHigh = dwHitClass & 240;
		switch (dwHitClass & 15)
		{
		case 1:
			*pdwSound = 321;
			break;
		case 8:
		case 9:
			*pdwSound = 329;
			break;
		case 6:
		case 7:
			*pdwSound = 335;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			*pdwSound = 341;
			break;
		case 10:
		case 11:
			*pdwSound = 347;
			break;
		case 12:
			*pdwSound = 325;
			break;
		}
		switch (dwHigh)
		{
		case 32:
			*pdwSound2 = *pdwSound ? 356 : 353;
			break;
		case 48:
			if (!*pdwSound)
			{
				*pdwSound2 = 359;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 362;
			break;
		case 64:
			*pdwSound2 = *pdwSound ? 372 : 368;
			break;
		case 80:
			if (!*pdwSound)
			{
				*pdwSound2 = 376;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 376;
			break;
		case 16:
			if (*pdwSound)
				*pdwSound2 = 379;
			break;
		case 96:
			*pdwSound2 = 382;
			break;
		case 112:
			*pdwSound2 = 395;
			break;
		case 128:
			*pdwSound2 = 2390;
			break;
		case 176:
			*pdwSound2 = 391;
			break;
		}
	}
}
#line 5166

DWORD __fastcall UnitSndGetHitClassGroup(UNIT *ptUnit, DWORD dwHitClass)
{
	DWORD dwSound;

#line 5207
	D2ASSERT(ptUnit);
	dwSound = 0;
	switch (dwHitClass & 15)
	{
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		dwSound = 398;
		break;
	case 10:
	case 11:
		dwSound = 401;
		break;
	}
	return dwSound;
}

void __fastcall UnitSndAddInstance(UNIT *ptUnit, DWORD hInst)
{
	(void)D2SoundUtilListPush(UnitSndList(ptUnit), hInst);
}

void __fastcall UnitSndRemoveInstance(UNIT *ptUnit, DWORD hInst)
{
	D2SoundUtilListRemove(UnitSndList(ptUnit), hInst);
}

DWORD __fastcall UnitSndFindInstanceInGroup(UNIT *ptUnit, DWORD dwSound)
{
	int nFirst;
	int nCount;
	UNITSNDNODE *ptNode;
	int nSound;
	DWORD hInst;

#line 5270
	D2ASSERT(ptUnit);
	if (!SoundChanIsActive())
		return 0;
	nFirst = SoundHdrGetGroupFirst((int)dwSound);
	nCount = SoundHdrGetGroupSize(nFirst);
	for (ptNode = (UNITSNDNODE *)ptUnit->field_98; ptNode; ptNode = ptNode->ptNext)
	{
		hInst = ptNode->hInst;
		nSound = SoundInstGetSound(hInst);
		if (nSound >= nFirst && nSound < nFirst + nCount)
			return hInst;
	}
	return 0;
}

DWORD __fastcall UnitSndGetFirstInstance(UNIT *ptUnit)
{
	UNITSNDNODE *ptNode;

#line 5298
	D2ASSERT(ptUnit);
	ptNode = (UNITSNDNODE *)ptUnit->field_98;
	if (ptNode)
		return ptNode->hInst;
	return 0;
}

void __fastcall UnitSndRemoveInstances(UNIT *ptUnit, DWORD dwForce)
{
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;

	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
		SoundInstRemoveUnitMaybeStop(ptNode->hInst, ptUnit, dwForce);
		ptNode = ptNext;
	}
}

void __fastcall UnitSndRemoveLoopInstances(UNIT *ptUnit)
{
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;

	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		if (SoundHdrGetLoop(SoundInstGetSound(hInst)))
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 0);
		ptNode = ptNext;
	}
}

static __inline DRLGTILE *UnitSndFindRoomTile(DWORD hRoom, int nX, int nY, int *pnTileX, int *pnCount)
{
	GAMERECT atRect[2];
	int nTileY;
	DRLGTILE *ptTiles;
	DRLGTILE *ptTile;
	DWORD i;

	D2CommonDungeonRoomCopyRects(hRoom, atRect);
	*pnTileX = (nX - atRect[0].nX) / 5;
	nTileY = (nY - atRect[0].nY) / 5;
	ptTiles = (DRLGTILE *)D2CommonDungeonRoomGetSecondTileArray(hRoom, pnCount);
	for (i = 0; i < (DWORD)*pnCount; i++)
	{
		ptTile = &ptTiles[i];
		if (ptTile->nX == *pnTileX && ptTile->nY == nTileY)
			return ptTile;
	}
	return NULL;
}

static __inline int UnitSndGetTileKind(DRLGTILE *ptTile)
{
	WORD wFlags;

	if (!ptTile->pTile)
		return 0;
	wFlags = ((D2TILE *)ptTile->pTile)->wFlags;
	if (wFlags & 32)
		return 1;
	if (wFlags & 8)
		return 2;
	if (wFlags & 16)
		return 3;
	if (wFlags & 64)
		return 4;
	if (wFlags & 128)
		return 6;
	if (wFlags & 1024)
		return 5;
	return 0;
}

int __fastcall UnitSndGetFloorKind(UNIT *ptUnit)
{
	SOUNDENVIRON *ptEnviron;
	int nKind;
	int nX;
	int nY;
	DWORD hRoom;
	DRLGTILE *ptTile;
	int nTileKind;
	int nNear;
	int k;

	ptEnviron = SoundHdrGetEnviron(SoundHdrGetPlayerSoundEnv());
	nKind = 1;
	if (ptEnviron && ptEnviron->nMaterial1 > 0 && ptEnviron->nMaterial1 < 7)
		nKind = ptEnviron->nMaterial1;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	ptTile = UnitSndFindRoomTile(hRoom, nX, nY, &k, &nNear);
	if (ptTile)
	{
		nTileKind = UnitSndGetTileKind(ptTile);
		if (nTileKind)
			return nTileKind;
		return nKind;
	}
	{
		DWORD *phNear;
		D2CommonDungeonRoomGetNear(hRoom, &phNear, &nNear);
		for (k = 0; k < nNear; k++)
		{
			int nTileX;
			int nCount;
			ptTile = UnitSndFindRoomTile(phNear[k], nX, nY, &nTileX, &nCount);
			if (ptTile)
			{
				nTileKind = UnitSndGetTileKind(ptTile);
				if (nTileKind)
					return nTileKind;
				break;
			}
		}
	}
	return nKind;
}

DWORD __fastcall UnitSndGetFootstepSound(UNIT *ptUnit, BOOL fRun)
{
	UNITSNDMONSTER *ptRecord = NULL;
	DWORD dwSound = 0;
	DWORD eType;

	eType = UnitSndGetGfxType(ptUnit);
	if (eType == UNIT_PLAYER)
		dwSound = UnitSndPlayer(UnitSndGetGfxClass(ptUnit))->dwFootstepSound;
	else if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return 0;
		dwSound = ptRecord->dwFootstepSound;
	}
	else
		dwSound = 0;
	if (!dwSound)
		return 0;
	switch (UnitSndGetFloorKind(ptUnit))
	{
	case 2:
		dwSound += 4;
		break;
	case 3:
		dwSound += 8;
		break;
	case 4:
		dwSound += 12;
		break;
	case 6:
		dwSound += 20;
		break;
	case 5:
		dwSound += 16;
		break;
	}
	if (fRun)
		dwSound += 24;
	return dwSound;
}

extern DWORD UnitSndLastStep(UNIT *ptUnit);   __inline DWORD UnitSndLastStep(UNIT *ptUnit)
{
#line 5430
	D2ASSERT(ptUnit);
	return ptUnit->dwLastStepTick;
}

void __fastcall UnitSndUpdateFootsteps(UNIT *ptUnit)
{
	DWORD eType;
	DWORD dwMode;
	BOOL fSteps;
	DWORD dwBase;
	int nFrame;
	DWORD dwRate;
	DWORD dwFrames;
	DWORD dwSteps;
	int nFirst;
	DWORD dwSound2;
	DWORD dwChance;
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwPeriod;
	DWORD dwSince;
	DWORD dwStep;
	int nAt;
	int nAfter;
	int nBefore;
	DWORD hInst;
	int nVolume;

	eType = UnitSndGetGfxType(ptUnit);
	dwMode = UnitSndGetGfxMode(ptUnit);
	if (eType == UNIT_MONSTER)
	{
		dwBase = D2CommonMonsterUnitGetTypeLocalIndex(ptUnit);
		fSteps = FALSE;
		if (dwMode == 2 || dwMode == 15)
			fSteps = TRUE;
		if (dwBase == 15 && dwMode == 1)
			fSteps = TRUE;
		else if (dwBase == 110)
			fSteps = dwMode == 8;
		if (!fSteps)
			return;
	}
	nFrame = (int)ptUnit->nAnimPos;
	dwFrames = ptUnit->nAnimLength;
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		return;
	nFirst = 0;
	dwSteps = 2;
	dwSound2 = 0;
	dwChance = 100;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (ptRecord)
		{
			nFirst = (int)(ptRecord->dwFirstStepFrame << 8);
			dwSteps = ptRecord->dwNumSteps;
			dwSound2 = ptRecord->dwFootstepSound2;
			dwChance = ptRecord->dwFootstep2Chance;
			if (!dwSteps)
				return;
		}
	}
	dwTick = GameGetFrameNumber();
	dwPeriod = dwFrames / (dwSteps * dwRate);
	dwSince = dwTick - UnitSndLastStep(ptUnit);
	if (dwSteps > 1 && dwSince < dwPeriod * 2 / 3)
		return;
	dwStep = dwFrames / dwSteps;
	nAt = ClientCalcCircularDistance(nFrame, nFirst, (int)dwStep);
	nAfter = ClientCalcCircularDistance(nFrame + (int)dwRate, nFirst, (int)dwStep);
	nBefore = ClientCalcCircularDistance(nFrame - (int)dwRate, nFirst, (int)dwStep);
	if (nAt >= nAfter || nAt >= nBefore)
		return;
	fSteps = FALSE;
	if (eType == UNIT_PLAYER && dwMode == 3)
		fSteps = TRUE;
	else if (eType == UNIT_MONSTER && dwMode == 15)
		fSteps = TRUE;
	hInst = SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, fSteps), ptUnit, 0, 0, 0);
	if (hInst)
	{
		nVolume = 255;
		if (ptUnit != UnitGetPlayer())
			nVolume = 200;
		if (dwSince > dwPeriod * 3 / 2)
			nVolume = nVolume * 160 / 255;
		SoundInstSetVolume(hInst, (DWORD)nVolume);
	}
	if (dwSound2 && (DWORD)SoundSongRollBelow(100) < dwChance)
		SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
	ptUnit->dwLastStepTick = dwTick;
}

void __fastcall UnitSndRemoveSkillSounds(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	int nGroup;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		nGroup = SoundHdrGetGroupFirst(SoundInstGetSound(hInst));
		if (nGroup == (int)ptRecord->dwSkill1Sound || nGroup == (int)ptRecord->dwSkill2Sound || nGroup == (int)ptRecord->dwSkill3Sound || nGroup == (int)ptRecord->dwSkill4Sound)
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}

extern BYTE UnitSndModeTaken(UNIT *ptUnit);   __inline BYTE UnitSndModeTaken(UNIT *ptUnit)
{
#line 5342
	D2ASSERT(ptUnit);
	return ptUnit->field_90;
}

static __inline DWORD UnitSndGetLastMode(UNIT *ptUnit)
{
#line 5364
	D2ASSERT(ptUnit);
	return ptUnit->field_94;
}

static __inline UNITSNDOBJECT *UnitSndObject(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5821
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	return sgaptUnitSndObjects[eUnitClass];
}

extern void UnitSndPlayObjectSound(UNIT *ptUnit, DWORD dwSound);   __inline void UnitSndPlayObjectSound(UNIT *ptUnit, DWORD dwSound)
{
	DWORD hInst;
	DWORD hNode;
	int nFirst;
	int nCount;
	int nSound;
	UNITSNDNODE *ptNode;

	hInst = 0;
	if (SoundChanIsActive())
	{
		nFirst = SoundHdrGetGroupFirst((int)dwSound);
		nCount = SoundHdrGetGroupSize(nFirst);
		for (ptNode = *UnitSndList(ptUnit); ptNode; ptNode = ptNode->ptNext)
		{
			hNode = ptNode->hInst;
			nSound = SoundInstGetSound(hNode);
			if (nSound >= nFirst && nSound < nFirst + nCount)
			{
				hInst = hNode;
				break;
			}
		}
	}
	if (!hInst)
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
}

static DWORD UnitSndGetObjectSound(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5841
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	ptObject = sgaptUnitSndObjects[eUnitClass];
	dwSound = 0;
	if (ptObject)
	{
		if (eUnitClass == 61)
			dwSound = sgatUnitSndObjects[21].adwSound[nMode];
		else if (ptObject->dwSound1 || ptObject->dwSound2)
		{
			if (ptObject->nSound1Mode == nMode || ptObject->nSound1Mode == 8)
				dwSound = ptObject->dwSound1;
			else if (ptObject->nSound2Mode == nMode || ptObject->nSound2Mode == 8)
				dwSound = ptObject->dwSound2;
		}
	}
	return dwSound;
}

static __inline void UnitSndPlayGibbetSound(UNIT *ptUnit)
{
	if (D2CommonUnitGetProximityMetric(ptUnit, UnitGetPlayer()) < 20)
	{
		SoundInstCreateOrReuse(3671, ptUnit, 0, 0, 0);
		ptUnit->field_a0 = GameGetFrameNumber();
	}
}

static __inline BOOL UnitSndIsInTown(UNIT *ptUnit)
{
	DWORD hRoom;

	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	return hRoom && D2CommonDungeonRoomIsTown(hRoom);
}

static __inline BOOL UnitSndIsIdleMode(int nMode)
{
	return nMode == 1 || nMode == 2 || nMode == 15;
}

static __inline BOOL UnitSndIsClassIdleMode(DWORD dwBase, int nMode)
{
	return (dwBase == 110 && nMode == 8) ? TRUE : (dwBase == 136 && nMode == 11);
}

static __inline DWORD UnitSndGetAmbientSound(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;

	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return 0;
	return ptRecord->dwAmbientSound;
}

void __fastcall UnitSndUpdateModeSounds(UNIT *ptUnit)
{
	int nMode;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;
	BOOL fAlways;
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwDelay;
	DWORD dwBase;
	BOOL fIdle;

	nMode = (int)UnitSndGetGfxMode(ptUnit);
	if (UnitSndGetGfxType(ptUnit) == UNIT_OBJECT)
	{
		if (UnitSndGetGfxClass(ptUnit) == 26 && nMode == 0 && !UnitSndGetAmbientTick(ptUnit))
			UnitSndPlayGibbetSound(ptUnit);
		if (UnitSndModeTaken(ptUnit) && nMode == (int)UnitSndGetLastMode(ptUnit))
			return;
		dwSound = UnitSndGetObjectSound(ptUnit, nMode);
		if (dwSound)
			UnitSndPlayObjectSound(ptUnit, dwSound);
		else
			UnitSndRemoveLoopInstances(ptUnit);
		fAlways = FALSE;
		if (UnitSndGetGfxClass(ptUnit) == 59)
			fAlways = TRUE;
		if (UnitSndModeTaken(ptUnit) || fAlways)
		{
			int nPrev = (int)UnitSndGetLastMode(ptUnit);
			ptObject = UnitSndObject(ptUnit, nMode);
			if (ptObject && !(ptObject == &sgatUnitSndObjects[106] && nPrev > nMode))
			{
				dwSound = ptObject->adwSound[nMode];
				if (dwSound)
					SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
			}
		}
		UnitSndSetModeTaken(ptUnit, TRUE);
		UnitSndSetLastMode(ptUnit, (DWORD)nMode);
	}
	else if (UnitSndGetGfxType(ptUnit) == UNIT_MONSTER)
	{
		dwBase = D2CommonMonsterUnitGetTypeLocalIndex(ptUnit);
		fIdle = FALSE;
		if (UnitSndIsIdleMode(nMode))
			fIdle = TRUE;
		if (UnitSndIsClassIdleMode(dwBase, nMode))
			fIdle = TRUE;
		if (!fIdle)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		dwSound = UnitSndGetAmbientSound(ptUnit);
		dwTick = GameGetFrameNumber();
		dwDelay = ptRecord->dwAmbientDelay;
		if (!dwSound || UnitSndFindInstanceInGroup(ptUnit, dwSound))
			return;
		if (dwTick - sgdwUnitSnd10145bec < sgdwUnitSnd10145bf4)
			return;
		if (dwTick - UnitSndGetLastSoundTick(ptUnit) < dwDelay)
			return;
		if (dwTick - UnitSndGetAmbientTick(ptUnit) < dwDelay)
			return;
		if (UnitSndIsInTown(ptUnit))
			return;
		if (!SoundInstTestUnitHeard(ptUnit))
			return;
		if (SoundSongRollBelow(15))
			return;
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
		sgdwUnitSnd10145bec = dwTick;
		UnitSndSetAmbientTick(ptUnit, dwTick);
		sgdwUnitSnd10145bf4 = SoundSongRollBetween(30, 90);
	}
}

static UNITSNDMONSTER *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit)
{
	DWORD eUnitClass;
	UNITSNDMONSTER *ptRecord;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5016
	D2ASSERT(eUnitClass < NUM_MONSTERCLASS);
	ptRecord = sgaptUnitSndMonsters[eUnitClass];
	if (ptRecord == &sgatUnitSndMonsters[83] && (MonsterIsUnique(ptUnit) || MonsterIsMinion(ptUnit)))
		return &sgatUnitSndMonsters[84];
	if (ptRecord == &sgatUnitSndMonsters[9] && MonsterIsSuperUnique(ptUnit) && !D2CommonDrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(ptUnit))))
		return &sgatUnitSndMonsters[12];
	return ptRecord;
}

static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit)
{
#line 5243
	D2ASSERT(ptUnit);
	return (UNITSNDNODE **)&ptUnit->field_98;
}

static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken)
{
#line 5353
	D2ASSERT(ptUnit);
	ptUnit->field_90 = (BYTE)fTaken;
}

static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode)
{
#line 5375
	D2ASSERT(ptUnit);
	ptUnit->field_94 = dwMode;
}

static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit)
{
#line 5386
	D2ASSERT(ptUnit);
	return ptUnit->field_9c;
}

static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit)
{
#line 5408
	D2ASSERT(ptUnit);
	return ptUnit->field_a0;
}

static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick)
{
#line 5419
	D2ASSERT(ptUnit);
	ptUnit->field_a0 = dwTick;
}

static __inline void UnitSndFadeAmbientSound(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptOwn;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	int nIdle;

	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
		hInst = ptNode->hInst;
		ptOwn = UnitSndGetMonsterRecord(ptUnit);
		nIdle = !ptOwn ? 0 : (int)ptOwn->dwAmbientSound;
		if (SoundHdrGetGroupFirst(SoundInstGetSound(hInst)) == nIdle)
		{
			if (!SoundInstHasMultipleUnits(hInst))
				SoundInstFadeToVolume(hInst, 0, 0, 6);
			else
				SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		}
		ptNode = ptNext;
	}
}

void __fastcall UnitSndPlayHitSounds(UNIT *ptUnit, DWORD dwMode, BOOL fDelay)
{
	DWORD dwHitClass;
	DWORD dwSound;
	DWORD dwDelay;
	UNITSNDMONSTER *ptRecord;
	DWORD dwChance;
	BOOL fPlay;
	DWORD hInst;
	DWORD dwSound2;
	DWORD dwDelay2;
	DWORD dwVolume;
	DWORD dwRate;
	DWORD eType;

	eType = UnitSndGetGfxType(ptUnit);
	if (eType == UNIT_PLAYER)
	{
		dwHitClass = D2CommonUnitGetStateByte(ptUnit);
		dwSound = UnitSndGetHitClassSound(ptUnit, dwHitClass);
		dwDelay = UnitSndCalcHitClassLength(ptUnit, dwHitClass);
		if (!fDelay)
			dwDelay = 0;
		SoundInstCreateOrReuse(dwSound, ptUnit, dwDelay, 0, 0);
		UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
		return;
	}
	if (eType != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwSound = dwMode == 4 ? ptRecord->dwAttack1Sound : ptRecord->dwAttack2Sound;
	dwDelay = dwMode == 4 ? ptRecord->dwAttack1Delay : ptRecord->dwAttack2Delay;
	if (!fDelay)
		dwDelay = 0;
	if (dwMode == 4)
		dwChance = ptRecord->dwAttack1Chance;
	else
		dwChance = ptRecord->dwAttack2Chance;
	fPlay = TRUE;
	if (!dwSound)
		fPlay = FALSE;
	if (dwChance < 100)
	{
		if (GameGetFrameNumber() - sgdwUnitSnd10145bf0 < 15)
			fPlay = FALSE;
		if (SoundInstTestUnitSpeechPlaying(ptUnit))
			fPlay = FALSE;
	}
	if (fPlay && (int)SoundSongRollBelow(100) < (int)dwChance)
	{
		UnitSndFadeAmbientSound(ptUnit);
		SoundInstCreateOrReuse(dwSound, ptUnit, dwDelay, 0, 0);
		UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
		sgdwUnitSnd10145bf0 = GameGetFrameNumber();
	}
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		dwRate = 1;
	if (dwMode == 4)
	{
		dwSound2 = ptRecord->dwAttack1Sound2;
		dwDelay2 = ptRecord->dwAttack1Delay2;
	}
	else
	{
		dwSound2 = ptRecord->dwAttack2Sound2;
		dwDelay2 = ptRecord->dwAttack2Delay2;
	}
	dwDelay2 = ((dwDelay2 << 8) + 128) / dwRate;
	if (dwMode == 4)
		dwVolume = ptRecord->dwAttack1Volume2;
	else
		dwVolume = ptRecord->dwAttack2Volume2;
	hInst = SoundInstCreateOrReuse(dwSound2, ptUnit, dwDelay2, 0, 0);
	if (hInst)
		SoundInstSetVolume(hInst, dwVolume);
}

void __fastcall UnitSndPlayModeSounds(UNIT *ptUnit, DWORD dwMode, BOOL fMode)
{
	DWORD eType;
	DWORD dwClass;
	UNITSNDMONSTER *ptRecord;
	DWORD hSkill;
	DWORD dwSkill;

	eType = UnitSndGetGfxType(ptUnit);
	dwClass = UnitSndGetGfxClass(ptUnit);
	if (!fMode)
		dwMode = UnitSndGetGfxMode(ptUnit);
	if (eType == UNIT_PLAYER)
	{
		switch (dwMode)
		{
		case 7:
		case 8:
			UnitSndPlayHitSounds(ptUnit, dwMode, TRUE);
			return;
		case 15:
			if (dwClass == 4)
				UnitSndPlayHitSounds(ptUnit, 15, TRUE);
			break;
		case 16:
			if (dwClass == 6)
				UnitSndPlayHitSounds(ptUnit, 16, TRUE);
			break;
		case 0:
		case 4:
		case 19:
			UnitSndPlayDeathHitSounds(ptUnit, dwMode);
			break;
		case 9:
			SoundInstCreateOrReuse(UnitSndGetHitClassGroup(ptUnit, ptUnit->dwHitClass), ptUnit, 0, 0, 0);
			ptUnit->field_9c = GameGetFrameNumber();
			sgdwUnitSnd10145bf0 = GameGetFrameNumber();
			break;
		case 12:
			if (dwClass == 6)
				SoundInstCreateOrReuse(255, ptUnit, 4, 0, 0);
			else
				SoundInstCreateOrReuse(255, ptUnit, 0, 0, 0);
			break;
		}
		return;
	}
	if (eType != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (hSkill)
#line 6244
		dwSkill = D2CommonSkillsGetNodeType(hSkill);
#line 5535
	else
		dwSkill = 319;
	if (dwMode == 14)
	{
		if (ptRecord == &sgatUnitSndMonsters[3])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[5] && dwSkill == 167)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[13] && dwSkill == 198)
			SoundInstCreateOrReuse(765, ptUnit, 0, 0, 0);
		if ((ptRecord == &sgatUnitSndMonsters[19] || ptRecord == &sgatUnitSndMonsters[45]) && dwSkill == 181)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[24] || ptRecord == &sgatUnitSndMonsters[46])
		{
			if (dwSkill == 157)
				dwMode = 8;
			else if (dwSkill == 182)
				dwMode = 9;
			else if (dwSkill == 181)
				dwMode = 10;
		}
		if (ptRecord == &sgatUnitSndMonsters[26] && dwSkill == 167)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[30])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[35])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[37])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[42])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[51] && dwSkill == 216)
			dwMode = 0;
		if (ptRecord == &sgatUnitSndMonsters[52])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[54])
			dwMode = 5;
		if (ptRecord == &sgatUnitSndMonsters[55] && dwSkill == 158)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[75])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[77])
			dwMode = 8;
	}
	if (dwMode == 7)
	{
		if (ptRecord == &sgatUnitSndMonsters[73])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[77])
			dwMode = 9;
	}
	switch (dwMode)
	{
	case 4:
	case 5:
		UnitSndPlayHitSounds(ptUnit, dwMode, TRUE);
		return;
	case 0:
	case 3:
	case 13:
		UnitSndPlayDeathHitSounds(ptUnit, dwMode);
		return;
	case 8:
	case 9:
	case 10:
	case 11:
		UnitSndPlaySkillSounds(ptUnit, dwMode);
		return;
	case 12:
		UnitSndRemoveMonsterSounds(ptUnit);
		return;
	}
}

static void __fastcall UnitSndRemoveMonsterSounds(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	DWORD dwGroup;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		dwGroup = (DWORD)SoundHdrGetGroupFirst(SoundInstGetSound(hInst));
		if (dwGroup == ptRecord->dwAttack1Sound || dwGroup == ptRecord->dwAttack2Sound || dwGroup == ptRecord->dwGetHitSound || dwGroup == ptRecord->dwAmbientSound || dwGroup == ptRecord->dwSkill1Sound || dwGroup == ptRecord->dwSkill2Sound || dwGroup == ptRecord->dwSkill3Sound || dwGroup == ptRecord->dwSkill4Sound || dwGroup == ptRecord->dwCreateSound || dwGroup == ptRecord->field_70 || dwGroup == ptRecord->field_74)
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}

#line 5401
static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode)
{
	DWORD dwHitClass;
	DWORD eType;
	DWORD dwSound;
	DWORD dwSound2;
	DWORD hInst;
	UNITSNDMONSTER *ptRecord;
	UNITSNDPLAYER *ptPlayer;
	DWORD dwDelay;
	DWORD dwModeSound;
	BOOL fSpeaking;

	eType = UnitSndGetGfxType(ptUnit);
	dwHitClass = ptUnit->dwHitClass;
	if (eType == UNIT_MONSTER && D2CommonStatsGetState(ptUnit, 146))
		return;
	UnitSndGetHitSounds(ptUnit, dwHitClass, (BOOL)dwMode, &dwSound, &dwSound2);
	hInst = SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
#line 5386
	if (hInst && ptUnit == UnitGetPlayer())
		SoundInstSetVolume(hInst, 255);
	if (eType == UNIT_MONSTER && dwMode == 0)
	{
		UnitSndRemoveMonsterSounds(ptUnit);
		UnitSndPause(ptUnit, -1);
	}
	if ((dwHitClass & 240) == 160)
		return;
	fSpeaking = FALSE;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (ptRecord)
		{
			if (dwMode == 3 || dwMode == 13)
			{
				if (SoundInstTestUnitSpeechPlaying(ptUnit))
					fSpeaking = TRUE;
				else
				{
					dwModeSound = ptRecord->dwGetHitSound;
					dwDelay = ptRecord->dwGetHitDelay;
				}
			}
			else
			{
				dwModeSound = ptRecord->dwDeathSound;
				dwDelay = ptRecord->dwDeathDelay;
			}
			if (!fSpeaking)
			{
				if (dwModeSound)
#line 5452
					SoundInstCreateOrReuse(dwModeSound, ptUnit, dwDelay, 0, 0);
				if (dwModeSound == 745)
				{
					SoundInstCreateOrReuse(746, ptUnit, 106, 0, 0);
					SoundInstCreateOrReuse(747, ptUnit, 193, 0, 0);
				}
			}
		}
	}
	else if (eType == UNIT_PLAYER)
	{
		ptPlayer = UnitSndPlayer(UnitSndGetGfxClass(ptUnit));
		if (ptPlayer)
		{
			if (dwMode == 4 || dwMode == 19)
			{
				if (SoundInstTestUnitSpeechPlaying(ptUnit))
					fSpeaking = TRUE;
				else
				{
					dwModeSound = ptPlayer->dwGetHitSound;
					dwDelay = 2;
				}
			}
			else
			{
				dwModeSound = ptPlayer->dwDeathSound;
				dwDelay = 1;
			}
			if (!fSpeaking && dwModeSound)
				SoundInstCreateOrReuse(dwModeSound, ptUnit, dwDelay, 0, 0);
		}
	}
	UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
	sgdwUnitSnd10145bf0 = GameGetFrameNumber();
}

static void __fastcall UnitSndPlaySkillSounds(UNIT *ptUnit, DWORD dwMode)
{
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwSound;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwTick = GameGetFrameNumber();
	if (dwMode == 8)
		dwSound = ptRecord->dwSkill1Sound;
	else if (dwMode == 9)
		dwSound = ptRecord->dwSkill2Sound;
	else if (dwMode == 10)
		dwSound = ptRecord->dwSkill3Sound;
	else if (dwMode == 11)
		dwSound = ptRecord->dwSkill4Sound;
	else
		return;
	if (dwSound == 2692)
	{
		if (dwTick - UnitSndGetLastSoundTick(ptUnit) < 25)
			return;
	}
	else if (!dwSound)
		return;
	SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
	sgdwUnitSnd10145bf0 = GameGetFrameNumber();
}

void __fastcall UnitSndPlayPlayerEvent(UNIT *ptUnit, WORD wEvent)
{
	UNITSNDPLAYER *ptPlayer;
	int nEvent;
	DWORD dwSound;
	UNIT *ptAt;
	DWORD dwSong;
	DWORD dwDelay;
	BOOL fOnce;
	DWORD dwTick;

	ptPlayer = UnitSndPlayer(ptUnit->dwClassId);
	if (!ptPlayer)
		return;
	nEvent = wEvent;
	dwSound = 0;
	ptAt = ptUnit;
	if (ptUnit == UnitGetPlayer() && UnitTestNoControlUnitOrDead())
		return;
	if (nEvent >= 24 && nEvent <= 31 && !SoundInstTestUnitSpeechPlaying(ptUnit))
		dwSound = ptPlayer->field_20 + nEvent * 2 - 48;
	if (nEvent >= 32 && nEvent <= 82)
	{
		dwSong = ptPlayer->field_24 + nEvent - 32;
		if (nEvent == 34)
		{
			SoundSongScheduleQuest(4687, 0, 300, 1, dwSong, 250, 1);
			return;
		}
		if (nEvent == 33)
		{
			SoundSongScheduleQuest(4685, 475, 800, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 36)
		{
			SoundSongScheduleQuest(0, 0, 1500, 0, dwSong, 0, 0);
			return;
		}
		if (nEvent == 32)
		{
			SoundSongScheduleQuest(4684, 0, 475, 0, dwSong, 425, 1);
			return;
		}
		if (nEvent == 49)
		{
			SoundSongScheduleQuest(4692, 475, 1100, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 51)
		{
			SoundSongScheduleQuest(4693, 0, 425, 1, dwSong, 375, 1);
			return;
		}
		if (nEvent == 65)
		{
			SoundSongScheduleQuest(4691, 0, 425, 0, dwSong, 375, 1);
			return;
		}
		if (nEvent == 74)
		{
			SoundSongScheduleQuest(4694, 0, 475, 0, dwSong, 325, 1);
			return;
		}
		if (nEvent == 79)
		{
			SoundSongScheduleQuest(4697, 0, 500, 1, dwSong, 475, 1);
			return;
		}
		if (nEvent == 81)
		{
			SoundSongScheduleQuest(4696, 0, 550, 1, dwSong, 400, 1);
			return;
		}
		if (nEvent == 82)
		{
			SoundSongScheduleQuest(4695, 0, 525, 1, dwSong, 425, 1);
			return;
		}
		switch (nEvent)
		{
		case 37:
		case 39:
		case 40:
		case 41:
		case 42:
		case 43:
		case 45:
		case 46:
		case 54:
		case 55:
			dwDelay = 0;
			break;
		default:
			dwDelay = 12;
			break;
		}
		UITextShowSpeechForSound(ptUnit, SoundInstGetSound(SoundInstCreateOrReuse(dwSong, ptUnit, dwDelay, 0, 0)));
		return;
	}
	fOnce = FALSE;
	switch (nEvent)
	{
	case 18:
		dwSound = ptPlayer->field_08;
		fOnce = TRUE;
		break;
	case 20:
		dwSound = ptPlayer->field_0c;
		fOnce = TRUE;
		break;
	case 21:
		dwSound = ptPlayer->field_10;
		fOnce = TRUE;
		break;
	case 22:
		dwSound = ptPlayer->dwTradeSound;
		fOnce = TRUE;
		break;
	case 19:
		dwSound = ptPlayer->field_18;
		fOnce = TRUE;
		break;
	case 23:
		dwSound = ptPlayer->dwTownSkillSound;
		fOnce = TRUE;
		break;
	case 1:
		dwSound = 235;
		break;
	case 2:
		dwSound = 7;
		ptAt = NULL;
		break;
	case 3:
		dwSound = 10;
		ptAt = NULL;
		break;
	case 4:
		dwSound = 11;
		ptAt = NULL;
		break;
	case 5:
		dwSound = 12;
		ptAt = NULL;
		break;
	case 6:
		dwSound = 13;
		ptAt = NULL;
		break;
	case 7:
		dwSound = 2230;
		break;
	case 8:
		dwSound = 2231;
		break;
	case 9:
		dwSound = 9;
		break;
	case 11:
		dwSound = 228;
		break;
	}
	if (fOnce && SoundInstTestUnitSpeechPlaying(ptUnit))
		return;
	if (!dwSound)
		return;
	if (fOnce)
	{
		dwTick = GameGetFrameNumber();
		if (dwSound == sgdwUnitSnd10145bfc && dwTick - sgdwUnitSnd10145bf8 < 75)
			return;
		sgdwUnitSnd10145bf8 = dwTick;
		sgdwUnitSnd10145bfc = dwSound;
	}
	UITextShowSpeechForSound(ptUnit, SoundInstGetSound(SoundInstCreateOrReuse(dwSound, ptAt, 0, 0, 0)));
}

void __fastcall UnitSndPlayEventById(DWORD dwId, BYTE bType, WORD wEvent)
{
	UNIT *ptUnit;
	UNITSNDMONSTER *ptRecord;
	DWORD hInst;

	ptUnit = UnitGetFromId(dwId, bType);
	if (!ptUnit)
		return;
	switch (wEvent)
	{
	case 89:
		SoundInstCreateOrReuse(4379, ptUnit, 0, 0, 0);
		return;
	case 10:
		hInst = SoundInstCreateOrReuse(2673, ptUnit, 0, 0, 0);
		SoundInstSetVolume(hInst, 120);
		return;
	case 92:
		SoundInstCreateOrReuse(2553, ptUnit, 0, 0, 0);
		return;
	case 83:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4615, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4615);
		}
		else
		{
			SoundInstCreateOrReuse(4625, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4625);
		}
		break;
	case 84:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4612, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4612);
		}
		else
		{
			SoundInstCreateOrReuse(4616, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4616);
		}
		break;
	case 85:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4613, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4613);
		}
		else
		{
			SoundInstCreateOrReuse(4619, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4619);
		}
		break;
	case 86:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4614, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4614);
		}
		else
		{
			SoundInstCreateOrReuse(4622, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4622);
		}
		break;
	case 14:
		if (UnitSndGetGfxClass(ptUnit) == 271)
			SoundInstCreateOrReuse(4290, ptUnit, 0, 0, 0);
		return;
	case 15:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		SoundInstCreateOrReuse(!ptRecord ? 0 : ptRecord->field_70, ptUnit, 0, 0, 0);
		return;
	case 16:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		if (GameGetFrameNumber() - sgdwUnitSnd10145bf0 < 4)
			return;
		SoundInstCreateOrReuse(ptRecord->field_74, ptUnit, SoundSongRollBelow(3) + 6, 0, 0);
		ptUnit->field_9c = GameGetFrameNumber();
		sgdwUnitSnd10145bf0 = GameGetFrameNumber();
		return;
	case 17:
		SoundInstCreateOrReuse(NpcChooseSound(ptUnit, 1), UnitGetPlayer(), 0, 1, 0);
		return;
	case 12:
		SoundInstCreateOrReuse(2634, ptUnit, 0, 0, 0);
		return;
	case 13:
		SoundInstCreateOrReuse(2635, ptUnit, 0, 0, 0);
		return;
	case 91:
		SoundSongDelayQuestUnitSound(25, TRUE);
		return;
	case 90:
		SoundInstCreateOrReuse(8, UnitGetPlayer(), 0, 0, 0);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER)
		UnitSndPlayPlayerEvent(ptUnit, wEvent);
}

extern DWORD UnitSndPaused(UNIT *ptUnit);   __inline DWORD UnitSndPaused(UNIT *ptUnit)
{
#line 5452
	D2ASSERT(ptUnit);
	return ptUnit->dwSoundsPaused;
}

void __fastcall UnitSndPause(UNIT *ptUnit, int nCount)
{
	DWORD eType;
	UNITSNDMONSTER *ptRecord;
	DWORD eUnitClass;
	UNITSNDOBJECT *ptObject;
	int i;

	eType = UnitSndGetGfxType(ptUnit);
	if (UnitSndPaused(ptUnit))
	{
		if (nCount > 0)
			return;
	}
	else if (nCount < 0)
		return;
	ptUnit->dwSoundsPaused = nCount > 0;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		SoundHdrChangeRefCount(ptRecord->dwAttack1Sound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwAttack2Sound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwGetHitSound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwDeathSound, nCount);
		SoundHdrChangeRefCount(ptRecord->field_74, nCount);
		SoundHdrChangeRefCount(ptRecord->dwFootstepSound2, nCount);
	}
	else if (eType == UNIT_OBJECT)
	{
		eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 6777
		D2ASSERT(eUnitClass < NUM_OBJECTS);
		ptObject = sgaptUnitSndObjects[eUnitClass];
		if (!ptObject)
			return;
		for (i = 0; i < NUM_OBJECTMODES; i++)
			SoundHdrChangeRefCount(ptObject->adwSound[i], nCount);
	}
}

void __fastcall UnitSndPlayLevelSong(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	int eLevelId;
	int nSong;
	UNITSNDLEVELSONG *ptSong;
	int i;
	DWORD dwLast;
	int fPlayed;
	BOOL fFound;

	ptPlayer = UnitGetPlayer();
	hRoom = D2CommonUnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	eLevelId = (int)D2CommonDungeonRoomGetLevelId(hRoom);
#line 6814
	D2ASSERT(eLevelId < NUM_LEVEL_IDS);
	if (eLevelId == (int)sgdwUnitSnd10145c00)
		return;
	fPlayed = sganLevelSongPlayed[eLevelId];
	sgdwUnitSnd10145c00 = (DWORD)eLevelId;
	if (fPlayed)
		return;
	nSong = 0;
	fFound = FALSE;
	while (1)
	{
		ptSong = sgaptUnitSndLevelSongs[nSong];
		if (!ptSong)
			return;
		for (i = 0; i < NUM_UNITSNDSONGLEVELS && ptSong->anLevel[i]; i++)
		{
			if (ptSong->anLevel[i] == eLevelId)
			{
				fFound = TRUE;
				break;
			}
		}
		if (fFound)
			break;
		if (++nSong >= NUM_UNITSNDLEVELSONGS)
			return;
	}
	for (i = 0; i < NUM_UNITSNDSONGLEVELS && ptSong->anLevel[i]; i++)
		sganLevelSongPlayed[ptSong->anLevel[i]] = 1;
	if (ptSong->dwQuestId && !UIQuestLogTestQuestFlagsClear(ptSong->dwQuestId))
		return;
	dwLast = UnitSndGetLastSoundTick(ptPlayer);
	if (GameGetFrameNumber() - dwLast <= 62)
		return;
	if (SoundInstTestSpeechNotReleased())
		return;
	UnitSndPlayPlayerEvent(ptPlayer, ptSong->wEvent);
}

#line 5633
__inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick)
{
#line 5397
	D2ASSERT(ptUnit);
	ptUnit->field_9c = dwTick;
}

#line 6853
void __fastcall UnitSndPlayCreateSound(UNIT *ptUnit)
{
	DWORD dwTick;
	UNITSNDMONSTER *ptRecord;
	DWORD dwSound;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	dwTick = GameGetFrameNumber();
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwSound = ptRecord->dwCreateSound;
	if (dwSound && !UnitIsDead(ptUnit) && !UnitSndGetAmbientTick(ptUnit))
	{
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
		sgdwUnitSnd10145bec = dwTick;
		ptUnit->field_a0 = dwTick;
		sgdwUnitSnd10145bf4 = SoundSongRollBetween(30, 90);
		return;
	}
	if (UnitSndGetGfxMode(ptUnit) == 8)
		UnitSndPlaySkillSounds(ptUnit, 8);
}

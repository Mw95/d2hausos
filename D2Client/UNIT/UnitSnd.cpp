/* The statement logic of UnitSndGetMonsterRecord, UnitSndPlayEventById, UnitSndPlayModeSounds, UnitSndPlayDeathHitSounds, UnitSndPlayLevelSong and UnitSndGetFloorKind follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\UnitSnd.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "../D2CmpTypes.h"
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

static UNITSNDOBJECT sgatUnitSndObjects[121] =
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
};
static UNITSNDOBJECT *sgaptUnitSndObjects[578] =
{
	NULL, &sgatUnitSndObjects[24], &sgatUnitSndObjects[73], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[30], &sgatUnitSndObjects[30], &sgatUnitSndObjects[2],
	&sgatUnitSndObjects[98], &sgatUnitSndObjects[101], NULL, &sgatUnitSndObjects[4],
	&sgatUnitSndObjects[55], &sgatUnitSndObjects[42], &sgatUnitSndObjects[42], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[46], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23],
	&sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[40],
	&sgatUnitSndObjects[40], &sgatUnitSndObjects[40], &sgatUnitSndObjects[56], &sgatUnitSndObjects[38],
	&sgatUnitSndObjects[60], &sgatUnitSndObjects[17], NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[14],
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[2], &sgatUnitSndObjects[40],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[24], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[33], &sgatUnitSndObjects[33], &sgatUnitSndObjects[100],
	&sgatUnitSndObjects[100], &sgatUnitSndObjects[22], &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[46], &sgatUnitSndObjects[70], &sgatUnitSndObjects[70], NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	NULL, &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[24],
	NULL, NULL, &sgatUnitSndObjects[13], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[24], NULL, &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[45], &sgatUnitSndObjects[72], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[74], &sgatUnitSndObjects[45], &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[39], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[53],
	&sgatUnitSndObjects[1], &sgatUnitSndObjects[1], &sgatUnitSndObjects[105], &sgatUnitSndObjects[105],
	&sgatUnitSndObjects[66], &sgatUnitSndObjects[72], &sgatUnitSndObjects[5], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[6], &sgatUnitSndObjects[106], &sgatUnitSndObjects[7], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[79], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[72], NULL, NULL, &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[76], &sgatUnitSndObjects[84], &sgatUnitSndObjects[81], &sgatUnitSndObjects[86],
	&sgatUnitSndObjects[85], &sgatUnitSndObjects[43], &sgatUnitSndObjects[106], &sgatUnitSndObjects[103],
	&sgatUnitSndObjects[106], &sgatUnitSndObjects[75], NULL, NULL,
	NULL, &sgatUnitSndObjects[106], &sgatUnitSndObjects[106], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[104], &sgatUnitSndObjects[25], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[96], NULL, NULL,
	&sgatUnitSndObjects[64], &sgatUnitSndObjects[39], &sgatUnitSndObjects[34], &sgatUnitSndObjects[95],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[104], &sgatUnitSndObjects[34], &sgatUnitSndObjects[95],
	&sgatUnitSndObjects[50], &sgatUnitSndObjects[50], &sgatUnitSndObjects[50], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[63], &sgatUnitSndObjects[72], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[94], &sgatUnitSndObjects[94],
	&sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[33], &sgatUnitSndObjects[15],
	&sgatUnitSndObjects[15], &sgatUnitSndObjects[27], &sgatUnitSndObjects[31], &sgatUnitSndObjects[25],
	&sgatUnitSndObjects[73], &sgatUnitSndObjects[87], &sgatUnitSndObjects[88], &sgatUnitSndObjects[89],
	&sgatUnitSndObjects[90], &sgatUnitSndObjects[104], &sgatUnitSndObjects[73], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[97], &sgatUnitSndObjects[98], &sgatUnitSndObjects[82], &sgatUnitSndObjects[82],
	&sgatUnitSndObjects[54], &sgatUnitSndObjects[73], &sgatUnitSndObjects[25], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[73], NULL, &sgatUnitSndObjects[72], &sgatUnitSndObjects[91],
	&sgatUnitSndObjects[92], &sgatUnitSndObjects[87], &sgatUnitSndObjects[72], &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[8], &sgatUnitSndObjects[8], NULL, NULL,
	&sgatUnitSndObjects[18], NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[84], &sgatUnitSndObjects[32],
	&sgatUnitSndObjects[32], &sgatUnitSndObjects[81], &sgatUnitSndObjects[75], NULL,
	&sgatUnitSndObjects[44], &sgatUnitSndObjects[44], &sgatUnitSndObjects[44], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[76], &sgatUnitSndObjects[83], &sgatUnitSndObjects[44], &sgatUnitSndObjects[44],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[104], &sgatUnitSndObjects[104], &sgatUnitSndObjects[19],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[25],
	&sgatUnitSndObjects[69], &sgatUnitSndObjects[20], &sgatUnitSndObjects[69], &sgatUnitSndObjects[9],
	&sgatUnitSndObjects[9], &sgatUnitSndObjects[72], &sgatUnitSndObjects[35], NULL,
	&sgatUnitSndObjects[57], NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndObjects[80],
	&sgatUnitSndObjects[77], &sgatUnitSndObjects[54], NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[58], NULL,
	NULL, NULL, &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[73], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[9], &sgatUnitSndObjects[42], &sgatUnitSndObjects[42],
	&sgatUnitSndObjects[42], &sgatUnitSndObjects[42], &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[37], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[75], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[97], &sgatUnitSndObjects[97], &sgatUnitSndObjects[97], &sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[100], &sgatUnitSndObjects[106], &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[73], &sgatUnitSndObjects[34], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], NULL, NULL, NULL,
	NULL, &sgatUnitSndObjects[67], &sgatUnitSndObjects[41], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[17], &sgatUnitSndObjects[17], &sgatUnitSndObjects[17],
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[31], &sgatUnitSndObjects[31],
	&sgatUnitSndObjects[31], &sgatUnitSndObjects[98], &sgatUnitSndObjects[61], &sgatUnitSndObjects[61],
	&sgatUnitSndObjects[71], NULL, &sgatUnitSndObjects[48], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[49], &sgatUnitSndObjects[24], &sgatUnitSndObjects[82], &sgatUnitSndObjects[65],
	NULL, &sgatUnitSndObjects[93], &sgatUnitSndObjects[99], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[81], &sgatUnitSndObjects[80], NULL, &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[62], &sgatUnitSndObjects[100], NULL, NULL,
	&sgatUnitSndObjects[93], &sgatUnitSndObjects[93], NULL, &sgatUnitSndObjects[93],
	&sgatUnitSndObjects[93], NULL, &sgatUnitSndObjects[82], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[36], &sgatUnitSndObjects[36], &sgatUnitSndObjects[36], &sgatUnitSndObjects[36],
	&sgatUnitSndObjects[36], &sgatUnitSndObjects[27], &sgatUnitSndObjects[104], &sgatUnitSndObjects[51],
	&sgatUnitSndObjects[17], NULL, &sgatUnitSndObjects[104], &sgatUnitSndObjects[17],
	&sgatUnitSndObjects[68], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[17], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[25], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[120], NULL, &sgatUnitSndObjects[118], &sgatUnitSndObjects[118],
	&sgatUnitSndObjects[117], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[111], &sgatUnitSndObjects[111], &sgatUnitSndObjects[106], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[104], &sgatUnitSndObjects[29], &sgatUnitSndObjects[117],
	&sgatUnitSndObjects[29], &sgatUnitSndObjects[29], &sgatUnitSndObjects[17], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[17],
	NULL, NULL, NULL, &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[101], NULL, NULL,
	&sgatUnitSndObjects[113], &sgatUnitSndObjects[107], NULL, &sgatUnitSndObjects[119],
	NULL, NULL, &sgatUnitSndObjects[102], &sgatUnitSndObjects[28],
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndObjects[12],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[10], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[108], &sgatUnitSndObjects[108],
	&sgatUnitSndObjects[108], &sgatUnitSndObjects[34], NULL, &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[104], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[120], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[26], &sgatUnitSndObjects[27], NULL, NULL,
	&sgatUnitSndObjects[112], &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[52], &sgatUnitSndObjects[52], &sgatUnitSndObjects[59], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], NULL,
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[59],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[115], &sgatUnitSndObjects[71], NULL, NULL,
	&sgatUnitSndObjects[71], &sgatUnitSndObjects[116], NULL, &sgatUnitSndObjects[109],
	&sgatUnitSndObjects[105], &sgatUnitSndObjects[105], &sgatUnitSndObjects[1], &sgatUnitSndObjects[1],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[17], &sgatUnitSndObjects[99], NULL,
	&sgatUnitSndObjects[116], NULL, NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[50], NULL, NULL, &sgatUnitSndObjects[110],
	&sgatUnitSndObjects[114], &sgatUnitSndObjects[100], &sgatUnitSndObjects[100], NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL,
};
static UNITSNDPLAYER sgatUnitSndPlayers[NUM_PLAYERCLASS] =
{
	2878, 2883, 2953, 2957, 2955, 2934, 2936, 2959, 2937, 2961, 2768,
	2902, 2907, 3031, 3035, 3033, 3012, 3014, 3037, 3015, 3039, 2816,
	2894, 2899, 3109, 3113, 3111, 3090, 3092, 3115, 3093, 3117, 2720,
	2886, 2891, 3187, 3191, 3189, 3168, 3170, 3193, 3171, 3195, 2768,
	2910, 2915, 3265, 3269, 3267, 3246, 3248, 3271, 3249, 3273, 2720,
	2918, 2923, 3343, 3347, 3345, 3324, 3326, 3349, 3327, 3351, 2720,
	2926, 2931, 3421, 3425, 3423, 3402, 3404, 3427, 3405, 3429, 2720,
};
static UNITSNDPLAYER *sgaptUnitSndPlayers[NUM_PLAYERCLASS] =
{
	&sgatUnitSndPlayers[0], &sgatUnitSndPlayers[4], &sgatUnitSndPlayers[2], &sgatUnitSndPlayers[3],
	&sgatUnitSndPlayers[1], &sgatUnitSndPlayers[6], &sgatUnitSndPlayers[5],
};
static UNITSNDLEVELSONG sgatUnitSndLevelSongs[14] =
{
	{ { 17 }, 2, 38 },
	{ { 34, 35, 36, 37 }, 6, 40 },
	{ { 8 }, 1, 41 },
	{ { 29, 30, 31 }, 6, 42 },
	{ { 26, 27 }, 3, 43 },
	{ { 20, 21, 22, 23, 24, 25 }, 5, 44 },
	{ { 38 }, 6, 46 },
	{ { 2, 3, 4, 5, 6, 7 }, 1, 47 },
	{ { 74 }, 12, 55 },
	{ { 58 }, 13, 56 },
	{ { 110 }, 31, 76 },
	{ { 120 }, 35, 78 },
	{ { 121 }, 34, 77 },
	{ { 132 }, 36, 79 },
};
static UNITSNDLEVELSONG *sgaptUnitSndLevelSongs[15] =
{
	&sgatUnitSndLevelSongs[0], &sgatUnitSndLevelSongs[1], &sgatUnitSndLevelSongs[2], &sgatUnitSndLevelSongs[3],
	&sgatUnitSndLevelSongs[4], &sgatUnitSndLevelSongs[5], &sgatUnitSndLevelSongs[6], &sgatUnitSndLevelSongs[7],
	&sgatUnitSndLevelSongs[8], &sgatUnitSndLevelSongs[9], &sgatUnitSndLevelSongs[10], &sgatUnitSndLevelSongs[11],
	&sgatUnitSndLevelSongs[12], &sgatUnitSndLevelSongs[13], NULL,
};
int sganLevelSongPlayed[1024] = {0};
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

#line 2810
static __inline DWORD UnitSndGetGfxClass(UNIT *ptUnit)
{
	DWORD eType = UnitGetType(ptUnit);
	int nClass = UnitGetClass(ptUnit);
	int nMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	return nClass;
}

#line 2822
static __inline DWORD UnitSndGetGfxType(UNIT *ptUnit)
{
	DWORD eType = UnitGetType(ptUnit);
	int nClass = UnitGetClass(ptUnit);
	int nMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	return eType;
}

#line 2834
static __inline DWORD UnitSndGetGfxMode(UNIT *ptUnit)
{
	DWORD eType = UnitGetType(ptUnit);
	int nClass = UnitGetClass(ptUnit);
	int nMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	return nMode;
}

static void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick);
static MONSOUNDSTXT *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit);
static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit);
static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken);
static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode);
static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit);
static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit);
static void __fastcall UnitSndRemoveMonsterSounds(UNIT *ptUnit);
static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode);
static void __fastcall UnitSndPlaySkillSounds(UNIT *ptUnit, DWORD dwMode);

void __fastcall UnitSndInit(void)
{
	int i;

	sgdwUnitSnd10145bec = 0;
	sgdwUnitSnd10145bf0 = 0;
	sgdwUnitSnd10145bf4 = 90;
	sgdwUnitSnd10145bf8 = 0;
	sgdwUnitSnd10145bfc = 0;
	for (i = 0; i < 1024; i++)
		sganLevelSongPlayed[i] = 0;
}

static __inline UNITSNDPLAYER *UnitSndPlayer(DWORD eUnitClass)
{
#line 2850
	D2ASSERT(eUnitClass < NUM_PLAYERCLASS);
	return sgaptUnitSndPlayers[eUnitClass];
}

DWORD __fastcall UnitSndGetHitClassSound(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;

#line 2908
	D2ASSERT(ptUnit);
	eHitClassBase = (dwHitClass & 15);
#line 2912
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	return sgatHitClassSounds[eHitClassBase].dwSound;
}

DWORD __fastcall UnitSndCalcHitClassLength(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;
	DWORD dwRate;

#line 2923
	D2ASSERT(ptUnit);
	eHitClassBase = (dwHitClass & 15);
#line 2927
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		dwRate = 1;
	return ((sgatHitClassSounds[eHitClassBase].nFrames << 8) + 128) / dwRate;
}

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2)
{
	DWORD eType;
	DWORD dwHigh;

#line 2946
	D2ASSERT(ptUnit);
	{
		eType = UnitSndGetGfxType(ptUnit);
		*pdwSound = 0;
		*pdwSound2 = 0;
		if (eType == UNIT_MONSTER && MonStats2TestFlag(MonStats2GetRec(UnitSndGetGfxClass(ptUnit)), MONSTATS2TXT_FLAG_critter))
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

DWORD __fastcall UnitSndGetHitClassGroup(UNIT *ptUnit, DWORD dwHitClass)
{
	DWORD dwSound;

#line 3080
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
	(void)D2SoundUtilListPush((D2SOUNDLISTNODE **)UnitSndList(ptUnit), (void *)hInst);
}

void __fastcall UnitSndRemoveInstance(UNIT *ptUnit, DWORD hInst)
{
	D2SoundUtilListRemove((D2SOUNDLISTNODE **)UnitSndList(ptUnit), (void *)hInst);
}

DWORD __fastcall UnitSndFindInstanceInGroup(UNIT *ptUnit, DWORD dwSound)
{
	int nFirst;
	int nCount;
	UNITSNDNODE *ptNode;
	int nSound;
	DWORD hInst;

#line 3143
	D2ASSERT(ptUnit);
	if (!SoundChanIsActive())
		return 0;
	nFirst = SoundHdrGetGroupFirst(dwSound);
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

#line 3171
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

static __inline DRLGTILE *UnitSndFindRoomTile(GAMEROOM *hRoom, int nX, int nY)
{
	GAMERECT atRect[2];
	int nTileX;
	int nTileY;
	DWORD dwCount;
	DRLGTILE *ptTiles;
	DRLGTILE *ptTile;
	DWORD i;

	DungeonRoomCopyRects(hRoom, atRect);
	nTileX = (nX - atRect[0].nX) / 5;
	nTileY = (nY - atRect[0].nY) / 5;
	ptTiles = (DRLGTILE *)DungeonRoomGetSecondTileArray(hRoom, &dwCount);
	for (i = 0; i < (DWORD)dwCount; i++)
	{
		ptTile = &ptTiles[i];
		if (ptTile->nX == nTileX && ptTile->nY == nTileY)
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
	GAMEROOM *hRoom;
	DRLGTILE *ptTile;
	int nTileKind;
	int k;

	ptEnviron = SoundHdrGetEnviron(SoundHdrGetPlayerSoundEnv());
	nKind = 1;
	if (ptEnviron && ptEnviron->nMaterial1 > 0 && ptEnviron->nMaterial1 < 7)
		nKind = ptEnviron->nMaterial1;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return 0;
	nTileKind = 0;
	ptTile = UnitSndFindRoomTile(hRoom, nX, nY);
	if (ptTile)
		nTileKind = UnitSndGetTileKind(ptTile);
	else
	{
		GAMEROOM **phNear;
		int nNear;
		DungeonRoomGetNear(hRoom, &phNear, &nNear);
		for (k = 0; k < nNear; k++)
		{
			ptTile = UnitSndFindRoomTile(phNear[k], nX, nY);
			if (ptTile)
			{
				nTileKind = UnitSndGetTileKind(ptTile);
				break;
			}
		}
	}
	return nTileKind ? nTileKind : nKind;
}

DWORD __fastcall UnitSndGetFootstepSound(UNIT *ptUnit, BOOL fRun)
{
	MONSOUNDSTXT *ptRecord = NULL;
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
		dwSound = ptRecord->Footstep;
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

static MONSOUNDSTXT *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit)
{
	int nClass;
	PTSUPERUNIQUESTXT ptSuper;
	int nSuper;
	struct MONSTATS *ptStats;

	if (ptUnit == NULL)
		return (MONSOUNDSTXT *)MonsterTblsGetMonSounds(0);
	nClass = UnitSndGetGfxClass(ptUnit);
	if (nClass >= sgptDataTables->nMonsterStats)
		return (MONSOUNDSTXT *)MonsterTblsGetMonSounds(0);
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		if (MonsterIsSuperUnique(ptUnit))
		{
			nSuper = (short)MonsterGetSuperUnique(ptUnit);
			ptSuper = (PTSUPERUNIQUESTXT)MonsterTblsGetSuperUnique(nSuper);
			if (ptSuper && ptSuper->MonSound > 0)
				return (MONSOUNDSTXT *)MonsterTblsGetMonSounds(ptSuper->MonSound);
		}
		if (MonsterIsUnique(ptUnit) || MonsterIsMinion(ptUnit))
		{
			ptStats = DataTblsGetMonStats(nClass);
			if (ptStats == NULL)
				return (MONSOUNDSTXT *)MonsterTblsGetMonSounds(0);
			if (ptStats->UMonSound > 0)
				return (MONSOUNDSTXT *)MonsterTblsGetMonSounds(ptStats->UMonSound);
		}
	}
	return (MONSOUNDSTXT *)MonsterTblsGetClassSounds((DWORD)nClass);
}

static __inline DWORD UnitSndLastStep(UNIT *ptUnit)
{
#line 3303
	D2ASSERT(ptUnit);
	return ptUnit->dwLastStepTick;
}

void __fastcall UnitSndUpdateFootsteps(UNIT *ptUnit)
{
	DWORD eType;
	DWORD dwMode;
	BOOL fSteps;
	int nClass;
	int nFrame;
	DWORD dwRate;
	DWORD dwFrames;
	DWORD dwSteps;
	int nFirst;
	DWORD dwSound2;
	DWORD dwChance;
	MONSOUNDSTXT *ptRecord;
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
		nClass = MonStatsCheckClass(UnitSndGetGfxClass(ptUnit));
		fSteps = FALSE;
		if (dwMode == 2 || dwMode == 15)
			fSteps = TRUE;
		if (nClass == 15 && dwMode == 1)
			fSteps = TRUE;
		else if (nClass == 110)
			fSteps = dwMode == 8;
		if (!fSteps)
			return;
	}
	nFrame = ptUnit->nAnimPos;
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
			nFirst = (ptRecord->FsOff << 8);
			dwSteps = ptRecord->FsCnt;
			dwSound2 = ptRecord->FootstepLayer;
			dwChance = ptRecord->FsPrb;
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
	nAt = ClientCalcCircularDistance(nFrame, nFirst, dwStep);
	nAfter = ClientCalcCircularDistance(nFrame + dwRate, nFirst, dwStep);
	nBefore = ClientCalcCircularDistance(nFrame - dwRate, nFirst, dwStep);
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
		SoundInstSetVolume(hInst, nVolume);
	}
	if (dwSound2 && SoundSongRollBelow(100) < dwChance)
		SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
	ptUnit->dwLastStepTick = dwTick;
}

void __fastcall UnitSndRemoveSkillSounds(UNIT *ptUnit)
{
	MONSOUNDSTXT *ptRecord;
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
		if (nGroup == ptRecord->Skill[0] || nGroup == ptRecord->Skill[1] || nGroup == ptRecord->Skill[2] || nGroup == ptRecord->Skill[3])
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}

static __inline BYTE UnitSndModeTaken(UNIT *ptUnit)
{
#line 3215
	D2ASSERT(ptUnit);
	return ptUnit->field_90;
}

static __inline DWORD UnitSndGetLastMode(UNIT *ptUnit)
{
#line 3237
	D2ASSERT(ptUnit);
	return ptUnit->field_94;
}

static __inline UNITSNDOBJECT *UnitSndObject(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 3698
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	return sgaptUnitSndObjects[eUnitClass];
}

static __inline void UnitSndPlayObjectSound(UNIT *ptUnit, DWORD dwSound)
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
		nFirst = SoundHdrGetGroupFirst(dwSound);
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
#line 3718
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
	if ((int)UnitGetProximityMetric(ptUnit, UnitGetPlayer()) < 20)
	{
		SoundInstCreateOrReuse(3671, ptUnit, 0, 0, 0);
		ptUnit->field_a0 = GameGetFrameNumber();
	}
}

static __inline BOOL UnitSndIsInTown(UNIT *ptUnit)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	return hRoom && DungeonRoomIsTown(hRoom);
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
	MONSOUNDSTXT *ptRecord;

	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return 0;
	return ptRecord->Neutral;
}

int __fastcall UnitSndGetBaseClass(UNIT *ptUnit);

void __fastcall UnitSndUpdateModeSounds(UNIT *ptUnit)
{
	int nMode;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;
	BOOL fAlways;
	MONSOUNDSTXT *ptRecord;
	DWORD dwTick;
	DWORD dwDelay;
	DWORD dwBase;
	BOOL fIdle;

	nMode = UnitSndGetGfxMode(ptUnit);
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
			int nPrev = UnitSndGetLastMode(ptUnit);
			ptObject = UnitSndObject(ptUnit, nMode);
			if (ptObject && !(ptObject == &sgatUnitSndObjects[106] && nPrev > nMode))
			{
				dwSound = ptObject->adwSound[nMode];
				if (dwSound)
					SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
			}
		}
		UnitSndSetModeTaken(ptUnit, TRUE);
		UnitSndSetLastMode(ptUnit, nMode);
	}
	else if (UnitSndGetGfxType(ptUnit) == UNIT_MONSTER)
	{
		dwBase = MonStatsCheckClass(UnitSndGetBaseClass(ptUnit));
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
		dwDelay = ptRecord->NeuTime;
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

static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit)
{
#line 3116
	D2ASSERT(ptUnit);
	return (UNITSNDNODE **)&ptUnit->field_98;
}

static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken)
{
#line 3226
	D2ASSERT(ptUnit);
	ptUnit->field_90 = (BYTE)fTaken;
}

static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode)
{
#line 3248
	D2ASSERT(ptUnit);
	ptUnit->field_94 = dwMode;
}

static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit)
{
#line 3259
	D2ASSERT(ptUnit);
	return ptUnit->field_9c;
}

static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit)
{
#line 3281
	D2ASSERT(ptUnit);
	return ptUnit->field_a0;
}

static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick)
{
#line 3292
	D2ASSERT(ptUnit);
	ptUnit->field_a0 = dwTick;
}

static __inline void UnitSndFadeAmbientSound(UNIT *ptUnit)
{
	MONSOUNDSTXT *ptOwn;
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
		nIdle = !ptOwn ? 0 : ptOwn->Neutral;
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
	MONSOUNDSTXT *ptRecord;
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
		dwHitClass = UnitGetStateByte(ptUnit);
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
	dwSound = dwMode == 4 ? ptRecord->Attack1 : ptRecord->Attack2;
	dwDelay = dwMode == 4 ? ptRecord->Att1Del : ptRecord->Att2Del;
	if (!fDelay)
		dwDelay = 0;
	if (dwMode == 4)
		dwChance = ptRecord->Att1Prb;
	else
		dwChance = ptRecord->Att2Prb;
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
		dwSound2 = ptRecord->Weapon1;
	else
		dwSound2 = ptRecord->Weapon2;
	if (dwMode == 4)
		dwDelay2 = ptRecord->Wea1Del;
	else
		dwDelay2 = ptRecord->Wea2Del;
	dwDelay2 = ((dwDelay2 << 8) + 128) / dwRate;
	if (dwMode == 4)
		dwVolume = ptRecord->Wea1Vol;
	else
		dwVolume = ptRecord->Wea2Vol;
	hInst = SoundInstCreateOrReuse(dwSound2, ptUnit, dwDelay2, 0, 0);
	if (hInst)
		SoundInstSetVolume(hInst, dwVolume);
}

void __fastcall UnitSndPlayModeSounds(UNIT *ptUnit, DWORD dwMode, BOOL fMode)
{
	DWORD eType;
	DWORD dwClass;
	MONSOUNDSTXT *ptRecord;
	int i;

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
	if (!ptRecord)
		return;
	for (i = 0; i < 3; i++)
	{
		if (dwMode == ((BYTE *)&ptRecord->CvtMo1)[i * 8] && (&ptRecord->CvtSk1)[i * 2] < 0)
			dwMode = ((BYTE *)&ptRecord->CvtTgt1)[i * 8];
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
	MONSOUNDSTXT *ptRecord;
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
		dwGroup = SoundHdrGetGroupFirst(SoundInstGetSound(hInst));
		if (dwGroup == ptRecord->Attack1 || dwGroup == ptRecord->Attack2 || dwGroup == ptRecord->HitSound || dwGroup == ptRecord->Neutral || dwGroup == ptRecord->Skill[0] || dwGroup == ptRecord->Skill[1] || dwGroup == ptRecord->Skill[2] || dwGroup == ptRecord->Skill[3] || dwGroup == ptRecord->Init || dwGroup == ptRecord->Taunt || dwGroup == ptRecord->Flee)
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}

static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode)
{
	DWORD dwHitClass;
	DWORD eType;
	DWORD dwSound;
	DWORD dwSound2;
	DWORD hInst;
	MONSOUNDSTXT *ptRecord;
	UNITSNDPLAYER *ptPlayer;
	DWORD dwDelay;
	DWORD dwModeSound;
	BOOL fSpeaking;

	eType = UnitSndGetGfxType(ptUnit);
	dwHitClass = ptUnit->dwHitClass;
	if (eType == UNIT_MONSTER && StatsGetState(ptUnit, 146))
		return;
	UnitSndGetHitSounds(ptUnit, dwHitClass, dwMode, &dwSound, &dwSound2);
	hInst = SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
	if (hInst && ptUnit == UnitGetPlayer())
		SoundInstSetVolume(hInst, 255);
	if (eType == UNIT_MONSTER && dwMode == 0)
	{
		UnitSndRemoveMonsterSounds(ptUnit);
		UnitSndPause(ptUnit, -1);
	}
	if (StatsGetState(ptUnit, 1))
		return;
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
					dwModeSound = ptRecord->HitSound;
					dwDelay = ptRecord->HitDelay;
				}
			}
			else
			{
				dwModeSound = ptRecord->DeathSound;
				dwDelay = ptRecord->DeaDelay;
			}
			if (!fSpeaking)
			{
				if (dwModeSound)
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
	MONSOUNDSTXT *ptRecord;
	DWORD dwTick;
	DWORD dwSound;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwTick = GameGetFrameNumber();
	if (dwMode == 8)
		dwSound = ptRecord->Skill[0];
	else if (dwMode == 9)
		dwSound = ptRecord->Skill[1];
	else if (dwMode == 10)
		dwSound = ptRecord->Skill[2];
	else if (dwMode == 11)
		dwSound = ptRecord->Skill[3];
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

	ptPlayer = UnitSndPlayer(UnitGetClass(ptUnit));
	if (!ptPlayer)
		return;
	nEvent = wEvent;
	dwSound = 0;
	ptAt = ptUnit;
	if (ptUnit == UnitGetPlayer() && UnitTestNoControlUnitOrDead())
		return;
	if (nEvent >= 25 && nEvent <= 32 && !SoundInstTestUnitSpeechPlaying(ptUnit))
		dwSound = ptPlayer->field_20 + 2 * (nEvent - 25);
	if (nEvent >= 33 && nEvent <= 83)
	{
		dwSong = ptPlayer->field_24 + nEvent - 33;
		if (nEvent == 35)
		{
			SoundSongScheduleQuest(4688, 0, 300, 1, dwSong, 250, 1);
			return;
		}
		if (nEvent == 34)
		{
			SoundSongScheduleQuest(4686, 475, 800, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 37)
		{
			SoundSongScheduleQuest(0, 0, 1500, 0, dwSong, 0, 0);
			return;
		}
		if (nEvent == 33)
		{
			SoundSongScheduleQuest(4685, 0, 475, 0, dwSong, 425, 1);
			return;
		}
		if (nEvent == 50)
		{
			SoundSongScheduleQuest(4693, 475, 1100, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 52)
		{
			SoundSongScheduleQuest(4694, 0, 425, 1, dwSong, 375, 1);
			return;
		}
		if (nEvent == 66)
		{
			SoundSongScheduleQuest(4692, 0, 425, 0, dwSong, 375, 1);
			return;
		}
		if (nEvent == 75)
		{
			SoundSongScheduleQuest(4695, 0, 475, 0, dwSong, 325, 1);
			return;
		}
		if (nEvent == 80)
		{
			SoundSongScheduleQuest(4698, 0, 500, 1, dwSong, 475, 1);
			return;
		}
		if (nEvent == 82)
		{
			SoundSongScheduleQuest(4697, 0, 550, 1, dwSong, 400, 1);
			return;
		}
		if (nEvent == 83)
		{
			SoundSongScheduleQuest(4696, 0, 525, 1, dwSong, 425, 1);
			return;
		}
		switch (nEvent)
		{
		case 38:
		case 40:
		case 41:
		case 42:
		case 43:
		case 44:
		case 46:
		case 47:
		case 55:
		case 56:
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
	case 19:
		dwSound = ptPlayer->field_08;
		fOnce = TRUE;
		break;
	case 21:
		dwSound = ptPlayer->field_0c;
		fOnce = TRUE;
		break;
	case 22:
		dwSound = ptPlayer->field_10;
		fOnce = TRUE;
		break;
	case 23:
		dwSound = ptPlayer->dwTradeSound;
		fOnce = TRUE;
		break;
	case 20:
		dwSound = ptPlayer->field_18;
		fOnce = TRUE;
		break;
	case 24:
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
	MONSOUNDSTXT *ptRecord;
	DWORD hInst;
	STATLIST *hList;
	int nSkill;
	PTSKILLSTXT ptSkill;

	ptUnit = UnitGetFromId(dwId, bType);
	if (!ptUnit)
		return;
	switch (wEvent)
	{
	case 90:
		SoundInstCreateOrReuse(4379, ptUnit, 0, 0, 0);
		return;
	case 10:
		hInst = SoundInstCreateOrReuse(2673, ptUnit, 0, 0, 0);
		SoundInstSetVolume(hInst, 120);
		return;
	case 93:
		SoundInstCreateOrReuse(2553, ptUnit, 0, 0, 0);
		return;
	case 12:
		hList = StatsFindListByState(ptUnit, 68);
		if (!hList)
			return;
		nSkill = StatsListGetValueA(hList, 350, 0);
		if (!SkillsFindByKeyAnyItem(ptUnit, nSkill))
			return;
		ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill || ptSkill->stsound <= 0)
			return;
		SoundInstCreateOrReuse(ptSkill->stsound, ptUnit, 0, 0, 0);
		return;
	case 84:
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
	case 85:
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
	case 86:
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
	case 87:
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
	case 15:
		if (UnitSndGetGfxClass(ptUnit) == 271)
			SoundInstCreateOrReuse(4290, ptUnit, 0, 0, 0);
		return;
	case 16:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		SoundInstCreateOrReuse(!ptRecord ? 0 : ptRecord->Taunt, ptUnit, 0, 0, 0);
		return;
	case 17:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		if (GameGetFrameNumber() - sgdwUnitSnd10145bf0 < 4)
			return;
		SoundInstCreateOrReuse(ptRecord->Flee, ptUnit, SoundSongRollBelow(3) + 6, 0, 0);
		ptUnit->field_9c = GameGetFrameNumber();
		sgdwUnitSnd10145bf0 = GameGetFrameNumber();
		return;
	case 18:
		SoundInstCreateOrReuse(NpcChooseSound(ptUnit, 1), UnitGetPlayer(), 0, 1, 0);
		return;
	case 13:
		SoundInstCreateOrReuse(2634, ptUnit, 0, 0, 0);
		return;
	case 14:
		SoundInstCreateOrReuse(2635, ptUnit, 0, 0, 0);
		return;
	case 92:
		SoundSongDelayQuestUnitSound(25, TRUE);
		return;
	case 91:
		SoundInstCreateOrReuse(8, UnitGetPlayer(), 0, 0, 0);
		return;
	}
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
		UnitSndPlayPlayerEvent(ptUnit, wEvent);
}

static __inline DWORD UnitSndPaused(UNIT *ptUnit)
{
#line 3325
	D2ASSERT(ptUnit);
	return ptUnit->dwSoundsPaused;
}

void __fastcall UnitSndPause(UNIT *ptUnit, int nCount)
{
	DWORD eType;
	MONSOUNDSTXT *ptRecord;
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
		SoundHdrChangeRefCount(ptRecord->Attack1, nCount);
		SoundHdrChangeRefCount(ptRecord->Attack2, nCount);
		SoundHdrChangeRefCount(ptRecord->HitSound, nCount);
		SoundHdrChangeRefCount(ptRecord->DeathSound, nCount);
		SoundHdrChangeRefCount(ptRecord->Flee, nCount);
		SoundHdrChangeRefCount(ptRecord->FootstepLayer, nCount);
	}
	else if (eType == UNIT_OBJECT)
	{
		eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 4627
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
	GAMEROOM *hRoom;
	int eLevelId;
	int nSong;
	UNITSNDLEVELSONG *ptSong;
	int i;
	DWORD dwLast;
	int fPlayed;
	BOOL fFound;

	ptPlayer = UnitGetPlayer();
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	eLevelId = DungeonRoomGetLevelId(hRoom);
	if (eLevelId >= sgptDataTables->nLevelData)
		return;
	if (eLevelId == (int)sgdwUnitSnd10145c00)
		return;
	fPlayed = sganLevelSongPlayed[eLevelId];
	sgdwUnitSnd10145c00 = eLevelId;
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

static __inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick)
{
#line 3270
	D2ASSERT(ptUnit);
	ptUnit->field_9c = dwTick;
}

void __fastcall UnitSndPlayCreateSound(UNIT *ptUnit)
{
	DWORD dwTick;
	MONSOUNDSTXT *ptRecord;
	DWORD dwSound;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
		return;
	dwTick = GameGetFrameNumber();
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwSound = ptRecord->Init;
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

int __fastcall UnitSndGetBaseClass(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonStatsGetBaseClass(ptUnit->dwClassId);
	return -1;
}

/* The statement logic of RoomFindAt follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef MATCH_FINDROOMLOCAL_H
#define MATCH_FINDROOMLOCAL_H

template <class T> __inline T *__fastcall RoomFindAt(T *hRoom, int nX, int nY)
{
	GAMEROOM **phNear;
	int nNear;
	DWORD i;
	int nRight;
	int nBottom;
	GAMEROOM *hNear;

	if (hRoom == NULL)
		return NULL;
	nRight = hRoom->tRect.nX + hRoom->tRect.nWidth;
	nBottom = hRoom->tRect.nY + hRoom->tRect.nHeight;
	if (nX >= hRoom->tRect.nX && nX < nRight && nY >= hRoom->tRect.nY && nY < nBottom)
		return hRoom;
	phNear = NULL;
	nNear = 0;
	DungeonRoomGetNear(hRoom, &phNear, &nNear);
	for (i = 0; i < nNear; i++)
	{
		if (phNear[i] != NULL)
		{
			if (nX >= phNear[i]->tRect.nX && nX < phNear[i]->tRect.nX + phNear[i]->tRect.nWidth && nY >= phNear[i]->tRect.nY && nY < phNear[i]->tRect.nY + phNear[i]->tRect.nHeight)
			{
				hNear = phNear[i];
				return hNear;
			}
		}
	}
	return NULL;
}

#endif

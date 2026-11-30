#include "D2Client.h"

void * __fastcall MemAllocPages(DWORD dwSize)
{
	return VirtualAlloc(NULL, dwSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
}

BOOL __fastcall MemFreePages(void *pMemory)
{
	return VirtualFree(pMemory, 0, MEM_RELEASE);
}

void __fastcall MemCopyRows(BYTE *pbDst, const BYTE *pbSrc, int nDstPitch, int nSrcPitch, DWORD nRows,
	DWORD dwWidth)
{
	int nSrcSkip;

	nSrcSkip = nSrcPitch - dwWidth;
	nSrcPitch = nDstPitch - dwWidth;
	__asm
	{
		mov edi, pbDst
		mov esi, pbSrc
		mov ebx, nRows
	copy_row:
		mov edx, dwWidth
		mov ecx, edx
		and edx, 3
		je copy_dwords
		cmp edx, 1
		je copy_one
		cmp edx, 2
		je copy_two
		mov al, [esi]
		mov [edi], al
		mov al, [esi + 1]
		mov [edi + 1], al
		mov al, [esi + 2]
		mov [edi + 2], al
		add edi, 3
		add esi, 3
		jmp copy_dwords
	copy_two:
		mov al, [esi]
		mov [edi], al
		mov al, [esi + 1]
		mov [edi + 1], al
		add edi, 2
		add esi, 2
		jmp copy_dwords
	copy_one:
		mov al, [esi]
		mov [edi], al
		inc edi
		inc esi
	copy_dwords:
		shr ecx, 2
		rep movsd
		add esi, nSrcSkip
		add edi, nSrcPitch
		dec ebx
		jne copy_row
	}
}

BOOL __fastcall MemCompareBytes(const BYTE *pbFirst, const BYTE *pbSecond, DWORD dwSize)
{
	{
		__asm mov edi, pbFirst
	}
	__asm
	{
		mov esi, pbSecond
		mov edx, dwSize
		mov ecx, edx
		and edx, 3
		je cmp_dwords
		cmp edx, 1
		je cmp_one
		cmp edx, 2
		je cmp_two
		mov al, [esi]
		mov bl, [edi]
		cmp al, bl
		jne cmp_differ
		mov al, [esi + 1]
		mov bl, [edi + 1]
		cmp al, bl
		jne cmp_differ
		mov al, [esi + 2]
		mov bl, [edi + 2]
		cmp al, bl
		jne cmp_differ
		add edi, 3
		add esi, 3
		jmp cmp_dwords
	cmp_two:
		mov al, [esi]
		mov bl, [edi]
		cmp al, bl
		jne cmp_differ
		mov al, [esi + 1]
		mov bl, [edi + 1]
		cmp al, bl
		jne cmp_differ
		add edi, 2
		add esi, 2
		jmp cmp_dwords
	cmp_one:
		mov al, [esi]
		mov bl, [edi]
		cmp al, bl
		jne cmp_differ
		inc edi
		inc esi
	cmp_dwords:
		shr ecx, 2
		repe cmpsd
		jne cmp_differ
		push 1
		pop eax
		jmp cmp_done
	cmp_differ:
		xor eax, eax
	cmp_done:
	}
}

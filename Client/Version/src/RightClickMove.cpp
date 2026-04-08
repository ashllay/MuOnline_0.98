#include "stdafx.h"
#include "RightClickMove.h"
#include "ItemManager.h"
#include "ItemStack.h"

CRightClickMove gRightClickMove;

CRightClickMove::CRightClickMove(){}

CRightClickMove::~CRightClickMove(){}

void CRightClickMove::Init()
{
	SetCompleteHook(0xE9, 0x004EC0D0, &gItemManager.GetInterfaceEmptySlot);//ok

	MemorySet(0x004EBD24, 0x90, 4);//ok //from Inventory to Interface

	MemorySet(0x004EBD71, 0x90, 4);//ok //from Interface to Inventory

	SetCompleteHook(0xE8, 0x004EBD44, this->MoveItemToInterface);//ok

	SetCompleteHook(0xE9, 0x004EBD51, &this->CheckEquipItem);//ok

	SetCompleteHook(0xE9, 0x004E748F, &this->CheckRighClickToPickItem);//ok

	SetCompleteHook(0xE9, 0x004E7566, &this->CheckUnequipItem);//ok
}

bool CRightClickMove::MoveItemToInterface(int MousePosX, int MousePosY, DWORD InterfaceOffset, int InterfaceWidth, int InterfaceHeight)
{
	((unsigned int(__thiscall*)(DWORD a1, DWORD a2)) 0x0042C740)(0x055E6508, 0x07C708C3);//ok

	int trade_var = TradeOpened;

	((unsigned int(__thiscall*)(DWORD a1, DWORD a2)) 0x00404040)(0x055E6508, 0x07C708C3);//ok

	if (trade_var) // Trade
	{
		return gItemManager.GetInterfaceEmptySlot(*(DWORD*)0x07C6BA18 + 0xF, *(DWORD*)0x07C6BA14 + 0x10E, OffsetTradeItems, 8, 4);//ok sizes good
	}
	else if (ChaosMixOpened && MixState != 1) // Chaos Mix
	{
		return gItemManager.GetInterfaceEmptySlot(*(DWORD*)0x07C70870 + 0xF, *(DWORD*)0x07C70874 + 0x6E, OffsetMixItems, 8, 4);//ok sizes good
	}
	else if (WarehouseOpened) // Warehouse
	{
		return gItemManager.GetInterfaceEmptySlot(*(DWORD*)0x07C70870 + 0xF, *(DWORD*)0x07C70874 + 0x32, OffsetWarehouseItems, 8, 15);//ok sizes good
	}

	return false;
}

_declspec(naked) void CRightClickMove::CheckEquipItem()
{
	static DWORD ItemMovedToInterface = 0x004EBD5E;//ok
	static DWORD ItemNotMoved = 0x004EBE02;//ok
	static ITEM_ATTRIBUTE* ItemInfo;
	static BYTE ItemSlot;
	static int target;

	_asm
	{
		Mov Al, Byte Ptr Ds : [0x0816AABB] ;//ok
		Test Al, Al;
		Jz Continue;
		Jmp[ItemMovedToInterface];
	Continue:
		Pushad;
	}

	if (pPickedItem)
	{
		if (pPickedItem->Part != 0xFF)
		{
			ItemSlot = pPickedItem->x + pPickedItem->y * 8 + INVENTORY_WEAR_SIZE;//size good

			target = gItemManager.GetTargetSlotEquiped(pPickedItem, pPickedItem->Part);

			if (target != -1)
			{
				SetDword(0x07C6C2A0, ItemSlot);//ok // iSrcIndex

				((void(_cdecl*)(int SrcIndex, DWORD Interface, int MaxY))0x004CCE00)(ItemSlot, OffsetInventoryItems, 8);//size good // DeleteItemSlot

				SetDword(0x07C7092C, 0);//ok

				SendRequestEquipmentItem(0, ItemSlot, 0, target);

				PlayBuffer(29, NULL, FALSE);

				_asm
				{
					Popad;
					Jmp[ItemNotMoved];
				}
			}
		}
	}

	gItemStack.CheckItemStackClicked(pPickedItem);

	memset(pPickedItem, 0, sizeof(ITEM));

	_asm
	{
		Popad;
		Jmp[ItemNotMoved];
	}
}

_declspec(naked) void CRightClickMove::CheckRighClickToPickItem()
{
	static DWORD JmpOnOk = 0x004E74A3;//ok
	static DWORD JmpOnNot = 0x004E7BF1;//ok

	_asm
	{
		Pushad;
	}

	SetByte(0x07C70930, 1);//ok

	if (!MouseLButtonPush && MouseRButtonPush)
	{
		goto Exit;
	}

	if (MouseLButtonPush && !MouseRButtonPush)
	{
		goto Exit;
	}

	_asm
	{
		Popad;
		Jmp[JmpOnNot];
	}

Exit:

	_asm
	{
		Popad;
		Jmp[JmpOnOk];
	}
}

_declspec(naked) void CRightClickMove::CheckUnequipItem()
{
	static DWORD jmpOnOk = 0x004E756F;//ok
	static DWORD jmpOnNot = 0x004E7C20;//ok
	static DWORD itemSlot;
	static int target = -1;
	static ITEM_ATTRIBUTE* ItemInfo;

	_asm
	{
		Pushad;
		Mov itemSlot, Ebx;
	}

	if (pPickedItem && MouseRButtonPush)
	{
		MouseRButtonPush = false;

		ItemInfo = (ITEM_ATTRIBUTE*)(ItemAttribute + pPickedItem->Type * sizeof(ITEM_ATTRIBUTE));

		target = gItemManager.GetInventoryEmptySlot(ItemInfo->Width, ItemInfo->Height);

		SendRequestEquipmentItem(0, itemSlot, 0, target);
	}

	_asm
	{
		Popad;
		Cmp Ebx, 8;
		Jnz Exit;
		Jmp[jmpOnOk];
	Exit:
		Jmp[jmpOnNot];
	}
}
#include "stdafx.h"
#include "WeaponView.h"
#include "LoadModels.h"

CWeaponView gWeaponView;

CWeaponView::CWeaponView()
{
	this->SecondWeaponFixVal = 1;

	this->DeleteWings = GetPrivateProfileInt("Antilag", "DeleteWings", 0, ".\\Config.ini");
}

CWeaponView::~CWeaponView()
{
	char Text[10] = { 0 };

	wsprintf(Text, "%d", this->DeleteWings);
	WritePrivateProfileString("Antilag", "DeleteWings", Text, ".\\Config.ini");
}

void CWeaponView::Init()
{
	SetCompleteHook(0xE9, 0x00463636, &this->CheckRenderBackItem);//ok?

	SetCompleteHook(0xE9, 0x0046083E, &this->SecondWeaponViewFix);//ok
}

_declspec(naked) void CWeaponView::CheckRenderBackItem()
{
	static DWORD jmpBack = 0x004639E0;//ok
	static DWORD bind = 0;

	_asm
	{
		Pushad;
		Push Ebp;
		Push Edi;
		Lea Ecx, gWeaponView;
		Call[CWeaponView::RenderCharacterBackItem];
		Mov bind, Eax;
		Popad;
		Mov Ecx, bind;
		Mov[Esp + 0x18], Ecx;
		Jmp[jmpBack];
	}
}

BOOL CWeaponView::RenderCharacterBackItem(DWORD c, DWORD o)
{
	// Is there an item stuck to your back?
	BOOL bBindBack = FALSE;

	// General conditions for items to be attached to the back
	// Safety zone, certain actions such as greeting, if you are in an Atlas or Kalima map and you are swimming, an item will stick to your back.
	if (*(BYTE*)(c + 0x3A6))//Was 0x34E // c->SafeZone
	{
		bBindBack = TRUE;
	}
	// size 0x105 seems to be the same, need to check 93 and 124 maybe?
	if (*(BYTE*)(o + 0x105) >= 93u && *(BYTE*)(o + 0x105) <= 124u) // o->CurrentAction >= PLAYER_GREETING1 && o->CurrentAction <= PLAYER_SALUTE1
	{
		bBindBack = TRUE;
	}

	if (World == MAP_ATLANS && (*(BYTE*)(o + 0x105) == 21 || *(BYTE*)(o + 0x105) == 29)) // World == WD_7ATLANSE && (o->CurrentAction == PLAYER_WALK_SWIM || o->CurrentAction == PLAYER_RUN_SWIM)
	{
		bBindBack = TRUE;
	}

	// Conditions for items not being attached to the back in a specific map
	// Chaos Castle, Blood Castle
	if (World >= MAP_BLOOD_CASTLE1 && World <= MAP_BLOOD_CASTLE6) // InBloodCastle() == true
	{
		bBindBack = FALSE;
	}

	// If the player
	if (*(WORD*)(o + 2) == 391)//was 390 // o->Type == MODEL_PLAYER
	{
		bool bBack = false; // Does it stick to the back?

		// Only two hands are tested
		for (int i = 0; i < 2; ++i)
		{
			int iType = *(short*)(c + (32 * i) + 0x2A0);//was 24 and 0x270

			int iLevel = *(BYTE*)(c + (32 * i) + 0x2A2);//was 24 and 0x272

			int iOption1 = *(BYTE*)(c + (32 * i) + 0x273);//was 24 and 0x273

			if (iType < 0)
			{
				continue;
			}

			// Skeleton NPC in Laurencia
			if (*(BYTE*)(o + 0x84) == 4 && World == MAP_LORENCIA && (*(DWORD*)(o + 4) >= 206 && *(DWORD*)(o + 4) <= 208)) //seems to be the same // o->Kind == KIND_NPC && World == WD_0LORENCIA && (o->SubType >= MODEL_SKELETON1 && o->SubType <= MODEL_SKELETON3)
			{
				// To be rendered only once
				if (i == 0)
				{
					bBack = true;

					iType = GET_ITEM_MODEL(4, 9);

					iLevel = 8;
				}
			}

			// Is this an item type that attaches to the back?
			if (IsBackItem(iType))
			{
				bBack = true;
			}

			// If it is an arrow, it will stick.
			if (iType == GET_ITEM_MODEL(4, 7) || iType == GET_ITEM_MODEL(4, 15))
			{
				bBack = true;
			}
			else
			{
				// If it is not an arrow and does not attach to the back, it will not attach to the back.
				if (bBindBack == FALSE)
				{
					bBack = false;
				}
			}

			// If it is attached to the back and there is an item
			if (bBack && iType != -1)
			{
				float fAnimationFrameBackUp = *(float*)(c + 0x2E8);//was 0x2A8 // w->AnimationFrame;

				// link number
				*(BYTE*)(c + 0x2E4) = 47;//was 0x2A4 // w->LinkBone = 47;

				// set animation speed //seemsto be the same
				if (*(BYTE*)(o + 0x105) == 30 || *(BYTE*)(o + 0x105) == 31) // o->CurrentAction == PLAYER_FLY || o->CurrentAction == PLAYER_FLY_CROSSBOW
				{
					*(float*)(c + 0x2F0) = 1.0f;//was 0x2B0 // w->PlaySpeed = 1.0f;
				}
				else
				{
					*(float*)(c + 0x2F0) = 0.25f;//was 0x2B0 // w->PlaySpeed = 0.25f;
				}

				if (i == 0) // If it is a right-handed weapon
				{
					this->SecondWeaponFixVal = 0;
				}
				else
				{
					this->SecondWeaponFixVal = 1;
				}

				RenderLinkObject(0.0f, 0.0f, 15.0f, c, (c + 0x2E0), iType, iLevel, iOption1, true, true, 0);//was 0x2A0

				*(float*)(c + 0x2E8) = fAnimationFrameBackUp;//was 0x2A8
			}
		}

		// The absolute weapon obtained from Blood Castle is displayed on the back.
		if ((World >= MAP_BLOOD_CASTLE1 && World <= MAP_BLOOD_CASTLE6) && *(BYTE*)(c + 0x2E8) != 0) // InBloodCastle() == true && c->EtcPart != 0
		{
			int iType = 0;

			int iLevel = 0;

			int iOption1 = 0;

			*(BYTE*)(c + 0x2E4) = 47;//was 0x2A4 // w->LinkBone = 47;

			if (*(BYTE*)(o + 0x105) == 30 || *(BYTE*)(o + 0x105) == 31) // o->CurrentAction == PLAYER_FLY || o->CurrentAction == PLAYER_FLY_CROSSBOW
			{
				*(float*)(c + 0x2F0) = 1.0f;//was 0x2B0 // w->PlaySpeed = 1.0f;
			}
			else
			{
				*(float*)(c + 0x2F0) = 0.25f;//was 0x2B0 // w->PlaySpeed = 0.25f;
			}

			switch (*(BYTE*)(c + 0x340))//was 0x2E8 // c->EtcPart
			{
				case 1:
				{
					iType = GET_ITEM_MODEL(5, 10);

					break;
				}

				case 2:
				{
					iType = GET_ITEM_MODEL(0, 19);

					break;
				}

				case 3:
				{
					iType = GET_ITEM_MODEL(4, 18);

					break;
				}
			}

			RenderLinkObject(0.0f, 0.0f, 15.0f, c, (c + 0x2E0), iType, iLevel, iOption1, true, true, 0);//was 0x2A0
		}

		if (*(short*)(c + 0x2E0) != -1)//was 0x2A0 // c->Wing->Type
		{
			*(BYTE*)(c + 0x2E4) = 47;//was 0x2A4 // w->LinkBone = 47;

			if (*(BYTE*)(o + 0x105) == 30 || *(BYTE*)(o + 0x105) == 31) // o->CurrentAction == PLAYER_FLY || o->CurrentAction == PLAYER_FLY_CROSSBOW
			{
				*(float*)(c + 0x2F0) = 1.0f;//was 0x2B0 // w->PlaySpeed = 1.0f;
			}
			else
			{
				*(float*)(c + 0x2F0) = 0.25f;//was 0x2B0 // w->PlaySpeed = 0.25f;
			}

			if (!this->DeleteWings)
			{
				//RenderLinkObject(0.0f, 0.0f, 15.0f, c, (c + 672), *(short*)(c + 0x2A0), *(BYTE*)(c + 0x2A2), *(BYTE*)(c + 0x2A3), false, true, 0);
				RenderLinkObject(0.0f, 0.0f, 15.0f, c, (c + 736), *(short*)(c + 0x2E2), *(BYTE*)(c + 0x2E2), *(BYTE*)(c + 0x2E3), false, true, 0);//ok
			}
		}

		if (*(short*)(c + 0x300) == GET_ITEM_MODEL(13, 1))//was 0x2B8 // c->Helper.Type == MODEL_HELPER + 1
		{
			*(BYTE*)(c + 0x304) = 34;//was 0x2BC // w->LinkBone = 34;

			*(float*)(c + 0x310) = 0.5f;//was 0x2C8 // w->PlaySpeed = 0.5f;

			//RenderLinkObject(20.0f, 0.0f, 0.0f, c, (c + 696), GET_ITEM_MODEL(13, 1), *(BYTE*)(c + 0x2BA), *(BYTE*)(c + 0x2BB), false, true, 0);
			RenderLinkObject(20.0f, 0.0f, 0.0f, c, (c + 768), GET_ITEM_MODEL(13, 1), *(BYTE*)(c + 0x302), *(BYTE*)(c + 0x300), false, true, 0);//ok

			vec3_t vRelativePos, vPos, vLight;

			Vector(20.0f, 0.0f, 15.0f, vRelativePos);

			Vector(0.0f, 0.0f, 0.0f, vPos);

			//TransformPosition((gLoadModels.GetModels() + (0xBC * *(short*)(o + 2))),&*(float*)(*(DWORD*)(o + 0x114) + (0x30 * *(BYTE*)(c + 0x2BC))),vRelativePos,vPos,true);
			TransformPosition
			(
				(gLoadModels.GetModels() + (0xBC * *(short*)(o + 2))), 
				&*(float*)(*(DWORD*)(o + 0x114) + (0x30 * *(BYTE*)(c + 0x04))), 
				vRelativePos, 
				vPos, 
				true
			);

			// sprite
			float fLuminosity = (float)(rand() % 30 + 70) * 0.01f;

			Vector(fLuminosity * 0.5f, fLuminosity * 0.0f, fLuminosity * 0.0f, vLight);

			CreateSprite(1150, vPos, 1.5f, vLight, o, 0.0f, 0);
		}
	}

	return bBindBack;
}

bool CWeaponView::IsBackItem(int iType)
{
	if (iType >= GET_ITEM_MODEL(0, 0) && iType < GET_ITEM_MODEL(1, 0)) // Swords
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(1, 0) && iType < GET_ITEM_MODEL(2, 0)) // Axes
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(2, 0) && iType < GET_ITEM_MODEL(3, 0)) // Maces
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(3, 0) && iType < GET_ITEM_MODEL(4, 0)) // Spears
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(4, 0) && iType < GET_ITEM_MODEL(5, 0)) // Bows, Crossbows, Arrows & Bolts
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(5, 0) && iType < GET_ITEM_MODEL(6, 0)) // Staffs
	{
		return true;
	}

	if (iType >= GET_ITEM_MODEL(6, 0) && iType < GET_ITEM_MODEL(7, 0)) // Shields
	{
		return true;
	}

	return false;
}

_declspec(naked) void CWeaponView::SecondWeaponViewFix()
{
	static DWORD jmpBack = 0x00460882;//ok
	static DWORD AngleMatrix = 0x005119B0;//ok

	_asm
	{
		Pushad;
		Cmp Ebx, GET_ITEM_MODEL(6, 0);
		Jl RotateWeaponCheck;
		Cmp Ebx, GET_ITEM_MODEL(7, 0);
		Jge RotateWeaponCheck;
		Cmp Ebx, GET_ITEM_MODEL(6, 6); // Skull Shield
		Jnz NextShield1;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC20C0000; // matrix[0][3] //need to check sizes?
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x41200000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0; // matrix[2][3]
		Jmp End;
	NextShield1:
		Cmp Ebx, GET_ITEM_MODEL(6, 13); // Dragon Shield
		Jnz NextShield2;
		Mov Dword Ptr Ss : [Esp + 0x28 + 0x20] , 0x41F00000; // Angle[0]
		Mov Dword Ptr Ss : [Esp + 0x2C + 0x20] , 0xC1200000; // Angle[1]
		Mov Dword Ptr Ss : [Esp + 0x30 + 0x20] , 0x43070000; // Angle[2]
		Lea Edx, Dword Ptr Ss : [Esp + 0x58 + 0x20] ;
		Lea Eax, Dword Ptr Ss : [Esp + 0x28 + 0x20] ;
		Push Edx;
		Push Eax;
		Call[AngleMatrix];
		Add Esp, 0x8;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC1200000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x41200000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0; // matrix[2][3]
		Jmp End;
	NextShield2:
		Cmp Ebx, GET_ITEM_MODEL(6, 16); // Elemental Shield
		Jnz NextShield3;
		Mov Dword Ptr Ss : [Esp + 0x28 + 0x20] , 0x41F00000; // Angle[0]
		Mov Dword Ptr Ss : [Esp + 0x2C + 0x20] , 0; // Angle[1]
		Mov Dword Ptr Ss : [Esp + 0x30 + 0x20] , 0x42B40000; // Angle[2]
		Lea Edx, Dword Ptr Ss : [Esp + 0x58 + 0x20] ;
		Lea Eax, Dword Ptr Ss : [Esp + 0x28 + 0x20] ;
		Push Edx;
		Push Eax;
		Call[AngleMatrix];
		Add Esp, 0x8;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC1A00000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0xC1A00000; // matrix[2][3]
		Jmp End;
	NextShield3:
		Cmp Ebx, GET_ITEM_MODEL(6, 15); // Grand Soul Shield
		Je NextShield4;
		Cmp Ebx, GET_ITEM_MODEL(6, 14); // Legendary Shield
		Je NextShield4;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC1200000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x41200000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0; // matrix[2][3]
		Jmp End;
	NextShield4:
		Mov Dword Ptr Ss : [Esp + 0x28 + 0x20] , 0x42480000; // Angle[0]
		Mov Dword Ptr Ss : [Esp + 0x2C + 0x20] , 0; // Angle[1]
		Mov Dword Ptr Ss : [Esp + 0x30 + 0x20] , 0x42B40000; // Angle[2]
		Lea Edx, Dword Ptr Ss : [Esp + 0x58 + 0x20] ;
		Lea Eax, Dword Ptr Ss : [Esp + 0x28 + 0x20] ;
		Push Edx;
		Push Eax;
		Call[AngleMatrix];
		Add Esp, 0x8;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC1E00000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x41200000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0xC1C80000; // matrix[2][3]
		Jmp End;
	RotateWeaponCheck:
		Cmp gWeaponView.SecondWeaponFixVal, 0;
		Je RotateDefault;
		Mov Dword Ptr Ss : [Esp + 0x28 + 0x20] , 0xC2DC0000; // Angle[0]
		Mov Dword Ptr Ss : [Esp + 0x2C + 0x20] , 0x43340000; // Angle[1]
		Mov Dword Ptr Ss : [Esp + 0x30 + 0x20] , 0x42B40000; // Angle[2]
		Lea Edx, Dword Ptr Ss : [Esp + 0x58 + 0x20] ;
		Lea Eax, Dword Ptr Ss : [Esp + 0x28 + 0x20] ;
		Push Edx;
		Push Eax;
		Call[AngleMatrix];
		Add Esp, 0x8;
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0x41A00000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x41700000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0x42200000; // matrix[2][3]
		Jmp End;
	RotateDefault:
		Mov Dword Ptr Ss : [Esp + 0x64 + 0x20] , 0xC1A00000; // matrix[0][3]
		Mov Dword Ptr Ss : [Esp + 0x74 + 0x20] , 0x40A00000; // matrix[1][3]
		Mov Dword Ptr Ss : [Esp + 0x84 + 0x20] , 0x42200000; // matrix[2][3]
	End:
		Popad;
		Jmp[jmpBack];
	}
}
#include "stdafx.h"
#include "MapManager.h"

CMapManager gMapManager;

CMapManager::CMapManager()
{
	for (int n = 0; n < MAX_MAPS; n++)
	{
		this->m_MapManager[n].MapNumber = -1;
	}

	//this->Init();
}

CMapManager::~CMapManager(){}

void CMapManager::Init(MAP_MANAGER_INFO* info)
{
	for (int i = 0; i < MAX_MAPS; i++)
	{
		this->SetInfo(info[i]);
	}
}

void CMapManager::Initialize()
{
	this->Init();
}

void CMapManager::SetInfo(MAP_MANAGER_INFO info)
{
	if (!MAP_RANGE(info.MapNumber))
	{
		return;
	}

	this->m_MapManager[info.MapNumber] = info;
}

void CMapManager::Init()
{
	SetCompleteHook(0xE9, 0x00506580, &this->GetMapName);//ok

	SetCompleteHook(0xE9, 0x005068AF, &this->GetPartyMapName);//ok

	SetCompleteHook(0xE9, 0x0053FCD6, &this->LoadMapMusic);//ok

	SetCompleteHook(0xE9, 0x0044E3CB, &this->SwimAnimationStart);//ok

	SetCompleteHook(0xE9, 0x0044D962, &this->SwimAnimationStop);//ok

	SetCompleteHook(0xE9, 0x0045CB8D, &this->SwimSoundPlay);//ok

	SetCompleteHook(0xE9, 0x00463654, &this->SwimBackItemRender);//ok
}

/*=================================================================
			FUNCIONES
==================================================================*/

BYTE CMapManager::GetMiniMap(int map)
{
	if (!MAP_RANGE(map))
	{
		return 0;
	}

	return this->m_MapManager[map].MiniMap;
}

bool CMapManager::GetMapMovement(int map)
{
	if (!MAP_RANGE(map))
	{
		return false;
	}

	return this->m_MapManager[map].MapMovement;
}

char* CMapManager::GetMapName(int MapNumber)
{
	if (MAP_RANGE(MapNumber))
	{
		if (gMapManager.m_MapManager[MapNumber].MapNumber != -1)
		{
			return gMapManager.m_MapManager[MapNumber].MapName;
		}
		else if (MapNumber == 10)
		{
			return GlobalText[55];
		}
		else if (MapNumber >= 11 && MapNumber <= 16)
		{
			return GlobalText[56];
		}
		else if (MapNumber < 17)
		{
			return GlobalText[MapNumber + 30];
		}

		return GlobalText[MapNumber + 40];
	}
	
	return "";
}

__declspec(naked) void CMapManager::GetPartyMapName()
{
	static DWORD jmpBack = 0x005068ED;//ok

	_asm
	{
		Push Eax;
		Lea Ecx, gMapManager;
		Call[CMapManager::GetMapName];
		Add Esp, 4;
		Jmp[jmpBack];
	}
}

__declspec(naked) void CMapManager::LoadMapMusic()
{
	static DWORD jmpBack = 0x0054043F;//ok

	if (MAP_RANGE(World))
	{
		if (gMapManager.m_MapManager[World].MapNumber != -1)
		{
			PlayMp3(gMapManager.m_MapManager[World].SongName, FALSE);
		}
	}

	_asm
	{
		Jmp jmpBack;
	}
}

__declspec(naked) void CMapManager::SwimAnimationStart()
{
	static DWORD Jmp_Back = 0x0044E3E7;//ok
	static DWORD Jmp_True = 0x0044E3D0;//ok

	_asm
	{
		Pushad;
	}

	if (MAP_RANGE(World))
	{
		if (gMapManager.m_MapManager[World].MapNumber != -1)
		{
			if (gMapManager.m_MapManager[World].SwimableMap)
			{
				goto JUMP_OK;
			}
		}
	}

	_asm
	{
		Popad;
		Jmp Jmp_Back;
	}

JUMP_OK:

	_asm
	{
		Popad;
		Jmp Jmp_True;
	}
}

__declspec(naked) void CMapManager::SwimAnimationStop()
{
	static DWORD Jmp_Back = 0x0044D973;//ok
	static DWORD Jmp_True = 0x0044D967;//ok

	_asm
	{
		Pushad;
	}

	if (MAP_RANGE(World))
	{
		if (gMapManager.m_MapManager[World].MapNumber != -1)
		{
			if (gMapManager.m_MapManager[World].SwimableMap)
			{
				goto JUMP_OK;
			}
		}
	}

	_asm
	{
		Popad;
		Jmp Jmp_Back;
	}

JUMP_OK:

	_asm
	{
		Popad;
		Jmp Jmp_True;
	}
}

__declspec(naked) void CMapManager::SwimSoundPlay()
{
	static DWORD Jmp_Back = 0x0045CBAB;//ok
	static DWORD Jmp_True = 0x0045CB92;//ok

	_asm
	{
		Pushad;
	}

	if (MAP_RANGE(World))
	{
		if (gMapManager.m_MapManager[World].MapNumber != -1)
		{
			if (gMapManager.m_MapManager[World].SwimableMap)
			{
				goto JUMP_OK;
			}
		}
	}

	_asm
	{
		Popad;
		Jmp Jmp_Back;
	}

JUMP_OK:

	_asm
	{
		Popad;
		Jmp Jmp_True;
	}
}

__declspec(naked) void CMapManager::SwimBackItemRender()
{
	static DWORD Jmp_Back = 0x0046366A;//ok
	static DWORD Jmp_True = 0x00463659;//ok

	_asm
	{
		Pushad;
	}

	if (MAP_RANGE(World))
	{
		if (gMapManager.m_MapManager[World].MapNumber != -1)
		{
			if (gMapManager.m_MapManager[World].SwimableMap)
			{
				goto JUMP_OK;
			}
		}
	}

	_asm
	{
		Popad;
		Jmp Jmp_Back;
	}

JUMP_OK:

	_asm
	{
		Popad;
		Jmp Jmp_True;
	}
}
#include "stdafx.h"
#include "Interface.h"
#include "Camera3D.h"
#include "EventTimer.h"
#include "MiniMap.h"
#include "MoveList.h"
#include "Protect.h"
#include "Window.h"

Interface gInterface;

Interface::Interface()
{
	memset(this->Data, 0, sizeof(this->Data));
}

Interface::~Interface(){}

void Interface::Init()
{
	SetCompleteHook(0xE8, 0x0053F954, &this->RenderLogInScene);//ok

	SetCompleteHook(0xE8, 0x0053F96C, &this->RenderCharacterScene);//ok

	SetCompleteHook(0xE8, 0x0053F980, &this->RenderMainScene);//ok

	SetCompleteHook(0xE8, 0x00529677, &this->LoadImages);//ok

	SetCompleteHook(0xE8, 0x0053E446, &this->MyUpdateWindowsMouse);//ok

	SetCompleteHook(0xE8, 0x0053ECA1, &this->MyRenderWindows);//ok

	SetCompleteHook(0xE8, 0x004D1840, &this->RenderLeftDragon);//ok

	SetCompleteHook(0xE8, 0x004D1872, &this->RenderRightDragon);//ok
}

void Interface::RenderLogInScene(HDC Hdc)
{
	gWindow.ChangeWindowText();

	((void(__cdecl*)(HDC Hdc)) 0x0053A3F0)(Hdc);//ok
}

void Interface::RenderCharacterScene(HDC Hdc)
{
	gWindow.ChangeWindowText();

	((void(__cdecl*)(HDC Hdc)) 0x0053CB00)(Hdc);//ok
}

void Interface::RenderMainScene()
{
	gWindow.ChangeWindowText();

	((void(__cdecl*)()) 0x0053E9B0)();//ok
}

void Interface::LoadImages()
{
	((void(__cdecl*)()) 0x0050EB80)();//ok // OpenImages

	gMiniMap.LoadImages();
}

void Interface::MyUpdateWindowsMouse()
{
	UpdateWindowsMouse();

	gMiniMap.UpdateMouse();

	gMoveList.UpdateMouse();

	gEventTimer.UpdateMouse();
}

void Interface::MyRenderWindows()
{
	((void(_cdecl*)()) 0x004D7BF0)();//ok

	gMiniMap.Render();

	gMoveList.Render();

	gEventTimer.Render();
}

void Interface::RenderLeftDragon(int Texture, float x, float y, float Width, float Height, float u, float v, float uWidth, float vHeight, bool Scale, bool StartScale)
{
	if (gMiniMap.GetMiniMapState() && gMapManager.GetMiniMap(World) == 2)
	{
		return;
	}

	RenderBitmap(Texture, x, y, Width, Height, u, v, uWidth, vHeight, Scale, StartScale);
}

void Interface::RenderRightDragon(int Texture, float x, float y, float Width, float Height, float u, float v, float uWidth, float vHeight, bool Scale, bool StartScale)
{
	if (CheckRightInterfaces())
	{
		return;
	}

	if (gMiniMap.GetMiniMapState())
	{
		return;
	}

	RenderBitmap(Texture, x, y, Width, Height, u, v, uWidth, vHeight, Scale, StartScale);
}

void Interface::BindObject(short MonsterID, DWORD ModelID, float Width, float Height, float X, float Y)
{
	this->Data[MonsterID].EventTick = 0;

	this->Data[MonsterID].OnClick = false;

	this->Data[MonsterID].OnShow = false;

	this->Data[MonsterID].ModelID = ModelID;

	this->Data[MonsterID].Width = Width;

	this->Data[MonsterID].Height = Height;

	this->Data[MonsterID].X = X;

	this->Data[MonsterID].Y = Y;

	this->Data[MonsterID].MaxX = X + Width;

	this->Data[MonsterID].MaxY = Y + Height;

	this->Data[MonsterID].Attribute = 0;
}

void Interface::DrawIMG(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY)
{
	if (this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1)
	{
		this->Data[ObjectID].X = PosX;

		this->Data[ObjectID].Y = PosY;

		this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;

		this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	}

	RenderBitmap(this->Data[ObjectID].ModelID, PosX, PosY, this->Data[ObjectID].Width, this->Data[ObjectID].Height, 0, 0, ScaleX, ScaleY, true, true);
}

void Interface::DrawIMG(short ObjectID, float PosX, float PosY, float u, float v, float ScaleX, float ScaleY)
{
	if (this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1)
	{
		this->Data[ObjectID].X = PosX;

		this->Data[ObjectID].Y = PosY;

		this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;

		this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	}

	RenderBitmap(this->Data[ObjectID].ModelID, PosX, PosY, this->Data[ObjectID].Width, this->Data[ObjectID].Height, u, v, ScaleX, ScaleY, true, true);
}

bool Interface::IsWorkZone(short ObjectID)
{
	if ((MouseX < this->Data[ObjectID].X || MouseX > this->Data[ObjectID].MaxX) || (MouseY < this->Data[ObjectID].Y || MouseY > this->Data[ObjectID].MaxY))
	{
		return false;
	}

	return true;
}
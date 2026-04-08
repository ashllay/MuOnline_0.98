#pragma once

// Window
#define m_Resolution *(int*)0x55E6778//ok
#define WindowWidth *(int*)0x00575C58//ok
#define WindowHeight *(int*)0x00575C5C//ok
#define g_fScreenRate_x *(float*)0x055E64A4//ok
#define g_fScreenRate_y *(float*)0x055E64A8//ok
#define m_hFontDC *(HDC*)0x055E6928//ok
#define g_hWnd *(HWND*)0x055E6948//ok
#define g_hDC *(HDC*)0x055E6950//ok
#define g_hRC *(HGLRC*)0x055E6954//ok
#define WndProc (WNDPROC)(0x0041DD20)//ok

// State
#define SceneFlag *(int*)0x00575CAC//ok
#define World *(int*)0x0056EA3C//ok
#define MouseX *(int*)0x0816AA4C//ok
#define MouseY *(int*)0x0816AA48//ok
#define g_iNoMouseTime *(int*)0x055E6974//ok?
#define MouseLButtonPop *(bool*)0x0816A90C//ok
#define MouseRButtonPop *(bool*)0x0816AA60//ok?
#define MouseLButton *(bool*)0x0816AA94//ok?
#define MouseRButton *(bool*)0x0816AA7C//ok?
#define MouseLButtonPush *(bool*)0x0816A8F4//ok?
#define MouseRButtonPush *(bool*)0x0816AAA0//ok?
#define MouseUpdateTime *(DWORD*)0x07BD84A0//ok?
#define MouseUpdateTimeMax *(DWORD*)0x0056DD68//ok?
#define MousePosition (&*(float*)0x0816AA54)//ok?
#define ItemKey *(int*)0x07BD7140//ok?
#define RepairEnable *(int*)0x07C70904//ok?
#define KeyState (&*(int*)0x07BD8064)//ok
#define m_bAutoAttack *(bool*)0x0056DDD8//ok??
#define m_bWhisperSound *(bool*)0x07BD84FC//ok??
#define ExitProgram ((void(_cdecl*)()) 0x0050E740)//ok
#define m_Version (char*)0x55E64F8//ok
#define m_ExeVersion (char*)0x55E64EC//ok
#define m_ID (char*)0x055E64E0//ok
#define Destroy *(bool*)0x055E6964//ok
#define WorldTime *(float*)0x055EAE14//ok
#define DeltaT *(float*)0x0056D910//ok
#define FPS *(float*)0x055EAE04//ok
#define EnableSoccer *(bool*)0x055EAD29//maybe not needed or not work

// Interface
#define pPickedItem (&*(ITEM*)0x07C57AD8)//ok
#define OffsetTradeItems 0x07C6E310//ok
#define OffsetMixItems 0x07C6FFF0//ok
#define OffsetWarehouseItems 0x07C6C2B8//ok
#define OffsetInventoryItems 0x07C6EB98//ok
#define GetInventoryItem(slot) (ITEM*)(OffsetInventoryItems + (sizeof(ITEM) * slot))
#define GetItemFromInventory(inventory, slot) (ITEM*)(inventory + (sizeof(ITEM) * slot))
#define CreateGuildMark ((void(_cdecl*)(int nMarkIndex, bool blend)) 0x00507560)//ok
#define RenderBoolean ((void(_cdecl*)(int x, int y, DWORD c)) 0x0048EF10)//ok
#define OpenJPG ((bool(_cdecl*)(const char *szFileName, GLuint uiTextureIndex, GLuint uiFilter, GLuint uiWrapMode, char *bFullPath, bool bCheck)) 0x005427D0)//ok
#define OpenTGA ((bool(_cdecl*)(const char *szFileName, GLuint uiTextureIndex, GLuint uiFilter, GLuint uiWrapMode, char *bFullPath, bool bCheck)) 0x00542C60)//ok
#define UnloadImage ((void(_cdecl*)(GLuint uiTextureIndex)) 0x005430E0)//ok
#define MouseOnWindow *(bool*)0x07B3E80C//ok?
#define GuildOpened *(BYTE*)0x07C708BC//ok?
#define PartyOpened *(BYTE*)0x07C708BD//ok
#define CharacterOpened *(BYTE*)0x07C708BE//ok
#define InventoryOpened *(BYTE*)0x07C708BF//ok
#define ShopOpened *(BYTE*)0x07C708C0//ok
#define WarehouseOpened *(BYTE*)0x07C708C1//ok
#define ChaosMixOpened *(BYTE*)0x07C708C2//ok
#define TradeOpened *(BYTE*)0x07C708C3//ok
#define EventWindowOpened *(BYTE*)0x07C708C4//ok
#define EventType *(DWORD*)0x07C708C8//ok
#define GuildCreatorOpened *(BYTE*)0x07C708CC//ok
#define g_csQuest *(DWORD*)0x0059A1F0//ok
#define QuestNPCOpened *(BYTE*)0x00583D7F // DWORD g_csQuest = *(DWORD*)0x00583D8C -> *(BYTE*)(g_csQuest + 0x1C87F)???
#define GoldenArcherOpenType *(int*)0x07C708F4//ok
#define GoldenArcherItemCount *(int*)0x07C708F8//ok
#define GoldenArcherLuckyNumber (&*(WORD*)0x0056E10C)//ok
#define GoldenArcherLuckyNumberText (&*(char*)0x07C6FF48)//ok
#define GoldenArcherLuckyNumberTicket *(bool*)0x07BD84EF//ok
#define ServerDivisionOpened *(BYTE*)0x07C708FC//ok
#define MixState *(DWORD*)0x07C7090C//ok
#define MixType *(DWORD*)0x07C70938//ok
#define ErrorMessage *(BYTE*)0x0816E3FC//ok
#define SetErrorMessage ((void(_cdecl*)(int message)) 0x0052CBC0)//ok
#define UpdateWindowsMouse ((void(_cdecl*)())0x00504650)//need to check //97 void __usercall sub_4ECB00(int a1@<edi>); - 98 void __usercall sub_504650(int a1@<edi>, int a2@<esi>)
#define GetScreenWidth ((int(_cdecl*)()) 0x004E1230)//ok
#define RenderInventoryInterface ((void(_cdecl*)(int StartX, int StartY, int Flag)) 0x00504700)//ok
#define CreateDialogInterface ((void(_cdecl*)(int InitialTextNumber, BYTE TextQuantity)) 0x00536590)//ok
#define CreateOkMessageBox ((void(_cdecl*)(char* strMsg)) 0x00536500)//ok
#define m_bYourConfirm *(bool*)0x07C708A4//ok
#define m_nYourTradeWait *(int*)0x07C708A8//ok
#define m_bMyConfirm *(bool*)0x07C708A5//ok
#define m_nMyTradeWait *(int*)0x07C708AC//ok
#define GuildWarName (&*(char*)0x055EABF4)//ok

// Drawing
#define RenderBitmap ((void(_cdecl*)(int Texture, float x, float y, float Width, float Height, float u, float v, float uWidth, float vHeight, bool Scale, bool StartScale)) 0x0052AE70)//ok
#define RenderNumber2D ((float(_cdecl*)(float x, float y, int Num, float Width, float Height))0x0052ABC0)//ok
#define RenderColor ((void(_cdecl*)(float x, float y, float width, float height)) 0x0052AD90)//ok
#define RenderBar ((void(_cdecl*)(float x, float y, float Width, float Height, float Bar, bool Disabled, bool clipping)) 0x004D0000)//ok
#define CreatePoint ((void(_cdecl*)(float Position[3], int Value, float Color[3], float scale, bool bMove))0x004865C0)//ok
#define CreateEffect ((void(_cdecl*)(int Type, float* Position, float* Angle, float* Light, int SubType, DWORD Owner, int PKKey, int SkillIndex, int Skill)) 0x0046C290)//ok
#define DeleteEffect ((void(_cdecl*)(int Type, DWORD Owner, int iSubType)) 0x0046C0F0)//ok
#define CreateJoint ((void(_cdecl*)(int Type, float* Position, float* TargetPosition, float* Angle, int SubType, DWORD Target, float Scale, short PKKey, WORD SkillIndex)) 0x00479F40)//ok
#define DeleteJoint ((void(_cdecl*)(int Type, DWORD Target, int SubType)) 0x0047C820)//ok
#define RenderTerrainAlphaBitmap ((void(_cdecl*)(int Texture, float xf, float yf, float SizeX, float SizeY, vec3_t Light, float Rotation, float Alpha)) 0x005107B0)//ok
#define RenderSpriteUV ((void(_cdecl*)(int Texture, vec3_t Position, float Width, float Height, float(*UV)[2], vec3_t Light[4], float Alpha)) 0x0052A880)//ok

// Font
#define FontHeight *(int*)0x07B3E7F8//ok
#define g_hFont *(HFONT*)0x055E6958//ok
#define g_hFontBold *(HFONT*)0x055E695C//ok
#define g_hFontBig *(HFONT*)0x055E6960//ok
#define OpenFont ((void(_cdecl*)())0x00527E70)//ok

// Text
#define SetTextColor *(DWORD*)0x0056DDF4//ok
#define SetBackgroundTextColor *(DWORD*)0x0056DDFC//ok
#define RenderText ((int(_cdecl*)(int iPos_x, int iPos_y, const char *pszText, int iBoxWidth, int iSort, SIZE *lpTextSize)) 0x0048D760)//ok
#define RenderCenteredText ((int(_cdecl*)(int iPos_x, int iPos_y, char *pszText)) 0x0052CB60)//ok
#define GlobalText ((char(*)[300])0x07AF049C)//ok
#define ChaosEventName ((char(*)[100])0x0056E1B0)//ok?
#define UIChatLogWindow_AddText ((void(_cdecl*)(const char* strID, const char* strText, int MsgType)) 0x0048E730)//ok
#define CreateNotice ((void(_cdecl*)(char *Text, int Color)) 0x0048DBF0)//ok
#define RenderTipText ((void(_cdecl*)(int sx, int sy, char* Text)) 0x0048D900)//ok
#define OpenTextData ((void(_cdecl*)()) 0x005298A0)//ok
#define OpenDialogFile ((void(_cdecl*)(char* FileName)) 0x00488330)//ok
#define SeparateTextIntoLines ((int(_cdecl*)(const char *lpszText, char *lpszSeparated, int iMaxLine, int iLineSize)) 0x005363C0)//ok

// Input
#define InputText ((char(*)[256])0x07B7EE88)//ok
#define InputIndex *(int*)0x07BD84F4//ok
#define InputEnable *(bool*)0x0056DE00//ok
#define TabInputEnable *(bool*)0x07BD84ED//ok
#define GoldInputEnable *(bool*)0x07BD84EE//ok
#define InputGold *(int*)0x07BD84F0//ok
#define StorageGoldFlag *(int*)0x07C708B0//ok
#define GuildInputEnable *(bool*)0x07BD84EC//ok
#define InputTextWidth *(int*)0x0056DE08//ok?
#define InputTextMax (&*(int*)0x0056DE10)//ok
#define InputNumber *(int*)0x0056DE04//ok
#define MacroText ((char (*)[256])0x07BD6740)//ok
#define ClearInput ((void(_cdecl*)(BOOL bClearWhisperTarget)) 0x0048CC80)//ok
#define RenderInputText ((void(_cdecl*)(int x, int y, int Index)) 0x0048D0F0)//ok

// Monster
#define MonsterScript (&*(MONSTER_SCRIPT*)0x07AB8778)//ok
#define EditMonsterNumber *(int*)0x07B3E7F0//ok
#define SommonTable (&*(int*)0x0056E198)//ok
#define getMonsterName ((char*(__cdecl*)(int Type)) 0x0048A800)//ok

// Character
#define CharacterAttribute *(DWORD*)0x07AB876C//ok
#define Hero *(DWORD*)0x07883640//ok
#define HeroIndex *(int*)0x055EAC98//ok?
#define PartyNumber *(int*)0x07C70888//ok?
#define Party (&*(PARTY_t*)0x07BD8608)//ok?
#define CharactersClient *(DWORD*)0x07883638//ok?
#define SelectedCharacter *(DWORD*)0x0056DDCC//ok
#define DeleteCharacter ((void(_cdecl*)(int Key)) 0x00465DC0)//ok
#define Projection ((void(_cdecl*)(float *Position, int *sx, int *sy)) 0x00529CC0)//ok
#define Action ((void(_cdecl*)(DWORD c, DWORD o)) 0x0049B4A0)//ok
#define SetAction ((void(_cdecl*)(DWORD c, int action)) 0x00448DD0)//ok
#define SetPlayerShock ((void(_cdecl*)(DWORD c, int Hit)) 0x0044F450)//ok
#define SetPlayerMagic ((void(_cdecl*)(DWORD c)) 0x0044F370)//ok
#define SetPlayerColor ((void(_cdecl*)(BYTE PK)) 0x0048EE90)//ok
#define SummonLife *(int*)0x055EAD1C//ok
#define FindCharacterIndex ((int(_cdecl*)(int Key)) 0x00465E20)//ok
#define CurrentSkill *(int*)0x055EAD08//ok
#define MovementSkillTarget *(int*)0x07B3E818//ok
#define CheckAttack ((bool(_cdecl*)()) 0x004912E0)//ok??
#define TargetX *(int*)0x07BC7E38//ok
#define TargetY *(int*)0x07BC7E3C//ok
#define g_iLimitAttackTime *(int*)0x0056D9CC//ok
#define g_dwLatestMagicTick *(DWORD*)0x055EACEC//ok
#define PathFinding2 ((bool(_cdecl*)(int sx, int sy, int tx, int ty, DWORD a, float fDistance)) 0x00449990)//ok
#define PlayerPosition (&*(float*)(Hero + 16))//ok
#define CreateChat ((void(_cdecl*)(char *ID, const char *Text, DWORD Owner, int Flag, int SetColor)) 0x0048FCF0)//ok

// Item
#define SendRequestEquipmentItem ((bool(_cdecl*)(int SrcFlag, int SrcIndex, int DstFlag, int DstIndex)) 0x00446010)//ok
#define CalcMaxDurability ((WORD(_cdecl*)(ITEM* ip, ITEM_ATTRIBUTE* p, int Level)) 0x004C45C0)
#define GetSkillInformation ((void(_cdecl*)(int iType, int iLevel, char *lpszName, int *piMana, int *piDistance, int *piSkillMana)) 0x0048C840)//ok
#define TextNum *(int*)0x07C70920//ok
#define TextList ((char(*)[100])0x07C56F20)//ok
#define TextListColor (&*(int*)0x07C57E90)//ok
#define TextBold (&*(int*)0x07C6E298)//ok
#define SendGetItem *(int*)0x0056D7C8//ok
#define InsertInventoryItem ((void(_cdecl*)(ITEM *Inv, int Width, int Height, int Index, BYTE* Item, bool First)) 0x004E2370)//ok
#define ConvertItemType ((int(_cdecl*)(BYTE* Item)) 0x00488420)//ok
#define ItemObjectAttribute ((void(_cdecl*)(DWORD o)) 0x0051AA30)//ok
#define RenderItem3D ((void(_cdecl*)(float sx, float sy, float Width, float Height, int Type, int Level, int Option1, bool PickUp)) 0x004F8140)//ok
#define RenderItemInfo ((void(_cdecl*)(int sx, int sy, ITEM *ip, bool Sell)) 0x004D9890)//ok //this one is a bit different from 0.97 need to check
#define ObjectSelect_Angle (&*(float*)0x07C6FCB4)//ok
#define ObjectSelect_HeadAngle (&*(float*)0x07C6FCC0)//ok
#define ObjectSelect_Type *(short*)0x07C6FC9A//ok
#define ObjectSelect_AnimationFrame *(float*)0x07C6FDA0//ok
#define ObjectSelect_PriorAnimationFrame *(float*)0x07C6FDA4//ok
#define ObjectSelect_PriorAction *(BYTE*)0x07C6FD9E//ok
#define GetItemCount ((int(_cdecl*)(int siType, int iLevel)) 0x00491170)//ok
#define GetItemSlot ((int(_cdecl*)(int siType, int iLevel)) 0x00490EF0)//ok

// Connection
#define g_byPacketSerialSend *(BYTE*)0x055EACE3//ok???
#define g_byPacketSerialRecv *(BYTE*)0x055EACE4//ok???
#define CharacterMachine *(DWORD*)0x07AB8774//ok
#define MAIN_HASH_CLASS 0x055E6508//ok??
#define g_bGameServerConnected *(BOOL*)0x055EACE8//ok
#define PACKET_DECRYPT(packet) ((void(__thiscall*)(void*,void*))0x0042C740)((void*)MAIN_HASH_CLASS,(void*)(packet))//ok?
#define PACKET_ENCRYPT(packet) ((void(__thiscall*)(void*,void*))0x004044B0)((void*)MAIN_HASH_CLASS,(void*)(packet))//ok?
#define STRUCT_DECRYPT ((void(__thiscall*)(void*,void*))0x00446FD0)((void*)MAIN_HASH_CLASS,*(void**)(&CharacterMachine))//ok?
#define STRUCT_ENCRYPT ((void(__thiscall*)(void*,void*))0x00447280)((void*)MAIN_HASH_CLASS,*(void**)(&CharacterMachine))//ok
#define CreateSocket ((BOOL(_cdecl*)(char* IpAddr, unsigned short Port)) 0x0042D170)//ok
#define CWsctlc_Connect ((BOOL(__thiscall*)(DWORD This, char* ip_addr, unsigned short port, DWORD WinMsgNum)) 0x00447B20)//ok
#define SocketClient 0x055E6AB0//ok
#define pSocket	*(SOCKET*)(0x0056D780)//this changed need to check if it works
#define ProtocolCore ((BOOL(*)(BYTE*))0x00442AD0)//ok
#define TotalPacketSize *(int*)0x07BD8548//ok
#define SendChat ((void(_cdecl*)(const char* Text)) 0x004D6260)//ok
#define ServerNumber *(BYTE*)0x0816E42C//ok
#define ServerSelectHi *(int*)0x00575D80//ok
#define ServerSelectLo *(int*)0x00575D84//ok
#define ServerLocalSelect *(int*)0x00575D88//ok
#define ServerList (*(SERVER_LIST_t(*)[MAX_SERVER_HI])0x0816ADB0)//ok

// OpenGL
#define EnableAlphaTest ((void(_cdecl*)(bool DepthMask)) 0x00529F50)//ok
#define EnableAlphaBlend ((void(_cdecl*)()) 0x00529FE0)//ok
#define DisableAlphaBlend ((void(_cdecl*)()) 0x00529ED0)//ok
#define EnableDepthTest ((void(__cdecl*)()) 0x00529DA0)//ok
#define DisableDepthTest ((void(__cdecl*)()) 0x00529DC0)//ok
#define EnableDepthMask ((void(__cdecl*)()) 0x00529DE0)//ok
#define DisableDepthMask ((void(__cdecl*)()) 0x00529E00)//ok
#define BeginBitmap ((void(_cdecl*)()) 0x0052AC90)//ok
#define EndBitmap ((void(_cdecl*)()) 0x0052AD80)//ok
#define glViewport2 ((void(_cdecl*)(int x, int y, int Width, int Height)) 0x0052A1E0)//ok
#define gluPerspective2 ((void(_cdecl*)(float Fov, float Aspect, float ZNear, float ZFar)) 0x00529AF0)//ok
#define GetOpenGLMatrix ((void(_cdecl*)(float Matrix[3][4])) 0x00529AA0)//ok
#define CameraMatrix ((float(*)[4])0x0816A910)//ok
#define CameraPosition (&*(float*)0x0816AAA4)//ok
#define CameraAngle (&*(float*)0x0816AA88)//ok
#define ConvertX ((float(_cdecl*)(float x)) 0x0052A220)//ok
#define ConvertY ((float(_cdecl*)(float y)) 0x0052A250)//ok
#define TEXCOORD ((void(_cdecl*)(float *c, float u, float v)) 0x0052A4C0)//ok
#define BindTexture ((void(_cdecl*)(int tex)) 0x00529D50)//ok
#define DisableTexture ((void(_cdecl*)(bool AlphaTest)) 0x00529E60)//ok
#define KillGLWindow ((void(__cdecl*)()) 0x0041BCF0)//ok
#define SaveScreen ((void(__cdecl*)()) 0x00529A10)//ok
#define GrabFileName (char*)0x0816A944//ok
#define CameraFOV *(float*)0x00575C40//ok
#define CameraViewNear *(float*)0x00575C38//ok
#define CameraViewFar *(float*)0x00575C3C//ok
#define CameraDistance *(float*)0x0816ADA8//ok
#define CameraDistanceTarget *(float*)0x00575DA0//ok
#define ScreenCenterX *(int*)0x0816AA6C//ok
#define ScreenCenterY *(int*)0x0816AA70//ok
#define ScreenCenterYFlip *(int*)0x0816AA64//ok
#define OpenglWindowX *(int*)0x0816AA98//ok
#define OpenglWindowY *(int*)0x0816AA9C//ok
#define OpenglWindowWidth *(int*)0x0816AA50//ok
#define OpenglWindowHeight *(int*)0x0816AA80//ok
#define PerspectiveX *(float*)0x0816AA74//ok
#define PerspectiveY *(float*)0x0816AA78//ok
#define FrustrumX (&*(float*)0x07CB19F8)//ok
#define FrustrumY (&*(float*)0x07CB19E8)//ok
#define FrustrumVertex ((float(*)[3])0x07C71980)//ok
#define FrustrumFaceNormal ((float(*)[3])0x08151F94)//ok
#define FrustrumFaceD (&*(float*)0x07CB19D0)//ok
#define FrustrumBoundMinX_1 *(int*)0x08162460//ok
#define FrustrumBoundMinY_1 *(int*)0x08162464//ok
#define FrustrumBoundMaxX_1 *(int*)0x0056EA04//ok
#define FrustrumBoundMaxY_1 *(int*)0x0056EA08//ok
// --- Not Used?
#define FrustrumBoundMinX_2 *(int*)0x08162468//ok
#define FrustrumBoundMinY_2 *(int*)0x0816246C//ok
#define FrustrumBoundMaxX_2 *(int*)0x0056EA0C//ok
#define FrustrumBoundMaxY_2 *(int*)0x0056EA10//ok
// --- Not Used?
#define FogEnable *(bool*)0x0816AABA//ok
#define FogColor (&*(float*)0x00575C48)//ok
#define EarthQuake *(float*)0x081669E0//ok
#define WriteJpeg ((bool(_cdecl*)(char* filename, int Width, int Height, unsigned char* Buffer, int quality)) 0x005420A0)//ok

// Map
#define TerrainWall (&*(BYTE*)0x08152440)//ok
#define TerrainMappingLayer1 (&*(BYTE*)0x07E81A84)//ok
#define TerrainMappingLayer2 (&*(BYTE*)0x07E71A84)//ok
#define TerrainMappingAlpha (&*(float*)0x08111DD8)//ok?
#define InitTerrainMappingLayer ((void(_cdecl*)()) 0x0050E6F0)//ok
#define GateAttribute (&*(GATE_ATTRIBUTE*)(*(DWORD*)0x07ABBD78))//ok
#define RequestTerrainHeight ((float(_cdecl*)(float xf, float yf))0x0050F100)//ok
#define RequestTerrainLight ((void(_cdecl*)(float xf, float yf, vec3_t Light))0x0050F560)//ok
#define OpenTerrainLight ((void(_cdecl*)(char* FileName))0x0050EE60)//ok
#define m_iBloodCastleLimitLevel ((int(*)[2])0x0056E134)//ok
#define m_iDevilSquareLimitLevel ((int(*)[2])0x07C6FF9C)//ok? the refs changed a bit

// Sound
#define PlayBuffer ((int(_cdecl*)(int Buffer, DWORD Object, BOOL bLooped))0x00405080)//ok
#define CreateStaticBuffer ((HRESULT(_cdecl*)(int Buffer, const char* strFileName, int MaxChannel, bool Enable))0x00404B10)//ok
#define FillBuffer ((HRESULT(_cdecl*)(int Buffer, int MaxChannel, bool Enable))0x00404EB0)//ok but its a return 0???
#define LoadWaveFile ((HRESULT(_cdecl*)(int Buffer, TCHAR* strFileName, int MaxChannel, bool Enable))0x00404EC0)//ok
#define g_EnableSound *(bool*)0x005A7DD6//ok
#define g_Enable3DSound *(bool*)0x005A7DD7//ok
#define SoundLoadCount *(int*)0x005A7DD8//ok
#define BufferChannel (&*(int*)0x0059A214)//ok // int BufferChannel[420];
#define MaxBufferChannel (&*(int*)0x005A51E4)//ok // int MaxBufferChannel[420];
#define Enable3DSound (&*(bool*)0x005A7C14)//ok // bool Enable3DSound[420];
#define BufferName 0x0059C53C//ok // char BufferName[420][64];
#define g_lpDSBuffer ((LPDIRECTSOUNDBUFFER(*)[4])0x005A35C0)//ok // LPDIRECTSOUNDBUFFER g_lpDSBuffer[420][4]
#define m_SoundOnOff *(int*)0x055E6924//ok
#define m_MusicOnOff *(int*)0x055E677C//ok
#define PlayMp3 ((void(_cdecl*)(char* Name, BOOL bEnforce))0x0041BAA0)//ok
#define StopMp3 ((void(_cdecl*)(char* Name, BOOL bEnforce))0x0041BA00)//ok
#define Mp3FileName (char*)0x055E6644//ok

// Models
#define Models *(DWORD*)0x055ECD64//ok
#define Bitmaps (&*(BITMAP_t*)0x0816E488)//ok
#define ItemAttribute *(DWORD*)0x07B3E7E0//ok
#define CreateObject ((DWORD(_cdecl*)(int Type, float Position[3], float Angle[3], float Scale)) 0x00517360)//ok
#define RenderLinkObject ((void(_cdecl*)(float x, float y, float z, DWORD c, DWORD f, int Type, int Level, int Option1, bool Link, bool Translate, int RenderType)) 0x00460600)//ok
#define RenderPartObject ((void(_cdecl*)(DWORD o, int Type, void *p2, float Light[3], float Alpha, int ItemLevel, int Option1, bool GlobalTransform, bool HideSkin, bool Translate, int Select, int RenderType)) 0x0051DC00)//ok
#define TransformPosition ((void(__thiscall*)(DWORD This, float* Matrix, float Position[3], float WorldPosition[3], bool Translate)) 0x0044AF40)//ok
#define CreateSprite ((int(_cdecl*)(int Type, float Position[3], float Scale, float Light[3], DWORD Owner, float Rotation, int SubType)) 0x004868D0)//ok
#define TextureBegin *(int*)0x0816A8D4//ok
#define TextureCurrent *(int*)0x0816A8D8//ok
#define m_dwUsedTextureMemory *(DWORD*)0x081823E8//ok
#define OpenPlayerTextures ((void(_cdecl*)())0x0051FB90)//ok
#define OpenItems ((void(_cdecl*)()) 0x0051FF40)//ok
#define OpenItemTextures ((void(_cdecl*)())0x00521310)//ok
#define FindTextureByName ((short(_cdecl*)(char* Name, BITMAP_t** Texture)) 0x0051E010)//ok
#define AccessModel ((void(_cdecl*)(int Type, char *Dir, char *FileName, int i))0x005060B0)//ok
#define OpenTexture ((void(_cdecl*)(int Model, char *SubFolder, int Type, bool Check))0x0051E0A0)//ok
#define PartObjectColor ((void(_cdecl*)(int Type, float Alpha, float Bright, float Light[3], bool ExtraMon))0x0051BBA0)//ok
#define CreateMonster ((DWORD(_cdecl*)(int Type, int PositionX, int PositionY, int Key)) 0x00467EC0)//ok
#define CreateCharacter ((DWORD(_cdecl*)(int Key, int Type, BYTE PositionX, BYTE PositionY, float Rotation)) 0x00467170)//ok
#define CreateScreenVector ((void(_cdecl*)(int sx, int sy, float Target[3])) 0x00529BC0)//ok
#define RenderObjectScreen ((void(_cdecl*)(int Type, int ItemLevel, int Option1, float Target[3], int Select, bool PickUp)) 0x004F7810)//ok
#define BMD_Animation ((void(__thiscall*)(DWORD This, float (*BoneMatrix)[3][4], float AnimationFrame, float PriorFrame, unsigned __int8 PriorAction, float Angle[3], float HeadAngle[3], bool Parent, bool Translate)) 0x0044A610)//ok
#define BoneTransform ((float(*)[3][4])0x06734AA8)//ok

/* Utils */
#define operator_new ((void* (_cdecl*)(size_t Size)) 0x0055672E)//ok
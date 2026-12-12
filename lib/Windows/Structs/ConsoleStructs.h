#pragma once
#include "../../Math/Tensor/Tensor.h"
#include "../../Util/BasicTypes.h"
#include "../../Util/Compiler.h"
#include "../../Util/Concepts/LinearContainer.h"
#include "../../Util/Concepts/Same.h"
#include "../../Util/ElementOf.h"
#include "../../Util/EnumDefinition.h"
#include "../../Util/StringViewImpl.h"
#include "../WinSock2_NoMinMax.h"
namespace Windows
{
	FLAG(ConsoleInputMode,u32)
	{
		enable_processed_input = 0x0001,
		enable_line_input = 0x0002,
		enable_echo_input = 0x0004,
		enable_window_input = 0x0008,
		enable_mouse_input = 0x0010,
		enable_insert_mode = 0x0020,
		enable_quick_edit_mode = 0x0040,
		enable_extended_flags = 0x0080,
		enable_auto_position = 0x0100,
		enable_virtual_terminal_input = 0x0200
	};

	FLAG(ConsoleOutputMode,u32)
	{
		enable_processed_output = 0x0001,
		enable_wrap_at_eol_output = 0x0002,
		enable_virtual_terminal_processing = 0x0004,
		disable_newline_auto_return = 0x0008,
		enable_lvb_grid_worldwide = 0x0010
	};

	DEFINE_ENUM(ConsoleTextColor,u16,
		(black, 0),
		(darkblue, FOREGROUND_BLUE),
		(darkgreen, FOREGROUND_GREEN),
		(darkcyan, FOREGROUND_GREEN | FOREGROUND_BLUE),
		(darkred, FOREGROUND_RED),
		(darkyellow, FOREGROUND_RED | FOREGROUND_GREEN),
		(gray, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE),
		(darkgray, FOREGROUND_INTENSITY),
		(blue, FOREGROUND_INTENSITY | FOREGROUND_BLUE),
		(green, FOREGROUND_INTENSITY | FOREGROUND_GREEN),
		(cyan, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE),
		(red, FOREGROUND_INTENSITY | FOREGROUND_RED),
		(purple, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_BLUE),
		(darkpurple, FOREGROUND_RED | FOREGROUND_BLUE),
		(yellow, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN),
		(white, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)
	);
	DEFINE_ENUM(CodePageID,u32,
		(acp       , 0    ),//default to ANSI code page
		(oemcp     , 1    ),//default to OEM  code page
		(maccp     , 2    ),//default to MAC  code page
		(thread_acP, 3    ),//current thread's ANSI code page
		(symbol    , 42   ),//SYMBOL translations
		(utf7      , 65000),//UTF-7 translation
		(utf8      , 65001) //UTF-8 translation
	);

#pragma pack(push, 1)
	template<$CharOfSizeAny<1, 2> char_type>
	struct ConsoleWriteData
	{
		struct IsWideInfo
		{
			struct Back
			{
				u32 pBytesWritten{};
				bool isWide{ sizeof(char_type) == 2 };
				c8 pad[3]{};
			};
			std::array<u8, 8> arr{ 0x06, 0x00, 0x00, 0x01, 0x08, 0x00, 0x00, 0x00 };//u32 n1000006{ 0x1000006 };u32 n8{ 0x8 };
			Back back{};
		};
		STATIC_ASSERT(sizeof(IsWideInfo) == 0x10);
		STATIC_ASSERT(sizeof(typename IsWideInfo::Back) == 0x8);
		u64 n0{ 0 };									//0x00
		u32 n2{ 2 };									//0x08
		u32 n1{ 1 };									//0x0c
		u32 n10{ sizeof(IsWideInfo) };					//0x10
		u32 unused0{};									//0x14
		IsWideInfo* pIsWideInfo;						//0x18
#if (BITNESS == 32)
		u32 pad0{};										//0x1c
#endif
		u32 bytes;										//0x20
		u32 unused1{};									//0x24
		const char_type* pStr;							//0x28
#if (BITNESS == 32)
		u32 pad1{};										//0x2c
#endif
		u32 n8{ sizeof(typename IsWideInfo::Back) };	//0x30
		u32 unused2{};									//0x34
		u32* pBytesWritten;								//0x38
#if (BITNESS == 32)
		u32 pad2{};										//0x3c
#endif
		constexpr ConsoleWriteData($LinearContainerAnyOf<c8, c16> auto&& str, IsWideInfo& isWideInfo)noexcept :
			pIsWideInfo{ &isWideInfo },
			bytes{ static_cast<u32>(str.size() * sizeof(ElementOf<decltype(str)>))},
			pStr{ str.data() },
			pBytesWritten{ &isWideInfo.back.pBytesWritten }
		{}
	};
	STATIC_ASSERT(0x40 == sizeof(ConsoleWriteData<c8>));
	STATIC_ASSERT(0x40 == sizeof(ConsoleWriteData<c16>));

	template<$CharOfSizeAny<1, 2> char_type>
	struct ConsoleSetTitleData
	{
		struct IsWideInfo
		{
			std::array<u8, 8> arr{ 0x15, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00 };//u32 n2000015{ 0x2000015 };u32 n1{ 0x1 };
			bool isWide{ sizeof(char_type) == 2 };
		};
		STATIC_ASSERT(sizeof(IsWideInfo) == 9);
		u64 n0{ 0 };									//0x00
		u32 n2{ 2 };									//0x08
		u32 n1{ 1 };									//0x0c
		u32 n9{ sizeof(IsWideInfo) };					//0x10
		u32 unused0{};									//0x14
		IsWideInfo* pIsWideInfo;						//0x18
#if (BITNESS == 32)
		u32 pad0{};										//0x1c
#endif
		u32 bytes;										//0x20
		u32 unused1{};									//0x24
		const char_type* pStr;							//0x28
#if (BITNESS == 32)
		u32 pad1{};										//0x2c
#endif
		u32 sizeOfIsWide{ sizeof(bool) };				//0x30
		u32 unused2{};									//0x34
		bool* pIsWide;									//0x38
#if (BITNESS == 32)
		u32 pad2{};										//0x3c
#endif
		constexpr ConsoleSetTitleData($LinearContainerOf<char_type> auto&& str, IsWideInfo& isWideInfo)noexcept :
			pIsWideInfo{ &isWideInfo },
			bytes{ static_cast<u32>(str.size() * sizeof(char_type)) },
			pStr{ str.data() },
			pIsWide{ &isWideInfo.isWide }
		{}
	};
	STATIC_ASSERT(0x40 == sizeof(ConsoleSetTitleData<c8>));
	STATIC_ASSERT(0x40 == sizeof(ConsoleSetTitleData<c16>));

	template<class T, u32 N1, u32 N2, u32...Index>
	struct ConsoleBuffer30
	{
		struct Info
		{
			u32 index;
			u32 size;
			T data;

			constexpr Info(const T& d)noexcept requires(sizeof...(Index) != 0) : index{ Index... }, size{ sizeof(T) }, data{ d } {}
			constexpr Info(u32 id, const T& d)noexcept requires(sizeof...(Index) == 0) : index{ id }, size{ sizeof(T) }, data{ d } {}
		};
		HANDLE handle;								//0x00
#if (BITNESS == 32)
		u32 pad0{};									//0x1c
#endif
		u32 n1{ N1 };								//0x08
		u32 n2{ N2 };								//0x0c
		u32 infoSize{ sizeof(Info) };				//0x10
		u32 unused0{};								//0x14
		Info* pInfo;								//0x18
#if (BITNESS == 32)
		u32 pad1{};									//0x1c
#endif
		u32 dataSize{ sizeof(T) };					//0x20
		u32 unused1{};								//0x24
		const T* pData;								//0x28
#if (BITNESS == 32)
		u32 pad2{};									//0x2c
#endif
		constexpr ConsoleBuffer30(HANDLE h, Info& info)noexcept :handle{ h }, pInfo{ &info }, pData{ &info.data }{}
	};

	struct NtConsoleBufferInfo
	{
		Math::Vector2<i16> dwSize;				//0x8  - 0xc
		Math::Vector2<i16> dwCursorPosition;	//0xc  - 0x10
		u32 unused0{};							//0x10 - 0x14
		u16 wAttributes;						//0x14 - 0x16
		Math::Vector2<u16> windowSize;			//0x16 - 0x1a
		Math::Vector2<u16> dwMaximumWindowSize;	//0x16 -
		u16 wPopupAttributes;					//
		u32 unused1{};							//
		std::array<u32, 16> colorTable;			//
	};
	STATIC_ASSERT(92 == sizeof(NtConsoleBufferInfo));

	struct NtConsoleFontInfo
	{
		u32 garbage;
		u32 nFont;
		Math::Vector2<u16> fontSize;
		u32 fontFamily;
		u32 fontWeight;
		std::array<c16, 32> fontName;
	};
	STATIC_ASSERT(0x54 == sizeof(NtConsoleFontInfo));

	constexpr u32 NtSetConsoleBufferInfoDataIndex = 0x2000008;
	constexpr u32 NtGetConsoleBufferInfoDataIndex = 0x2000007;

	//using NtSetConsoleBufferInfoData = ConsoleBuffer30<NtConsoleBufferInfo, 1, 1, NtSetConsoleBufferInfoDataIndex>;
	//using NtGetConsoleBufferInfoData = ConsoleBuffer30<NtConsoleBufferInfo, 1, 1, NtGetConsoleBufferInfoDataIndex>;
	using NtConsoleBufferInfoData = ConsoleBuffer30<NtConsoleBufferInfo, 1, 1>;
	using NtConsoleSetFontInfoData = ConsoleBuffer30<NtConsoleFontInfo, 1, 1, 0x300002C>;
	using NtConsoleGetFontInfoData = ConsoleBuffer30<NtConsoleFontInfo, 1, 1, 0x3000004>;
	using ConsoleGetModeData = ConsoleBuffer30<u32, 1, 1, 0x1000001>;
	using ConsoleSetModeData = ConsoleBuffer30<u32, 1, 1, 0x1000002>;

	using ConsoleSetColorData = ConsoleBuffer30<ConsoleTextColor, 1, 1, 0x200000d>;
	using ConsoleSetCoordData = ConsoleBuffer30<COORD, 1, 1, 0x0200000A>;
	struct CodePageBuffer
	{
		CodePageID codePageID;
		u32 one{1};//as long as its not zero
	};
	using ConsoleSetCpData = ConsoleBuffer30<CodePageBuffer, 1, 1, 0x02000004>;
	struct ConsoleGetWindowHandleBuffer
	{
		HWND window;
#if (BITNESS == 32)
		u32 pad{};									//0x2c
#endif
	};
	STATIC_ASSERT(sizeof(ConsoleGetWindowHandleBuffer) == 8);
	using ConsoleGetWindowHandleData = ConsoleBuffer30<ConsoleGetWindowHandleBuffer, 1, 1, 0x0300001F>;

	struct ConsoleFillCharBuffer
	{
		COORD coord;
		u32 index; //c8 1, c16 2, attribute 3
		u32 c;
		u32 count;
	};
	using ConsoleFillCharData = ConsoleBuffer30<ConsoleFillCharBuffer, 1, 1, 0x02000000>;

	template<class T, u32 N1, u32 N2, u32 Index, $CharOfSizeAny<1, 2> char_type>
	struct ConsoleBuffer40
	{
		struct Info
		{
			u32 index{ Index };
			u32 size{ sizeof(T) };
			T data;
			constexpr Info(const T& d)noexcept :data{ d } {}
		};
		u64 handle{};									//0x00
		u32 n1{ N1 };									//0x08
		u32 n2{ N2 };									//0x0c
		u32 infoSize{ sizeof(Info) };					//0x10
		u32 unused0{};									//0x14
		Info* pInfo;									//0x18
#if (BITNESS == 32)
		u32 pad1{};										//0x1c
#endif
		u32 strBytes;									//0x20
		u32 unused1{};									//0x24
		const char_type* pStr;							//0x28
#if (BITNESS == 32)
		u32 pad2{};										//0x2c
#endif
		u32 sizeOfData{ sizeof(T) };					//0x30
		u32 unused2{};									//0x34
		const T* pData;									//0x38
#if (BITNESS == 32)
		u32 pad3{};										//0x3c
#endif
		constexpr ConsoleBuffer40($LinearContainerOf<char_type> auto&& str, Info& info)noexcept :
			pInfo{ &info },
			strBytes{ static_cast<u32>(str.size() * sizeof(char_type)) },
			pStr{ str.data() },
			pData{ &info.data }
		{}
	};

	struct ReadConsoleInputWData
	{
		struct Data
		{
			u32 count{};
			u8 unknown0{ 0 };
			u8 unknown1{ 0 };
			u8 unknown2{ 1 };
			u8 unused{};
		};
		struct Info
		{
			u32 index{ 0x1000004 };
			u32 size{ sizeof(Data) };
			Data data{};
		};
		STATIC_ASSERT(sizeof(Info) == 16);
		u64 handle{};									//0x00
		u32 n1{ 1 };									//0x08
		u32 n2{ 2 };									//0x0c
		u32 infoSize{ sizeof(Info) };					//0x10
		u32 unused0{};									//0x14
		Info* pInfo;									//0x18
#if (BITNESS == 32)
		u32 pad1{};										//0x1c
#endif
		u32 n8{8};										//0x20
		u32 unused1{};									//0x24
		const Data* pData;								//0x28
#if (BITNESS == 32)
		u32 pad2{};										//0x2c
#endif
		u32 sizeOfRecord{ sizeof(INPUT_RECORD) };		//0x30
		u32 unused2{};									//0x34
		const INPUT_RECORD* pRecord;					//0x38
#if (BITNESS == 32)
		u32 pad3{};										//0x3c
#endif
		constexpr ReadConsoleInputWData(Info& info, INPUT_RECORD& record)noexcept :
			pInfo{ &info },
			pData{ &info.data },
			pRecord{ &record }
		{}
	};

	template<$CharOfSizeAny<1, 2> char_type>
	struct ReadConsoleData
	{
		struct Data
		{
			u32 m_flag{ (sizeof(char_type) == 2) + 0x70000};
			u32 m_n0{};
			u32 m_delimiterMask;
			u32 m_n0_{};
			u32 m_bufferSizeBytes;
			constexpr Data(u32 bufferSizeBytes, u32 delimiterMask = u32{ 1 } << '\n')noexcept:m_delimiterMask{ delimiterMask }, m_bufferSizeBytes{ bufferSizeBytes }{}
		};
		STATIC_ASSERT(sizeof(Data) == 0x14);
		struct Info
		{
			u32 m_code{ 0x1000005 };
			u32 m_dataSize{ sizeof(Data) };
			Data m_data;
			constexpr Info(u32 bufferSizeBytes, u32 delimiterMask = u32{ 1 } << '\n')noexcept :m_data{ bufferSizeBytes, delimiterMask }{}
		};
		STATIC_ASSERT(sizeof(Info) == 0x1C);
		u64 zero{};							//0
		u32 n3{ 3 };						//8
		u32 n2{ 2 };						//c
		u32 infoSize{ sizeof(Info) };		//10
		u32 unused0{};						//14
		Info* pInfo;						//18
	#if (BITNESS == 32)
		u32 pad0{};							//1c
	#endif
		u32 exeFileNameLengthBytes;			//20
		u32 unused1{};						//24
		const c16* pExeFileName;			//28
	#if (BITNESS == 32)
		u32 pad1{};							//2c
	#endif
		u32 n0{};							//30
		u32 unused2{};						//34
		char_type* pOutput0;				//38
	#if (BITNESS == 32)
		u32 pad2{};							//3c
	#endif
		u32 dataSize{ sizeof(Data) };		//40
		u32 unused3{};						//44
		Data* pData;						//48
	#if (BITNESS == 32)
		u32 pad3{};							//4c
	#endif
		u32 outpoutSizeBytes;				//50
		u32 unused4{};						//54
		char_type* pOutput1;				//58
	#if (BITNESS == 32)
		u32 pad4{};							//5c
	#endif
		constexpr ReadConsoleData(Info& info, char_type* pOutput,u32 outputLength, StringView16 exeName)noexcept:
			pInfo{&info},
			exeFileNameLengthBytes{static_cast<u32>(exeName.size() * sizeof(c16))},
			pExeFileName{exeName.data()},
			pOutput0{pOutput},
			pData{&info.m_data},
			outpoutSizeBytes{ outputLength * u32{sizeof(char_type)} },
			pOutput1{pOutput}
		{}
	};
	STATIC_ASSERT(sizeof(ReadConsoleData<c16>) == 0x60);

	struct ConsoleConnectInfo//CONSOLE_SERVER_MSG
	{
		u32 iconId{};							//0x000
		u32 hotKey{};							//0x004
		u32 startupFlags{};						//0x008
		u16 fillAttribute{};					//0x00C
		u16 showWindow{};						//0x00E
		Math::Vector2<i16> screenBufferSize{};	//0x010
		Math::Vector2<i16> windowSize{};		//0x014
		Math::Vector2<i16> windowOrigin{};		//0x018
		u32 processGroupId{};					//0x01C
		u8 consoleApp{};						//0x020
		u8 windowVisible{};						//0x021
		u16 titleLength{};						//0x022
		std::array<c16, 261> title{};			//0x024
		u16 appNameLength{};					//0x22E
		std::array<c16, 128> appName{};			//0x230
		u16 curDirLength{};						//0x330
		std::array<c16, 261> curDir{};			//0x332
	};
	STATIC_ASSERT(sizeof(ConsoleConnectInfo) == 0x53C);

	struct ConsoleConnectEa//FILE_FULL_EA_INFORMATION("server") + ConsoleConnectInfo
	{
		u32 nextEntryOffset{};											//0x000
		u8 flags{};														//0x004
		u8 eaNameLength{ 6 };											//0x005
		u16 eaValueLength{ sizeof(ConsoleConnectInfo) };				//0x006
		std::array<c8, 7> eaName{ 's', 'e', 'r', 'v', 'e', 'r', '\0' };	//0x008
		ConsoleConnectInfo info{};										//0x00F
	};
	STATIC_ASSERT(sizeof(ConsoleConnectEa) == 0x54B);
#pragma pack(pop)
}
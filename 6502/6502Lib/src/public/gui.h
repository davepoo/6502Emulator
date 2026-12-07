#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "m6502.h"

namespace m6502::gui
{
	struct Framebuffer
	{
		static constexpr u32 WIDTH = 32;
		static constexpr u32 HEIGHT = 32;
		static constexpr u32 PIXEL_COUNT = WIDTH * HEIGHT;
		static constexpr Word DEFAULT_BASE_ADDR = 0x0200;

		Word BaseAddress = DEFAULT_BASE_ADDR;
		Byte Pixels[PIXEL_COUNT]{}; // 1 Byte pro Pixel (z. B. Palette-Index 0..15 oder ASCII/Byte)

		void Clear()
		{
			std::memset( Pixels, 0, PIXEL_COUNT );
		}

		void CaptureFromMemory( const Mem& memory, Word baseAddr = DEFAULT_BASE_ADDR )
		{
			BaseAddress = baseAddr;
			for ( u32 i = 0; i < PIXEL_COUNT; i++ )
			{
				const u32 addr = ( static_cast<u32>( BaseAddress ) + i ) & 0xFFFFu;
				Pixels[i] = memory[addr];
			}
		}
	};

	struct UiState
	{
		bool Running = false;
		bool SingleStepRequested = false;
		bool ResetRequested = false;
		s32 CyclesPerTick = 64;
		Word WatchAddress = 0x0000;
		Word VideoBaseAddress = Framebuffer::DEFAULT_BASE_ADDR;
		std::string StatusText = "READY";
	};

	struct Snapshot
	{
		Word PC = 0;
		Byte SP = 0;
		Byte A = 0;
		Byte X = 0;
		Byte Y = 0;
		Byte PS = 0;
		s32 CyclesUsed = 0;
		Byte WatchByte = 0;
		Byte ZeroPage[256]{};
		Framebuffer Screen{};
		UiState Ui{};
	};

	class Controller
	{
	public:
		Snapshot MakeSnapshot(
			const CPU& cpu,
			const Mem& mem,
			const UiState& ui,
			s32 cyclesUsed = 0 ) const
		{
			Snapshot snap{};
			snap.PC = cpu.PC;
			snap.SP = cpu.SP;
			snap.A = cpu.A;
			snap.X = cpu.X;
			snap.Y = cpu.Y;
			snap.PS = cpu.PS;
			snap.CyclesUsed = cyclesUsed;
			snap.WatchByte = mem[static_cast<u32>( ui.WatchAddress ) & 0xFFFFu];
			snap.Ui = ui;

			for ( u32 i = 0; i < 256u; i++ )
			{
				snap.ZeroPage[i] = mem[i];
			}

			snap.Screen.CaptureFromMemory( mem, ui.VideoBaseAddress );
			return snap;
		}

		std::string FormatRegisterLine( const Snapshot& s ) const
		{
			char buf[160];
			std::snprintf(
				buf,
				sizeof( buf ),
				"PC:$%04X SP:$%02X A:$%02X (%3u) X:$%02X Y:$%02X PS:$%02X [%c%c%c%c%c%c] CYC:%d",
				s.PC,
				s.SP,
				s.A,
				static_cast<unsigned>( s.A ),
				s.X,
				s.Y,
				s.PS,
				( s.PS & CPU::NegativeFlagBit ) ? 'N' : '-',
				( s.PS & CPU::OverflowFlagBit ) ? 'V' : '-',
				( s.PS & CPU::BreakFlagBit ) ? 'B' : '-',
				( s.PS & CPU::InterruptDisableFlagBit ) ? 'I' : '-',
				( s.PS & CPU::ZeroBit ) ? 'Z' : '-',
				( s.PS & 0x01u ) ? 'C' : '-',
				s.CyclesUsed );
			return std::string( buf );
		}

		std::vector<std::string> FormatHexDump(
			const Mem& mem,
			Word startAddr,
			u32 rows = 4 ) const
		{
			std::vector<std::string> lines;
			lines.reserve( rows );

			for ( u32 r = 0; r < rows; r++ )
			{
				const u32 rowAddr = ( static_cast<u32>( startAddr ) + r * 16u ) & 0xFFFFu;
				char line[128];
				int pos = std::snprintf( line, sizeof( line ), "$%04X: ", rowAddr );

				for ( u32 c = 0; c < 16u && pos < static_cast<int>( sizeof( line ) ) - 4; c++ )
				{
					const Byte b = mem[( rowAddr + c ) & 0xFFFFu];
					pos += std::snprintf( line + pos, sizeof( line ) - static_cast<size_t>( pos ), "%02X ", b );
				}

				lines.emplace_back( line );
			}

			return lines;
		}

		void PrintTerminalHud( const Snapshot& s, const Mem& mem ) const
		{
			std::printf( "\n=== M6502 GUI SNAPSHOT [%s] ===\n", s.Ui.StatusText.c_str() );
			std::printf( "%s\n", FormatRegisterLine( s ).c_str() );
			std::printf( "Watch [$%04X]: $%02X (%u)\n", s.Ui.WatchAddress, s.WatchByte, static_cast<unsigned>( s.WatchByte ) );

			const auto dump = FormatHexDump( mem, s.Ui.WatchAddress, 4 );
			for ( const auto& l : dump )
			{
				std::printf( "%s\n", l.c_str() );
			}
		}
	};
}

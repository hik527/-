#include "../../stdafx.h"
#include "Common.h"

namespace Scripts::Common
{
	/*const void drawLabySubsetBlocks(double t, const GameData& gd)
	{
		const uint32 size = gd.labyBlocks.size() * gd.labyBlocks[0].size();// ブロックの個数.
		uint32 cnt = 0;
		uint32 layer = 0;
		static constexpr double persec = 0.05;// persec 秒ごとに.
		static constexpr double division = 40;// division 回に分けて描画する. layer * division <= カウントダウンにかかる時間.

		while (t >= persec * layer) ++layer;// 今どの division 層まで描画するか.
		for (auto& Blocks : gd.labyBlocks)
		{
			for (auto& block : Blocks)
			{
				// 一回ごとに size/division 個分増えていく.
				if (t != 0.0 && cnt < static_cast<uint32>(size * layer / division))
				{
					Rect{ std::get<X>(block), std::get<Y>(block) , gd.stageData.blockSize }.draw(std::get<COLOR>(block));
					++cnt;
				}
			}
		}
	}*/

	const void drawLabyBlocks(std::vector<std::vector<std::tuple<uint16, uint16, ColorF>>> const& laby, const uint8 BlockSize)
	{
		for (auto& Blocks : laby)
		{
			for (auto& block : Blocks)
			{
				Rect{ std::get<X>(block), std::get<Y>(block), BlockSize }.draw(get<COLOR>(block));
				/*if (std::get<COLOR>(block) == relay01Color)
				{
				}
				else if (std::get<COLOR>(block) == relay02Color)
				{
				}
				else if (std::get<COLOR>(block) == item01Color)
				{
					text(U"物").drawAt(BlockSize * 0.6, std::get<X>(block) + BlockSize / 2, std::get<Y>(block) + BlockSize / 2, kuro);
				}*/
			}
		}
	}
};

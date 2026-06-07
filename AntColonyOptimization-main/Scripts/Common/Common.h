#pragma once

namespace Scripts::Common
{
	// 頂点座標.
	struct Node
	{
		size_t h;	// 行.
		size_t w;	// 列.
	};

	// Labyrinth の tuple の添え字.
	static constexpr uint8 X = 0;		// 迷路のブロックの x 座標.
	static constexpr uint8 Y = 1;		// 迷路のブロックの y 座標.
	static constexpr uint8 COLOR = 2;	// 迷路のブロックの色.

	//using Labyrinth = std::vector<std::vector<int32_t>>;

	static constexpr double LENGTH = 40.0;// 迷路ブロック一マスの長さ.

	// 迷路を徐々に描画.
	//const void drawLabySubsetBlocks(double t, const GameData& gd);

	// 迷路の描画.
	const void drawLabyBlocks(std::vector<std::vector<std::tuple<uint16, uint16, ColorF>>> const& laby, const uint8 BlockSize);

	// 迷路の頂点を行列(壁と通路を含む)に変換する関数.
	// 行.
	//static const uint16 convertPointIntoH(const uint16 point, const uint8 W)
	//{
	//	return 1 + 2 * static_cast<int32_t>(point / W);
	//}
	//// 列.
	//static const uint16 convertPointIntoW(const uint16 point, const uint8 W)
	//{
	//	return 1 + 2 * static_cast<int32_t>(point % W);
	//}

	// Node を描画座標へ変換.
	static const Vec2 convertNodeIntoPos(const Node& node, const double length)
	{
		const Vec2 origin = Vec2(40.0, 20.0);// 左上の角.

		// 中心座標を返す.
		Vec2 center = origin + Vec2(length, length) * 0.5;
		return center + length * Vec2(node.w, node.h);
	}
};

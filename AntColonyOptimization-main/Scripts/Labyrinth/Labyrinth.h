#pragma once

/*迷路の頂点は,行列成分と同じ数え方で 0 から始まる*/
/*  0  1  2  3  4  5  6
	7  8  9 10 11 12 13
   14 15 16 17 18 19 20 */

// int32 1つに cost, Va, Vb を詰め込むのでデータ範囲に注意.

namespace Scripts::Labyrinth
{
	// 迷路の素材生成.
	class TreeSource
	{
	public:
		static constexpr int64_t INF = 1e9;
		static constexpr int32_t RAND = 1024;	// 重さの乱数の幅.
		static constexpr uint8 VERTEX = 10;		// 頂点情報を保持するビットの数.
		static constexpr uint8 COST = 20;		// コストを保持するビットの数.
		static constexpr int32_t MASK = 1023;	// ビットに保存した頂点情報だけを OR で取り出すやつ.

		explicit TreeSource(int32_t H, int32_t W);
		~TreeSource() = default;

		const size_t h() const { return m_h; }
		const size_t w() const { return m_w; }
		const std::vector<int32_t>& source() const { return m_source; }
		const int32_t va(size_t i) const { return (m_source[i] & MASK); }				// 右 10bit を取る.
		const int32_t vb(size_t i) const { return ((m_source[i] >> VERTEX) & MASK); }	// 真ん中 10bit を取る.
		//const int32_t cost(size_t i) const { return ((m_source[i] >> COST) & MASK); }	// 左 10bit を取る.

	private:
		size_t m_h;						// 迷路にする前の行数.
		size_t m_w;						// 迷路にする前の列数.
		std::vector<int32_t> m_source;	// 重さと端点を一個にしてみる.

		void init(int32_t H, int32_t W);

		friend class Kruskal;
	};

	// クラスカル法によって最小全域木を求める.
	// 参考にしたサイト.
	// https://dai1741.github.io/maximum-algo-2012/docs/minimum-spanning-tree/
	class Kruskal
	{
	public:
		explicit Kruskal(TreeSource& TS, int32_t H, int32_t W);
		~Kruskal() = default;

		const std::vector<std::vector<int>>& mst() const { return m_mst; }

	private:
		std::vector<std::vector<int>> m_mst;	// 最小全域木.

		void init(TreeSource& TS, int32_t H, int32_t W);
	};

	class UnionFind
	{
	public:
		explicit UnionFind(int32_t n);
		~UnionFind() = default;

	private:
		std::vector<int32_t> m_par;		// par[i]:データ i が属する木の親の番号.
		std::vector<int32_t> m_sizes;	// sizes[i]:根ノード i の木に含まれるデータ数.

		// データ x が属する木の根を得る.
		int32_t find(int32_t x);

		// 2つのデータ x, y が属する木をマージする.
		void unite(int32_t x, int32_t y);

		// 2つのデータx, yが属する木が同じならtrueを返す.
		bool same(int32_t x, int32_t y);

		// データ x が含まれる木の大きさを返す.
		int32_t size(int32_t x);

		friend class Kruskal;
	};

	// 最小全域木から迷路を生成する.
	class MakeLabyrinth
	{
	public:
		enum class Type : size_t
		{
			WALL = 0,
			PASSAGE = 1,
			START = 2,
			GOAL = 3
		};

		using Labyrinth = std::vector<std::vector<Type>>;

		explicit MakeLabyrinth(std::vector<std::vector<int32_t>> const& MST, const size_t H, const size_t W, const size_t start, const size_t goal);
		~MakeLabyrinth() = default;

		// 迷路の頂点を行列(壁と通路を含む)に変換する関数.
		static size_t convertVertexIntoH(const size_t v, const size_t w);	// 行.
		static size_t convertVertexIntoW(const size_t v, const size_t w);	// 列.

		const Labyrinth& labyrinth() const { return m_labyrinth; }
		const size_t h() const { return m_h; }
		const size_t w() const { return m_w; }
		const size_t start() const { return m_start; }
		const size_t goal() const { return m_goal; }

	private:
		Labyrinth m_labyrinth;	// 完成した迷路. 外壁込み.
		size_t m_h;				// 迷路にする前の行数.
		size_t m_w;				// 迷路にする前の列数.
		size_t m_start;			// スタート地点の頂点.
		size_t m_goal;			// ゴール地点の頂点.

		void init(std::vector<std::vector<int32_t>> const& MST, const size_t H, const size_t W, const size_t start, const size_t goal);
		Labyrinth setCellType(const size_t v, const Type& type, const Labyrinth& labyrinth, const size_t w) const;	// 指定の頂点に属性をつける.
	};

	// DFS 2回で重みの無い木の直径を求める.
	class TreeDiamiter
	{
	public:
		explicit TreeDiamiter(std::vector<std::vector<int32_t>> const& MST, int32_t H, int32_t W);
		~TreeDiamiter() = default;

		const int32_t start() const { return m_start; }
		const int32_t goal() const { return m_goal; }

	private:
		std::vector<int32_t> m_depth;	// 根からの頂点 v の深さ.
		int32_t m_mostDeep;				// 現在地までの一番の深さ.
		int32_t m_start;				// スタート地点の頂点.
		int32_t m_goal;					// ゴール地点の頂点.

		void init(std::vector<std::vector<int32_t>> const& MST, int32_t H, int32_t W);
		void dfs(std::vector<std::vector<int32_t>> const& MST, int32_t here, int32_t parent, int32_t d);
	};
}

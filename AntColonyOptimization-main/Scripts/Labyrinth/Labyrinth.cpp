#include "../../stdafx.h"
#include "Labyrinth.h"

namespace Scripts::Labyrinth
{
	TreeSource::TreeSource(int32_t H, int32_t W)
	{
		init(H, W);
	}

	void TreeSource::init(int32_t H, int32_t W)
	{
		m_h = H;	// 迷路の縦サイズ.
		m_w = W;	// 迷路の横サイズ.
		const size_t vertexNum = m_h * m_w;// 頂点数.
		const size_t edgeNum = m_h * (m_w - 1) + m_w * (m_h - 1);	// 格子状の辺の総数.
		m_source.assign(edgeNum, INF);
		srand((unsigned int)time(NULL));

		// データを詰める.
		int32_t num = 0;
		// 縦向きの辺.
		for (int32_t i = 0; i < m_w; i++)
		{
			for (int32_t k = 0; k < m_h - 1; k++)
			{
				// 符号判定のビットは使えないので 32-1=31bit が使える.
				m_source[num] = (std::rand() % RAND << COST);// 端点は 10bit ずつだから 10+10=20 だけ左にずらす.
				m_source[num] |= (k * m_w + i << VERTEX);
				m_source[num] |= (k + 1) * m_w + i;
				++num;
			}
		}
		// 横向きの辺.
		for (int32_t i = 0; i < m_h; i++)
		{
			for (int32_t k = 0; k < m_w - 1; k++)
			{
				m_source[num] = (std::rand() % RAND << COST);
				m_source[num] |= (i * m_w + k << VERTEX);
				m_source[num] |= i * m_w + k + 1;
				++num;
			}
		}
	}

	Kruskal::Kruskal(TreeSource& TS, int32_t H, int32_t W)
	{
		init(TS, H, W);
	}

	void Kruskal::init(TreeSource& TS, int32_t H, int32_t W)
	{
		const int32_t vertexNum = H * W;					// 頂点数.
		const int32_t edgeNum = H * (W - 1) + W * (H - 1);	// 格子状の辺の総数.
		m_mst.resize(vertexNum);

		// コストを位の大きい部分に入れたので、そのままソートしたらコストの昇順になる.
		std::sort(TS.m_source.begin(), TS.m_source.end());	// コストが小さい順にソート.
		UnionFind uf(vertexNum);
		for (int32_t ei = 0; ei < edgeNum; ei++)
		{
			int32_t va = TS.va(ei);
			int32_t vb = TS.vb(ei);
			if (!uf.same(va, vb))
			{
				uf.unite(va, vb);
				m_mst[va].push_back(vb);
				m_mst[vb].push_back(va);
			}
		}
		return;
	}

	UnionFind::UnionFind(int32_t n) : m_par(n), m_sizes(n, 1)
	{
		// 最初はすべてのデータ i がグループ i に存在するものとして初期化.
		for (int32_t i = 0; i < n; i++) m_par[i] = i;
	}

	// 根を張り替えながら再帰的に根ノードを探す.
	int32_t UnionFind::find(int32_t x)
	{
		if (x == m_par[x]) return x;
		return m_par[x] = find(m_par[x]);
	}

	void UnionFind::unite(int32_t x, int32_t y)
	{
		// データの根ノードを得る.
		x = find(x);
		y = find(y);

		// 既に同じ木に属しているならマージしない.
		if (x == y) return;

		// x の木が y の木よりも大きくなるようにする.
		if (m_sizes[x] < m_sizes[y]) std::swap(x, y);

		// x が y の親になるように連結する.
		m_par[y] = x;
		m_sizes[x] += m_sizes[y];
		// m_sizes[y] = 0;
		// m_sizes[y] は無意味な値となるので 0 を入れておいてもよい.
	}

	bool UnionFind::same(int32_t x, int32_t y)
	{
		return find(x) == find(y);
	}

	int32_t UnionFind::size(int32_t x)
	{
		return m_sizes[find(x)];
	}

	MakeLabyrinth::MakeLabyrinth(std::vector<std::vector<int32_t>> const& MST, const size_t H, const size_t W, const size_t start, const size_t goal)
	{
		init(MST, H, W, start, goal);
	}

	void MakeLabyrinth::init(std::vector<std::vector<int32_t>> const& MST, const size_t H, const size_t W, const size_t start, const size_t goal)
	{
		m_h = H;
		m_w = W;
		m_start = start;
		m_goal = goal;
		const size_t wall_h = m_h + (m_h - 1) + 2;	// 左右の壁の長さ. 上下の壁の分を含めた長さ.
		const size_t wall_w = m_w + (m_w - 1) + 2;	// 上下の壁の長さ.

		// 初め、壁で満たされている.
		m_labyrinth.assign(wall_h, std::vector<Type>(wall_w, Type::WALL));

		// 頂点部分を空白にする.
		for (size_t i = 1; i < wall_h; i += 2)
		{
			for (size_t k = 1; k < wall_w; k += 2)
			{
				m_labyrinth[i][k] = Type::PASSAGE;
			}
		}

		// MSTから空白部分を教えてもらう.
		int32_t height = 0;
		for (auto& vec : MST)
		{
			for (int32_t i : vec)
			{
				// 横 - に通路を作る.
				if (std::abs(height - i) == 1)
				{
					if (height < i)
					{
						m_labyrinth[1 + 2 * static_cast<size_t>(height / m_w)][1 + 2 * static_cast<size_t>(height % m_w) + 1] = Type::PASSAGE;// 外枠補正、間の壁補正がいる.
					}
					else
					{
						m_labyrinth[1 + 2 * static_cast<size_t>(i / m_w)][1 + 2 * static_cast<size_t>(i % m_w) + 1] = Type::PASSAGE;
					}
				}
				// 縦 | に通路を作る.
				else
				{
					if (height < i)
					{
						m_labyrinth[1 + 2 * static_cast<size_t>(height / m_w) + 1][1 + 2 * static_cast<size_t>(height % m_w)] = Type::PASSAGE;
					}
					else
					{
						m_labyrinth[1 + 2 * static_cast<size_t>(i / m_w) + 1][1 + 2 * static_cast<size_t>(i % m_w)] = Type::PASSAGE;
					}
				}
			}
			++height;
		}

		// スタート地点の登録.
		m_labyrinth = setCellType(m_start, Type::START, m_labyrinth, m_w);

		// ゴール地点の登録.
		m_labyrinth = setCellType(m_goal, Type::GOAL, m_labyrinth, m_w);
	}

	// 迷路の頂点を行列(壁と通路を含む)に変換する関数.
	// 行.
	size_t MakeLabyrinth::convertVertexIntoH(const size_t v, const size_t w)
	{
		if (w == 0) return 0;
		return 1 + 2 * static_cast<size_t>(v / w);
	}
	// 列.
	size_t MakeLabyrinth::convertVertexIntoW(const size_t v, const size_t w)
	{
		if (w == 0) return 0;
		return 1 + 2 * static_cast<size_t>(v % w);
	}

	// 指定の頂点に属性をつける.
	MakeLabyrinth::Labyrinth MakeLabyrinth::setCellType(const size_t v, const Type& type, const Labyrinth& labyrinth, const size_t w) const
	{
		Labyrinth after = labyrinth;
		size_t wallH = convertVertexIntoH(v, w);
		size_t wallW = convertVertexIntoW(v, w);
		after[wallH][wallW] = type;
		return after;
	}

	TreeDiamiter::TreeDiamiter(std::vector<std::vector<int32_t>> const& MST, int32_t H, int32_t W)
	{
		init(MST, H, W);
	}

	void TreeDiamiter::init(std::vector<std::vector<int32_t>> const& MST, int32_t H, int32_t W)
	{
		const int32_t vertexNum = H * W;	// 頂点数.
		m_mostDeep = -1;
		m_depth.assign(vertexNum, 0);
		dfs(MST, 0, -1, 0);			// 仮に頂点 0 を根とした所から一番遠い頂点を探す. そこをゴールとする.
		m_goal = m_start;			// 一旦 start に格納するから goal に移す.
		m_mostDeep = -1;
		m_depth.assign(vertexNum, 0);
		dfs(MST, m_goal, -1, 0);	// 決まった goal_v から一番遠い頂点を探す. そこをスタートとする.
	}

	void TreeDiamiter::dfs(std::vector<std::vector<int32_t>> const& MST, int32_t here, int32_t parent, int32_t d)
	{
		m_depth[here] = d;

		// here から行ける各頂点 next について.
		for (const auto& next : MST[here])
		{
			if (next == parent) continue; // next_v が親 parent_v だったらダメ.
			if (m_mostDeep < d)
			{
				m_mostDeep = d;
				m_start = next;
			}
			dfs(MST, next, here, d + 1); // d を 1 増やして子ノードへ.
		}
	}
}

#include "../../../stdafx.h"
#include "Ant.h"
#include "../../Graph/Graph.h"
#include "../Base/Entity.h"
#include "../Pheromone/Pheromone.h"

// メソッドの実体はここに記述する.
namespace Scripts::Entity
{
	// 初期生成時の処理内容はここに書く.
	//追加
	Ant::Context::Context(const Vec2& _pos, const ColorF& _color, const Scripts::Common::Node& _start, const Graph::Graph& _graph)
		: Entity::Context(_pos, _color)
		, start(_start)
		, Q(100.0)
		, graph(_graph)
	{
	}
	//追加終

	// 初期化.
	void Ant::init(const Entity::Context& ctx)
	{
		// Ant 独自の初期化内容はここに記述.
		if (auto pAntCtx = dynamic_cast<const Context*>(&ctx))
		{
			const size_t lh = pAntCtx->graph.labyrinth().size();
			const size_t lw = pAntCtx->graph.labyrinth()[0].size();

			m_pos = ctx.pos;
			m_color = ctx.color;

			//m_graph = pAntCtx->graph;
			m_Q = pAntCtx->Q;

			// 総移動距離を0で初期化
			m_weightSum = 0.0;

			// startIndexを使って開始ノードを取得
			m_currentNode = pAntCtx->start;

			// 全ノードを未訪問（false）で初期化する
			m_visited.clear();
			m_visited.resize(lh);
			for (auto& row : m_visited) row.assign(lw, false);

			// 開始ノードだけ訪問済み（true）にする
			m_visited[pAntCtx->start.h][pAntCtx->start.w] = true;

			// フェロモンテーブルをコピーして持っておく
			/*m_pheromones.clear();
			m_pheromones.resize(lh);
			for (auto& row : m_pheromones) row.resize(lw);
			for (int i = 0; i < lh; ++i)
			{
				for (int k = 0; k < lw; ++k)
				{
					m_pheromones[i][k] = pAntCtx->graph.pheromone(i, k);
				}
			}*/

			m_path.clear();
			m_reachedGoal = false;
		}
	}

	// 一サイクルで行う処理はこのメソッド内で完結させる.
	void Ant::update(Graph::Graph& graph)
	{
		// 未訪問のノードがまだあるか確認
		bool hasUnvisited = false;
		for (int h = 0; h < m_visited.size(); ++h)
		{
			for (int w = 0; w < m_visited[0].size(); ++w)
			{
				// 通路だけ通れる.
				if (graph.labyrinth()[h][w] == Labyrinth::MakeLabyrinth::Type::PASSAGE && !m_visited[h][w])
				{
					hasUnvisited = true; break;
				}
			}
		}

		if (hasUnvisited)
		{
			// ゴールに着いたらそれ以上は歩かない.
			Common::Node goal(
				Labyrinth::MakeLabyrinth::convertVertexIntoH(graph.goal(), graph.w()),
				Labyrinth::MakeLabyrinth::convertVertexIntoW(graph.goal(), graph.w())
			);

			// もうゴールに居る時.
			if (m_currentNode.h == goal.h && m_currentNode.w == goal.w)
			{
				m_reachedGoal = true;
				return;
			}

			++m_weightSum;

			// 次のノードを取得する
			m_nextNode = chooseNextNode(graph);

			// 目的地を訪問済みにする
			m_visited[m_nextNode.h][m_nextNode.w] = true;

			// 現在地を次のノードに更新する
			m_currentNode = m_nextNode;

			// 今ゴールに入った時.
			if (m_currentNode.h == goal.h && m_currentNode.w == goal.w)
			{
				m_reachedGoal = true;
			}

			// 移動したエッジにフェロモンをおく
			//deposit();

			m_path.push_back(m_currentNode);
		}
	}

	// 描画はこれを呼ぶとできるようにする.
	void Ant::draw() const
	{
		// 現在地に赤い円を描画する
		Circle(m_pos, 5).draw(m_color);
	}

	// 新規生成.
	Ant Ant::create(const Context& ctx)
	{
		Ant ant;
		ant.init(ctx);
		return ant;
	}

	// フェロモンを残す.
	Pheromone Ant::deposit()
	{
		// 分泌するフェロモン量を計算する
		Pheromone p = calculatePheromone();

		// 無向グラフなので両方向のエッジにフェロモンを加算する
		// 行き先のマスにあるフェロモンを見る.
		//m_pheromones[m_nextNode.h][m_nextNode.w].add(p.getAmount());

		// フェロモンの位置を設定する.
		p.setPos(m_pos);
		p.setCurrentNode(m_nextNode);

		return p;
	}

	// 次の頂点を決める.
	Scripts::Common::Node Ant::chooseNextNode(Graph::Graph& graph)
	{
		const int h = m_currentNode.h;
		const int w = m_currentNode.w;

		static const int dh[4] = { -1, 1, 0, 0 };
		static const int dw[4] = { 0, 0, -1, 1 };

		std::vector<Common::Node> candidates;
		std::vector<double> scores;

		Common::Node goal = Common::Node(
			Labyrinth::MakeLabyrinth::convertVertexIntoH(graph.goal(), graph.w()),
			Labyrinth::MakeLabyrinth::convertVertexIntoW(graph.goal(), graph.w())
		);;

		const double alpha = 1.0; // フェロモンの重み
		const double beta = 2.0; // ヒューリスティックの重み

		auto heuristic = [&](int nh, int nw)
			{
				int dist = std::abs(nh - static_cast<int>(goal.h)) + std::abs(nw - static_cast<int>(goal.w));
				return 1.0 / (dist + 1);
			};

		// まず未訪問ノードを優先
		for (int i = 0; i < 4; i++)
		{
			int nh = h + dh[i];
			int nw = w + dw[i];

			if (nh < 0 || nh >= m_visited.size()) continue;
			if (nw < 0 || nw >= m_visited[0].size()) continue;

			if (graph.labyrinth()[nh][nw] != Labyrinth::MakeLabyrinth::Type::PASSAGE) continue;

			if (!m_visited[nh][nw])
			{
				double tau = graph.pheromone(nh, nw).getAmount();
				double eta = heuristic(nh, nw);

				double score = pow(tau, alpha) * pow(eta, beta);

				candidates.emplace_back(nh, nw);
				scores.push_back(score);
			}
		}

		// 未訪問が無い場合 → 訪問済みも含めて候補にする（袋小路対策）
		if (candidates.empty())
		{
			for (int i = 0; i < 4; i++)
			{
				int nh = h + dh[i];
				int nw = w + dw[i];

				if (nh < 0 || nh >= m_visited.size()) continue;
				if (nw < 0 || nw >= m_visited[0].size()) continue;

				if (graph.labyrinth()[nh][nw] != Labyrinth::MakeLabyrinth::Type::PASSAGE) continue;

				double tau = graph.pheromone(nh, nw).getAmount();
				double eta = heuristic(nh, nw);

				double score = pow(tau, alpha) * pow(eta, beta);

				candidates.emplace_back(nh, nw);
				scores.push_back(score);
			}
		}

		if (candidates.empty()) return m_currentNode;

		double total = 0.0;
		for (double s : scores) total += s;

		// 全部 0 → 一様ランダム
		if (total <= 0.0)
		{
			int idx = Random(0, (int)candidates.size() - 1);
			return candidates[idx];
		}

		// ルーレット選択
		double r = Random(total);
		double cum = 0.0;

		for (int i = 0; i < candidates.size(); i++)
		{
			cum += scores[i];
			if (r <= cum)
				return candidates[i];
		}

		return candidates.back();
	}

	// 分泌するフェロモンの量を計算する （Δτ = Q / 総移動距離）
	Pheromone Ant::calculatePheromone() const
	{
		// 総移動距離が0以下の場合はフェロモンなし（ゼロ除算防止）
		if (m_weightSum <= 0.0) return Pheromone::create(Pheromone::Context(Vec2(0.0, 0.0), ColorF(0.0, 0.0, 0.0), 0.0, 0.8, m_nextNode));

		// Δτ = Q / L　移動距離が短いほどフェロモンが多くなる
		Pheromone p = Pheromone::create(Pheromone::Context(Vec2(0.0, 0.0), ColorF(0.0, 0.0, 0.0), 0.0, 0.8, m_nextNode));

		double amount = m_Q / m_weightSum;
		// ゴールについてたら強化する.
		if (m_reachedGoal) amount *= 1.5;
		p.setAmount(amount);
		return p;
	}
}

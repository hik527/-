#include "../../stdafx.h"
#include "ACOController.h"
#include "../Labyrinth/Labyrinth.h"
#include "../Entity/Ant/Ant.h"
#include "../Entity/Pheromone/Pheromone.h"

// メソッドの実体はここに記述する.
namespace Scripts::Controller
{
	// 初期生成時の処理内容はここに書く.
	Context::Context(const uint32 N, const double rate, const double amount, const int32_t _h, const int32_t _w)
	{
		spawnAntsNum = N;
		evaporationRate = rate;
		initialPheromoneAmount = amount;
		h = _h;
		w = _w;
	}

	// 初期生成時の処理内容はここに書く.
	ACOController::ACOController(const Context& ctx)
		: m_spawnAntsNum(ctx.spawnAntsNum)
		, m_evaporationRate(ctx.evaporationRate)
		, m_initialPheromoneAmount(ctx.initialPheromoneAmount)
		, m_h(ctx.h)
		, m_w(ctx.w)
	{
		m_cycle = 0;
		init();
	}

	// サイクルで行う処理はこのメソッド内で完結させる.
	void ACOController::update()
	{
		m_ants.clear();
		m_ants = spawnAnts();
		updateAnts(m_ants);
		m_ants = setAntsNextPos(m_ants);
		auto bestAnt = findBestAnt(m_ants);
		evaporate();
		addPheromone(m_graph, bestAnt);// 最良アリの経路にのみ追加.
	}

	// 描画はこれを呼ぶとできるようにする.
	void ACOController::draw() const
	{
		// 迷路の描画.
		drawLabyrinth(m_graph.labyrinth());

		// フェロモンの描画.
		for (const auto& pheromone : m_graph.pheromones())
		{
			for (const auto& it : pheromone)
			{
				it.draw();
			}
		}

		// アリの描画.
		for (const auto& it : m_ants)
		{
			it.draw();
		}
	}

	void ACOController::init()
	{
		// 最小全域木の作成.
		Labyrinth::TreeSource source(m_h, m_w);
		Labyrinth::Kruskal kruskal(source, source.h(), source.w());

		// 直径を開始点と到達点とする.
		Labyrinth::TreeDiamiter diamiter(kruskal.mst(), source.h(), source.w());

		// 迷路の作成.
		Labyrinth::MakeLabyrinth labyrinth(kruskal.mst(), source.h(), source.w(), diamiter.start(), diamiter.goal());

		// 初期化.
		Graph::Graph::Context graphCtx(m_initialPheromoneAmount, m_evaporationRate, diamiter.start(), diamiter.goal(), labyrinth.labyrinth(), m_w);
		m_graph.init(graphCtx);
	}

	void ACOController::updateAnts(std::vector<Entity::Ant>& ants)
	{
		Common::Node goal(
			Labyrinth::MakeLabyrinth::convertVertexIntoH(m_graph.goal(), m_w),
			Labyrinth::MakeLabyrinth::convertVertexIntoW(m_graph.goal(), m_w)
		);

		const int maxSteps = 32; // 迷路サイズに応じて調整.

		for (auto& ant : ants)
		{
			int steps = 0;
			while ((ant.currentNode().h != goal.h || ant.currentNode().w != goal.w) && steps < maxSteps)
			{
				ant.update(m_graph);
				++steps;
			}
		}
	}

	std::vector<Entity::Ant> ACOController::spawnAnts() const
	{
		const size_t h = Labyrinth::MakeLabyrinth::convertVertexIntoH(m_graph.start(), m_w);	// 迷路にする前の行数を使用.
		const size_t w = Labyrinth::MakeLabyrinth::convertVertexIntoW(m_graph.start(), m_w);	// 迷路にする前の列数を使用.
		const double Length = Common::LENGTH;

		std::vector<Entity::Ant> ants;
		ants.reserve(m_spawnAntsNum);

		Scripts::Common::Node node(h, w);
		Vec2 currentPos = Common::convertNodeIntoPos(node, Length);
		Entity::Ant::Context antCtx(currentPos, Entity::Ant::AntColor, node, m_graph);
		for (int i = 0; i < m_spawnAntsNum; ++i)
		{
			ants.emplace_back(Entity::Ant::create(antCtx));
		}
		return ants;
	}

	Entity::Ant ACOController::findBestAnt(std::vector<Entity::Ant> const& ants) const
	{
		Entity::Ant best = ants[0];
		for (auto& ant : ants)
		{
			if (ant.weightSum() < best.weightSum())
			{
				best = ant;
			}
		}
		return best;
	}

	void ACOController::evaporate()
	{
		m_graph.evaporate();
	}

	void ACOController::addPheromone(Graph::Graph& graph, const Entity::Ant& ant)
	{
		for (auto& node : ant.path())
		{
			graph.addPheromone(node, ant);
		}
	}

	void ACOController::displayPheromones(const Font& font) const
	{
		const size_t h = m_graph.pheromones().size();
		const size_t w = m_graph.pheromones()[0].size();
		for (size_t y = 0; y < h; ++y)
		{
			for (size_t x = 0; x < w; ++x)
			{
				const double amount = m_graph.pheromone(y, x).getAmount();
				const String text = U"{:.2f}"_fmt(amount);

				const Vec2 pos{
					600 + x * 40,  // 横方向の間隔.
					20 + y * 20   // 縦方向の間隔.
				};
				font(text).draw(pos, Palette::Black);
			}
		}
	}

	// 迷路の描画.
	void ACOController::drawLabyrinth(const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth) const
	{
		auto f = [](const Labyrinth::MakeLabyrinth::Type type)->ColorF
			{
				if (type == Labyrinth::MakeLabyrinth::Type::WALL)
				{
					return s3d::Palette::Black;
				}
				else if (type == Labyrinth::MakeLabyrinth::Type::START)
				{
					return s3d::Palette::Blue;
				}
				else if (type == Labyrinth::MakeLabyrinth::Type::GOAL)
				{
					return s3d::Palette::Red;
				}
				return s3d::Palette::White;// Type::PASSAGE.
			};

		auto medianPheromone = [](const Graph::Graph& graph)->double
			{
				std::vector<double> vals;
				vals.reserve(graph.pheromones().size() * graph.pheromones()[0].size());

				for (const auto& row : graph.pheromones())
				{
					for (const auto& p : row)
					{
						double v = p.getAmount();
						if (v > 0.0)   // 0 を除外.
						{
							vals.push_back(v);
						}
					}
				}

				if (vals.empty()) return 0.1;  // 全部 0 のときの fallback.

				std::sort(vals.begin(), vals.end());

				// 中央値.
				double med = vals[vals.size() / 2];
				return (med <= 0.0) ? 0.1 : med;
			};


		const size_t H = labyrinth.size();
		const size_t W = labyrinth[0].size();
		const double Length = Common::LENGTH;
		const size_t RectIdx = 0;
		const size_t ColorIdx = 1;
		const double med = medianPheromone(m_graph);
		std::vector<std::tuple<RectF, ColorF>> blocks;
		for (size_t h=0;h<H;++h)
		{
			for (size_t w = 0; w < W; ++w)
			{
				Vec2 center = Common::convertNodeIntoPos(Common::Node(h, w), Length);
				RectF rect = RectF(Arg::center(center), Length, Length);
				ColorF color = f((labyrinth[h][w]));
				if (labyrinth[h][w] == Labyrinth::MakeLabyrinth::Type::PASSAGE)
				{
					double shade = m_graph.pheromones()[h][w].getAmount() / med;
					color.a = std::min(shade, 1.0);
				}
				else
				{
					color.a = 1.0;
				}
				blocks.push_back(std::make_tuple(rect, color));
			}
		}

		for (const auto& it : blocks) std::get<RectIdx>(it).draw(std::get<ColorIdx>(it));
	}

	// アリの移動先の描画座標を取得.
	std::vector<Entity::Ant> ACOController::setAntsNextPos(std::vector<Entity::Ant> const& ants) const
	{
		const double Length = Common::LENGTH;
		std::vector<Entity::Ant> after = ants;
		for (auto& it : after)
		{
			it.setPos(Common::convertNodeIntoPos(it.nextNode(), Length));
		}
		return after;
	}
}

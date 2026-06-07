#include "../../stdafx.h"
#include "Graph.h"
#include "../Entity/Pheromone/Pheromone.h"
#include "../Entity/Ant/Ant.h"
#include "../Labyrinth/Labyrinth.h"

// メソッドの実体はここに記述する.
namespace Scripts::Graph
{
	// 初期生成時の処理内容はここに書く.
	Graph::Context::Context(const double _pheromoneAmount, const double _evaporationRate, const int32_t _start, const int32_t _goal, const Labyrinth::MakeLabyrinth::Labyrinth& _labyrinth, const size_t _w)
	{
		pheromoneAmount = _pheromoneAmount;
		evaporationRate = _evaporationRate;
		start = _start;
		goal = _goal;
		labyrinth = _labyrinth;
		w = _w;
	}

	// 初期化.
	void Graph::init(const Context& ctx)
	{
		initPheromones(ctx.labyrinth, ctx.pheromoneAmount, ctx.evaporationRate);
		m_start = ctx.start;
		m_goal = ctx.goal;
		m_labyrinth.clear();
		m_labyrinth = ctx.labyrinth;
		m_w = ctx.w;
	}

	// 頂点間の距離（重み）を決定する.
	double Graph::decideWeight()
	{
		return 0.0;
	}

	// ヒューリスティック値を求める.
	double Graph::calculateHeuristic()
	{
		return 0.0;
	}

	void Graph::evaporate()
	{
		for (auto& pheromone : m_pheromones)
		{
			for (auto& it : pheromone)
			{
				it.update(*this);
			}
		}
	}

	void Graph::addPheromone(const Common::Node& next, const Entity::Ant& ant)
	{
		const double delta = ant.calculatePheromone().getAmount();
		m_pheromones[next.h][next.w].add(delta);
	}

	void Graph::initPheromones(const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth, const double pheromone, const double rate)
	{
		const size_t h = labyrinth.size();
		const size_t w = labyrinth[0].size();
		m_pheromones.clear();
		m_pheromones.resize(h);
		for (auto& row : m_pheromones) row.resize(w);
		for (int i = 0; i < h; ++i)
		{
			for (int k = 0; k < w; ++k)
			{
				// 通路にだけフェロモンを置く.
				if (labyrinth[i][k] == Labyrinth::MakeLabyrinth::Type::PASSAGE)
				{
					m_pheromones[i][k] = Entity::Pheromone::create(Entity::Pheromone::Context(Vec2(0.0, 0.0), ColorF(0.0, 0.0, 0.0), pheromone, rate, Common::Node(0, 0)));
				}
				else
				{
					m_pheromones[i][k] = Entity::Pheromone::create(Entity::Pheromone::Context(Vec2(0.0, 0.0), ColorF(0.0, 0.0, 0.0), 0.0, rate, Common::Node(0, 0)));
				}
			}
		}
	}
}

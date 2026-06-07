#pragma once
#include "../Entity/Pheromone/Pheromone.h"
#include "../Common/Common.h"
#include "../Labyrinth/Labyrinth.h"
namespace Scripts::Entity
{
	class Entity;
	class Ant;
}

namespace Scripts::Graph
{
	// 探索するグラフクラス.
	class Graph
	{
	public:
		// Graph を生成する時の引数の受け皿.
		class Context
		{
		public:
			explicit Context(const double pheromoneAmount, const double evaporationRate, const int32_t start, const int32_t goal, const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth, const size_t w);
			~Context() = default;

			double pheromoneAmount;
			double evaporationRate;
			int32_t start;
			int32_t goal;
			Labyrinth::MakeLabyrinth::Labyrinth labyrinth;
			size_t w;
		};

		explicit Graph() = default;
		~Graph() = default;

		// 初期化.
		void init(const Context& ctx);

		// 頂点間の距離（重み）を決定する.
		double decideWeight();

		// ヒューリスティック値を求める.
		double calculateHeuristic();

		// フェロモンを蒸発させる.
		void evaporate();

		void addPheromone(const Common::Node& next, const Entity::Ant& ant);

		// ゲッター関数.
		const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth() const { return m_labyrinth; }
		const std::vector<std::vector<Entity::Pheromone>>& pheromones() const { return m_pheromones; }
		const Entity::Pheromone& pheromone(size_t h, size_t w) const { return m_pheromones[h][w]; }
		const int32_t start() const { return m_start; }
		const int32_t goal() const { return m_goal; }
		const size_t w() const { return m_w; }

	private:
		std::vector<std::vector<Entity::Pheromone>> m_pheromones;	// 頂点間のフェロモン量.
		Labyrinth::MakeLabyrinth::Labyrinth m_labyrinth;			// 迷路.
		int32_t m_start;	// 開始点.
		int32_t m_goal;		// 到達点.
		size_t m_w;

		void initPheromones(const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth, const double pheromone, const double rate);
	};
}

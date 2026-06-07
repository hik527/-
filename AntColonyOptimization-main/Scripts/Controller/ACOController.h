#pragma once
#include "../Graph/Graph.h"
#include "../Common/Common.h"
namespace Scripts::Entity
{
	class Entity;
	class Ant;
	class Pheromone;
}

namespace Scripts::Controller
{
	// ACOController を生成する時の引数の受け皿.
	class Context
	{
	public:
		explicit Context(const uint32 N, const double rate, const double amount, const int32_t _h, const int32_t _w);
		~Context() = default;

		uint32 spawnAntsNum;			// 出現させるアリの上限数.
		double evaporationRate;			// フェロモンの蒸発率.
		double initialPheromoneAmount;	// フェロモンの初期値.
		int32_t h;						// 行数.
		int32_t w;						// 列数.
	};

	// アリコロニー最適化アルゴリズムを指揮するクラス.
	class ACOController
	{
	public:
		// 初期生成時の処理内容はここに書く.
		explicit ACOController(const Context& ctx);
		~ACOController() = default;

		// 一サイクルで行う処理はこのメソッド内で完結させる.
		void update();

		// 描画はこれを呼ぶとできるようにする.
		void draw() const;

		// ゲッター関数.
		const uint32 spawnAntsNum() const { return m_spawnAntsNum; }
		const double evaporationRate() const { return m_evaporationRate; }
		const double initialPheromoneAmount() const { return m_initialPheromoneAmount; }
		const uint32 cycle() const { return m_cycle; }
		const Graph::Graph& graph() const { return m_graph; }

		void displayPheromones(const Font& font) const;

	private:
		uint32 m_spawnAntsNum;				// 出現させるアリの上限数.
		double m_evaporationRate;			// フェロモンの蒸発率.
		double m_initialPheromoneAmount;	// フェロモンの初期値.
		int32_t m_h;						// 行数（迷路にする前）.
		int32_t m_w;						// 列数（迷路にする前）.
		uint32 m_cycle;						// 現在のサイクル数.
		Graph::Graph m_graph;				// グラフ.
		std::vector<Entity::Ant> m_ants;	// アリ.

		void init();															// 初期化.
		std::vector<Entity::Ant> spawnAnts() const;								// アリの生成.
		void updateAnts(std::vector<Entity::Ant>& ants);					// アリの巡回路生成.
		Entity::Ant findBestAnt(std::vector<Entity::Ant> const& ants) const;	// 最良アリを探す.
		void evaporate();														// フェロモンの蒸発.
		void addPheromone(Graph::Graph& graph, const Entity::Ant& ant);			// 経路にフェロモンを追加.

		void drawLabyrinth(const Labyrinth::MakeLabyrinth::Labyrinth& labyrinth) const;	// 迷路の描画.

		//std::vector<Entity::Ant> setAntsCurrentPos(std::vector<Entity::Ant> const& ants) const;	// アリの今いる描画座標を取得.
		std::vector<Entity::Ant> setAntsNextPos(std::vector<Entity::Ant> const& ants) const;	// アリの移動先の描画座標を取得.
	};
}

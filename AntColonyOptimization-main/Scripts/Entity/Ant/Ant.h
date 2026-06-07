#pragma once
#include "../Base/Entity.h"
#include "../../Graph/Graph.h"
#include "../../Common/Common.h"
#include "../../Labyrinth/Labyrinth.h"

namespace Scripts::Entity
{
	class Pheromone;
}

namespace Scripts::Entity
{
	// アリクラス.
	class Ant : public Entity
	{
	public:
		// Ant を生成する時の引数の受け皿.
		class Context : public Entity::Context
		{
		public:
			//追加
			explicit Context(const Vec2& _pos, const ColorF& _color, const Scripts::Common::Node& _start, const Graph::Graph& _graph);
			~Context() = default;

			Scripts::Common::Node start;	// 開始ノード.
			double Q;						// フェロモン定数
			Graph::Graph graph;
			//追加終
		};

		static constexpr ColorF AntColor = s3d::Palette::Black;

		explicit Ant() = default;
		~Ant() = default;

		// 一サイクルで行う処理はこのメソッド内で完結させる.
		void update(Graph::Graph& graph) override;

		// 描画はこれを呼ぶとできるようにする.
		void draw() const override;

		// 新規生成.
		static Ant create(const Context& ctx);

		// 分泌するフェロモンの量を計算する.
		Pheromone calculatePheromone() const;

		// ゲッター関数.
		const Common::Node& currentNode() const { return m_currentNode; }
		const Common::Node& nextNode() const { return m_nextNode; }
		const double weightSum() const { return m_weightSum; }
		const std::vector<Common::Node>& path() const { return m_path; }

	private:
		std::vector<std::vector<bool>> m_visited;	// 訪れた頂点か.
		Common::Node m_currentNode;		// 現在いる頂点.
		Common::Node m_nextNode;		// 次に行く頂点.
		double m_weightSum;				// 総移動距離（総コスト）.
		std::vector<Common::Node> m_path;
		bool m_reachedGoal = false;

		//追加
		double m_Q;				// フェロモン定数
		//Graph::Graph& m_graph;	// グラフ

		// 初期化.
		void init(const Entity::Context& ctx) override;

		// 移動したエッジにフェロモンをおく
		Pheromone deposit();  // graphなしに変更できてるか

		// フェロモンテーブルのコピー
		// Graph::pheromones()がconstなので書き込み用にコピーして持つ
		//std::vector<std::vector<Pheromone>> m_pheromones;
		//追加終

		// 次に移動するノードのインデックスを決める
		// フェロモンと距離をもとにルーレット選択で決定する
		Common::Node chooseNextNode(Graph::Graph& graph);
	};
}

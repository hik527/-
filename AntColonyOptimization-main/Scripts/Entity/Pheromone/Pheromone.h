#pragma once
#include "../Base/Entity.h"
#include "../../Common/Common.h"
namespace Scripts::Graph
{
	class Graph;
}

namespace Scripts::Entity
{
	// フェロモンクラス.
	class Pheromone : public Entity
	{
	public:
		// Pheromone を生成する時の引数の受け皿.
		class Context : public Entity::Context
		{
		public:
			explicit Context(Vec2 _v, const ColorF& _color, double Strength, double DecreaseRate, const Common::Node& node);
			~Context() = default;

			double Strength;
			double DecreaseRate;
			Common::Node node;
		};

		explicit Pheromone() = default;
		~Pheromone() = default;

		// 一サイクルで行う処理はこのメソッド内で完結させる.
		void update(Graph::Graph& graph) override;

		// 描画はこれを呼ぶとできるようにする.
		void draw() const override;

		// 新規生成.
		static Pheromone create(const Context& ctx);

		//ゲッター関数
		double getAmount() const;
		Vec2 getPos() const;
		double getDecayRate() const;
		const Common::Node& currentNode() const { return m_currentNode; }

		//セット関数
		void setAmount(double amount);
		void setPos(Vec2 pos);
		void setDecayRate(double decayRate);
		void setCurrentNode(const Common::Node& node) { m_currentNode = node; }

		//フェロモンがどれだけ追加されるかを蓄積
		void add(double delta);

	private:
		Vec2 m_pos;					//位置
		Common::Node m_currentNode;	// 迷路座標.
		double m_amount;			// フェロモンの量.
		double m_decayRate;			//減衰率
		double m_pendingAdd = 0.0;	// .
		// 初期化.
		void init(const Entity::Context& ctx) override;
		// 蒸発メソッド.
		void evaporation();
	};
}

#pragma once
#include "../Base/Entity.h"
#include "../../Common/Common.h"
#include "../../Labyrinth/Labyrinth.h"
namespace Scripts::Graph
{
	class Graph;
}
namespace Scripts::Entity
{
	class Ant;
}

namespace Scripts::Entity
{
	// アリの巣.
	class Colony : public Entity
	{
	public:
		static constexpr double SpawnCoolTime = 1.0;	// アリの出現頻度.
		double accumulatedTime = 0.0;

		// Colony を生成する時の引数の受け皿.
		class Context : public Entity::Context
		{
		public:
			explicit Context(const Vec2& _pos, const ColorF& _color, const uint32 _currentAntsNum, const Scripts::Common::Node& _node);
			~Context() = default;

			uint32 currentAntsNum;
			Scripts::Common::Node node;
		};

		explicit Colony() = default;
		~Colony() = default;

		// 一サイクルで行う処理はこのメソッド内で完結させる.
		void update(Graph::Graph& graph) override;

		// 描画はこれを呼ぶとできるようにする.
		void draw() const override;

		// 新規生成.
		static Colony create(const Context& ctx);

	private:
		uint32 m_currentAntsNum;		// 現在出現しているアリの数.
		Scripts::Common::Node m_here;	// 巣の位置.

		// 初期化.
		void init(const Entity::Context& ctx) override;

		// アリを出現させる.
		Ant spawnAnt(const Graph::Graph& graph);
	};
}

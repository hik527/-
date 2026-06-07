#include "../../../stdafx.h"
#include "Colony.h"
#include "../../Graph/Graph.h"
#include "../Ant/Ant.h"

// メソッドの実体はここに記述する.
namespace Scripts::Entity
{
	// 初期生成時の処理内容はここに書く.
	Colony::Context::Context(const Vec2& _pos, const ColorF& _color, const uint32 _currentAntsNum, const Scripts::Common::Node& _node)
		: Entity::Context(_pos, Palette::Brown)
	{
		currentAntsNum = _currentAntsNum;
		node = _node;
	}

	// 初期化.
	void Colony::init(const Entity::Context& ctx)
	{
		// Colony 独自の初期化内容はここに記述.
		if (auto pColonyCtx = dynamic_cast<const Context*>(&ctx))
		{
			m_here = pColonyCtx->node;
		}
	}

	// 一サイクルで行う処理はこのメソッド内で完結させる.
	void Colony::update(Graph::Graph& graph)
	{
		const double deltaTime = Scene::DeltaTime();
		accumulatedTime += deltaTime;
		if (SpawnCoolTime < accumulatedTime)
		{
			++m_currentAntsNum;
			accumulatedTime -= SpawnCoolTime;
		}
	}

	// 描画はこれを呼ぶとできるようにする.
	void Colony::draw() const {

		Circle{ m_pos, 15 }.draw(m_color);
	}

	// 新規生成.
	Colony Colony::create(const Context& ctx)
	{
		Colony colony;
		colony.init(ctx);
		return colony;
	}

	// アリを出現させる.
	Ant Colony::spawnAnt(const Graph::Graph& graph)
	{
		const size_t lw = graph.labyrinth()[0].size();
		const size_t h = Labyrinth::MakeLabyrinth::convertVertexIntoH(graph.start(), lw);
		const size_t w = Labyrinth::MakeLabyrinth::convertVertexIntoW(graph.goal(), lw);
		Scripts::Common::Node node(h, w);
		Ant::Context ctx(Vec2(0.0, 0.0), ColorF(0.0, 0.0, 0.0), node, graph);
		return Ant::create(ctx);
	}
}

#include "../../../stdafx.h"
#include "Pheromone.h"
#include "../../Graph/Graph.h"

// メソッドの実体はここに記述する.
namespace Scripts::Entity
{
	// 初期生成時の処理内容はここに書く.
	Pheromone::Context::Context(Vec2 _v, const ColorF& _color, double _Strength, double _DecreaseRate, const Common::Node& _node)
		: Entity::Context(_v, _color)
	{
		Strength = _Strength;
		DecreaseRate = _DecreaseRate;
		node = _node;
	}

	// 初期化.
	void Pheromone::init(const Entity::Context& ctx)
	{
		// Pheromone 独自の初期化内容はここに記述.
		if (auto pPheromoneCtx = dynamic_cast<const Context*>(&ctx))
		{
			m_amount = pPheromoneCtx->Strength; //初期のフェロモンの量 
			m_decayRate = pPheromoneCtx->DecreaseRate; //蒸発率
			m_pos = pPheromoneCtx->pos;					//位置
			m_currentNode = pPheromoneCtx->node;	// 迷路座標.
			m_pendingAdd = 0.0;	// .
		}
	}

	// 一サイクルで行う処理はこのメソッド内で完結させる.
	void Pheromone::update(Graph::Graph& graph) {
		evaporation();

		m_amount += m_pendingAdd; //追加されたフェロモンを加算

		m_pendingAdd = 0.0; //追加量のリセット
	}

	// 描画はこれを呼ぶとできるようにする.
	void Pheromone::draw() const {
		if (m_amount <= 0.0) return;

		Circle{ m_pos, 3 }.draw(ColorF(0.2, 0.0, 1.0, Min(m_amount, 1.0)));
	}

	// 新規生成.
	Pheromone Pheromone::create(const Context& ctx)
	{
		Pheromone pheromone;
		pheromone.init(ctx);
		return pheromone;
	}

	// 蒸発メソッド.
	void Pheromone::evaporation() {

		m_amount *= (1.0 - m_decayRate);

		if (m_amount < 0.01)
		{
			m_amount = 0.0;
		}

	}

	//フェロモンをためておく
	void Pheromone::add(double delta) {
		m_pendingAdd += delta;
	}

	//フェロモン量を返す
	double Pheromone::getAmount() const {
		return m_amount;
	}

	//位置を返す
	Vec2 Pheromone::getPos() const {
		return m_pos;
	}


	//減衰率を返す
	double Pheromone::getDecayRate() const {
		return m_decayRate;
	}

	//フェロモン量のセット
	void Pheromone::setAmount(double amount) {
		m_amount = amount;
	}

	//位置のセット
	void Pheromone::setPos(Vec2 pos) {
		m_pos = pos;
	}

	//減衰率のセット
	void Pheromone::setDecayRate(double decayRate) {
		m_decayRate = decayRate;
	}
}

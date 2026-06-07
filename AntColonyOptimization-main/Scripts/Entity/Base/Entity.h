#pragma once

namespace Scripts::Graph
{
	class Graph;
}

namespace Scripts::Entity
{
	// 独立したオブジェクトの親クラス.
	class Entity
	{
	public:
		// Entity を生成する時の引数の受け皿.
		class Context
		{
		public:
			explicit Context(const Vec2& _pos, const ColorF& _color);
			virtual ~Context() = default;

			Vec2 pos;		// 中心座標.
			ColorF color;	// 色.
		};

		explicit Entity() = default;
		virtual ~Entity() = default;

		// 一サイクルで行う処理はこのメソッド内で完結させる.
		virtual void update(Graph::Graph& graph) = 0;

		// 描画はこれを呼ぶとできるようにする.
		virtual void draw() const = 0;

		// セッター関数.
		void setPos(const Vec2& pos) { m_pos = pos; }

	protected:
		Vec2 m_pos;		// 生成位置.
		ColorF m_color;	// オブジェクトの色.

		// 初期化.
		virtual void init(const Context& ctx) = 0;
	};
}

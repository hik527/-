#include "../../stdafx.h"
#include "Stage.h"

// メソッドの実体はここに記述する.
namespace Scripts::Stage
{
	// 初期生成時の処理内容はここに書く.
	Stage::Context::Context(ColorF _color) {
		color = _color;
	}

	// 初期生成時の処理内容はここに書く.
	Stage::Stage(const Context& ctx) {
		m_color = ctx.color;
	}

	// これを呼ぶだけで背景が描画される.
	void Stage::draw() const {
		Scene::SetBackground(m_color);
	}
}

#pragma once

namespace Scripts::Stage
{
	// 画面背景等を管理するクラス.
	class Stage
	{
	public:
		// Stage を生成する時の引数の受け皿.
		class Context
		{
		public:
			explicit Context(ColorF color);
			~Context() = default;

			ColorF color;
		};

		// 初期生成時の処理内容はここに書く.
		explicit Stage(const Context& ctx);

		// これを呼ぶだけで背景が描画される.
		void draw() const;

	private:
		ColorF m_color;	// 背景色.
	};
}

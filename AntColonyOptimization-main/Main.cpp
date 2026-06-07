# include <Siv3D.hpp> // Siv3D v0.6.16
#include "Scripts/Controller/ACOController.h"
#include "Scripts/Entity/Ant/Ant.h"
#include "Scripts/Entity/Base/Entity.h"
#include "Scripts/Entity/Colony/Colony.h"
#include "Scripts/Entity/Pheromone/Pheromone.h"
#include "Scripts/Events/Event.h"
#include "Scripts/Events/EventContext.h"
#include "Scripts/Events/EventHub.h"
#include "Scripts/Graph/Graph.h"
#include "Scripts/Stage/Stage.h"

using namespace Scripts;

void Main()
{
	// 画面設定.
	// 大きさ.
	const int width = 1200;
	const int height = 600;
	Window::Resize(width, height);
	// モード.
	Scene::SetResizeMode(ResizeMode::Virtual);
	// ウィンドウの枠を非表示にする.
	//Window::SetStyle(WindowStyle::Frameless);	// エスケープキー（ESC）でゲームを終了できるから、右上のバツが押せなくても平気.

	// 背景設定.
	ColorF backgroundColor(0.4, 0.4, 0.4);
	std::unique_ptr<Stage::Stage> pStage = std::make_unique<Stage::Stage>(Stage::Stage::Context(backgroundColor));

	// ACO の準備.
	Controller::Context acoControllerCtx = Controller::Context(32, 0.4, 1.0, 4, 4);
	std::unique_ptr<Controller::ACOController> pController = std::make_unique<Controller::ACOController>(acoControllerCtx);

	const Font font{ 16 };

	while (System::Update())
	{
		/*	実行	***************************************************************************************************/

		pController->update();

		/**************************************************************************************************************/

		/*	描画	***************************************************************************************************/

		pStage->draw();
		pController->draw();
		pController->displayPheromones(font);

		/**************************************************************************************************************/
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//

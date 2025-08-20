#include "stdafx.h"
#include "GameOver.h"
#include "Player.h"
#include "Object.h"
#include "Game.h"
#include "Title.h"
GameOver::GameOver()
{
	
}

GameOver::~GameOver()
{

}

bool  GameOver::Start()
{
	//ゲームオーバーの画面を読み込む
	spriteRender.Init("Assets/Suprite/GameOver.dds",1920.0f, 1080.0f);
	return true;
}

void GameOver::Update()
{
	

	if (g_pad[0]->IsTrigger(enButtonA) )
		{
	
		NewGO<Title>(0, "title");
		isDeleteRequested = true;
		
		}

	//削除リクエストが来ている場合に、このオブジェクト自身を削除する
	if (isDeleteRequested)
	{
		DeleteGO(this);
	}
}


void GameOver::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
}
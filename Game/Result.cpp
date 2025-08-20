#include "stdafx.h"
#include "Result.h"
#include"Title.h"
#include"Player.h"
#include"Game.h"
Result::Result()
{
//リザルトのスプライトを読み込む
m_resultspriteRender.Init("Assets/Suprite/GameClear.Result.dds", 1920.0f, 1080.0f);

}




Result::~Result()
{

}


void Result::InitResult(int starCount)
{
	m_starCount = starCount;
}
void Result::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		//タイトルのオブジェクトを作る
		NewGO<Title>(0, "Title");
		isDeleteRequested = true;
	}
	//削除リクエストが来ている場合に、このオブジェクト自身を削除する
	if (isDeleteRequested)//このオブジェクトが削除を要求されたかどうか」を判定し、削除を実行する処理
	{
		DeleteGO(this);
	}
    wchar_t text[256];  
    swprintf_s(text, L"集めたスターの数: %d",m_starCount);
    m_resultfontRender.SetText(text);
	m_resultfontRender.SetPosition({ -200.0f,100.0f,0.0f });
	m_resultfontRender.SetColor(g_vec4White);
}




void Result::Render(RenderContext& rc)
{
	m_resultspriteRender.Draw(rc);
	m_resultfontRender.Draw(rc);
}


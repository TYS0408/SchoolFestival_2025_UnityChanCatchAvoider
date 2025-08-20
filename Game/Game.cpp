#include "stdafx.h"
#include "Game.h"
#include "BackGround.h"
#include "Player.h"
#include "GameCamera.h"
#include "Object.h"
#include "Star.h"
#include "Title.h"
#include "GameOver.h"
#include"Result.h"
#include"sound/SoundEngine.h"
using namespace std;
Game::Game()
{
	
}

bool Game::Start()
{
	//プレイヤーのオブジェクトを作る。
	m_player = NewGO<Player>(0,"player"); //()の中の文字を定義するときは大文字、小文字の区別をちゃんとする 
	m_player->SetControlEnabled(false);
	m_countDownFontRender.SetScale(2.0f); //文字の大きさ
	m_countDownFontRender.SetPosition(Vector3(0.0f, 200.0f, 0.0f));//文字の位置
	//背景のオブジェクトを作る
	backGround = NewGO<BackGround>(0,"BackGround");
	//ゲームカメラオブジェクトを作る。
	gamecamera = NewGO<GameCamera>(0,"gamecamera");
	//Starオブジェクトを作る。
	//MakeStar({ 100.0f,0.0f,0.0f });
	///MakeStar({ -100.0f,0.0f,0.0f });
	//つららのオブジェクトを作る
	//MakeObject({ 0.0f,300.0f,0.0f });

	g_soundEngine->ResistWaveFileBank(0,"Assets/BGM/GameBGM4.wav");
	bgm = NewGO<SoundSource>(0);
	bgm->Init(0);
	bgm->Play(true);
	return true;

}

Game::~Game()
{
	////つららのオブジェクトを削除
	//for (Object* object : m_objects)←これはデリートしたものをもう一度デリートしようとしていたためエラーが起きていた。
	//{
	//	//if (object != nullptr)
	//	//{
	//	DeleteGO(object);
	//	//}
	//}

	//foreach 今のリストにあるものを確実にデリートする
	auto oList = FindGOs<Object>("object");
	//↑oList に入っているすべての Object*（ポインタ）に対して、DeleteGO(obj); を実行。
	//DeleteGO(obj) は、ゲームエンジンが用意しているゲームオブジェクトの削除命令。
	// //これにより、Object 型のオブジェクトがすべて削除される。
	for (auto* obj : oList) {
		DeleteGO(obj);
	}

	for (auto* obj : FindGOs<Star>("star")) {
		DeleteGO(obj);
	}
	m_objects.clear(); //全てのオブジェクトを削除

	m_stars.clear();

	//プレイヤーを削除
	DeleteGO(m_player);
	//背景を削除
	DeleteGO(backGround);
	//ゲームカメラを削除
	DeleteGO(gamecamera);
	//BGMを削除
	DeleteGO(bgm);

	}

//星を一つの変数に入れる関数
void Game::MakeStar(const Vector3& pos)
{
	Star* star = NewGO<Star>(0, "star");
	star->m_position = pos;
	m_stars.push_back(star);
}

void Game::MakeObject(const Vector3& pos)
{
	Object* object = NewGO<Object>(0, "object");
	object->o_position = pos;
	m_objects.push_back(object);
}


//更新処理
void Game::Update()
{
	//カウントダウン
	if (m_isCountDown)//trueの間だけ実行される。
	{
		m_CountDownTime -= g_gameTime->GetFrameDeltaTime();//前フレームからの経過時間を返す。これを毎フレーム減らすことでカウントダウンしている
		if (m_CountDownTime > 1.0f)
		{
			int number = static_cast<int>(m_CountDownTime);
			wchar_t countText[16];
			swprintf_s(countText, 16, L"%d", number);//swprintf_sで文字列にして画面に表示している。
			m_countDownFontRender.SetText(countText);
		}
		else if (m_CountDownTime > 0.0f)//カウントダウンが1秒から0秒の間でSTARTを画面に表示する
		{
			m_countDownFontRender.SetText(L"START!");
		}
		else
		{
			m_isCountDown = false;//カウントダウン終了
			m_countDownFontRender.SetText(L"");//表示をクリア

			if (m_player != nullptr)
			{
				m_player->SetControlEnabled(true);//プレイヤーの操作を有効にする
			}
		}

		return;//このreturnによってこのフレームでは他のゲーム処理(敵や星の生成、タイマーの減少など)を行わないようにしている。
	}

	m_objSpawnTimer += g_gameTime->GetFrameDeltaTime();
	if (m_objSpawnTimer >= m_obSpawnInterval)
	{
		m_objSpawnTimer = 0.0f;

		//ランダムなつららを生成
		int spawnCount = 12; 
		for (int i = 0; i < spawnCount; i++)
		{
			//ランダムな座標（‐400～+400)
			float x = (rand() % 800) - 400.0f;
			Vector3 spawnPos(x, 300.0f, 0.0f);

			MakeObject(spawnPos);
		}
	}



	for (int i = static_cast<int>(m_objects.size()) - 1; i >= 0; --i)
	{
		Object* object = m_objects[i];
		if (object == nullptr)
		{
			m_objects.erase(m_objects.begin() + i);
			continue;
		}
	}
	m_starSpawnTimer += g_gameTime->GetFrameDeltaTime();
	if (m_starSpawnTimer >= m_starSpawnInterval)
	{
		m_starSpawnTimer = 0.0f;

		//ランダムなスター(1～３)個を生成
		int SpawnCount = 1 + (rand() % 5);
		for (int i = 0; i < SpawnCount; ++i)
		{
			//ランダムな座標(-400～+400)
			float x = (rand() % 800) - 400.0f;
			Vector3 spawnPos(x, 0.0f, 0.0f);
			MakeStar(spawnPos);
			
		}
	}
	
	for (int i = static_cast<int>(m_stars.size()) - 1; i >= 0; --i)
	{
		Star* star = m_stars[i];
		if (star == nullptr)
		{
			m_stars.erase(m_stars.begin() + i);
			continue;
		}
		
	}
	//文字の出力
	wchar_t text[256];
	swprintf_s(text, 256, L"集めたスターの数: %d", m_player->StarCount);
	fontRender.SetText(text);
	fontRender.SetPosition({ -800.0f, 200.0f, 0.0f });
	fontRender.SetPosition({ -800.0f, 200.0f, 0.0f });
	fontRender.SetColor(g_vec4White);

	//制限時間のテキスト
	int minute = (int)m_timer / 60;
	int seconds = (int)m_timer % 60;
	m_timer -= g_gameTime->GetFrameDeltaTime();

	//制限時間
	wchar_t timertext[256];
	swprintf_s(timertext, 256, L"%02d:%02d", minute, seconds);
	//文字のセット
	timerFontRender.SetText(timertext);  
	//座標
	timerFontRender.SetPosition({ -50.0f,540.0f,0.0f });
	//文字の大きさ
	timerFontRender.SetScale(1.5f);
	//文字の色
	timerFontRender.SetColor(g_vec4White);
	if (m_timer <=  0.0f)
	{
		Result* result = NewGO<Result>(0, "result");
		result->InitResult(m_player->StarCount);
			DeleteGO(this);
	}
	
}

void Game::Render(RenderContext& rc)
{
	fontRender.Draw(rc);
	timerFontRender.Draw(rc);
	if (m_isCountDown)
	{
		m_countDownFontRender.Draw(rc);
	}
}



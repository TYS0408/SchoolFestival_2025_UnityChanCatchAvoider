#include "stdafx.h"
#include "Star.h"
#include "Player.h"
#include "Game.h"
#include"sound/SoundEngine.h"
#include"sound/SoundSource.h"
#include "Result.h"
Star::Star()
{
	//モデルを読み込む。
	modelRender.Init("Assets/modelData/star.tkm");
	//☆の初期位置
	//m_position = Vector3(300.0f, 0.0f, 0.0f);
	//プレイヤーのオブジェクトを引っ張ってくる。
	player = FindGO<Player>("player");
	g_soundEngine->ResistWaveFileBank(1, "Assets/BGM/Star.wav");
	
}


Star::~Star()
{

}


void Star::Rotation()
{
	//回転を加算する。
	m_rot.AddRotationDegY(2.0f);
	//絵描きさんに回転を教える
	modelRender.SetRotation(m_rot);
}

void Star::Move()
{

	//moveCountが0の時。
	if (moveCount == 0)
	{
		//上移動
		m_position.y += 1.0f;
	}
	//moveCountが1の時。
	else if (moveCount == 1)
	{
		//下移動
		m_position.y -= 1.0f;
	}
	//y座標が100.0fを超えたら。
	if (m_position.y >= m_firstposition.y + 100.0f)
	{
		//moveCountを1にする(下に移動する)
		moveCount = 1;
	}
	//y座標が-100.0fより下になったら。
	else if (m_position.y <= m_firstposition.y - 100.0f)
	{
		//moveCountを0にする(上に移動する)
		moveCount = 0;
	}

	//絵描きさんに座標を教える
	modelRender.SetPosition(m_position);

}

void Star::Update()
{

	Rotation();

	Move();

	////絵描きさんの更新処理。
	modelRender.Update();

	if (player != nullptr)
	{

		Vector3 diff = m_position - player->m_position;
		if (diff.Length() <= 70.0f)
		{
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(1);
			//効果音はループしないので、falseにする
			se->Play(false);
			//音量を上げる
			se->SetVolume(3.5f);
			player->StarCount += 1;
			DeleteGO(this);
			return;
		}
		//スターを2秒立ったら消えるようにする
		m_starlifeTime -= g_gameTime->GetFrameDeltaTime();
		if (m_starlifeTime <= 0.0f)
		{
			DeleteGO(this);
		}

	}
}

	

void Star::Render(RenderContext& renderContext)
{
	//星を描画する。
	modelRender.Draw(renderContext);
}
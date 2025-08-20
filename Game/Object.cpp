#include "stdafx.h"
#include "Object.h"
#include"Game.h"
#include "Player.h"
#include "GameOver.h"
using namespace std;
//マジックナンバー
namespace
{
	float GET_OBJECT_LENGTH = 50.0f;
}
Object::Object()
{
	//オブジェクトのモデルを読み込む。
	m_modelRender.Init("Assets/modelData/turara03.tkm");
	m_size = Vector3(50.0f, 100.0f, 50.0f);
	//最初の高さを300にする
	o_position = Vector3(0.0f, 300.0f , 0.0f);
	//最初の速度は0にする
	m_moveSpeed = Vector3(0.0f, 0.0f, 0.0f);
	m_isActive = true;
	//落ちる速度
	m_fallSpeed = 100.0f;
	//当たり判定
	//Vector3 collisionCenter = m_position;

}


Object::~Object()
{
	
}


bool Object::Start()
{

	game = FindGO<Game>("game");
	o_player = FindGO<Player>("player");
	return true;
}
//Init関数の使い方は、コンストラクタでは補えない部分を補う為に使う
void  Object::Init(const Vector3& startPosition)
{
	o_position = startPosition;
	m_moveSpeed = Vector3(0.0f, -m_fallSpeed, 0.0f);
	m_isActive = true;
	//モデルの位置を設定
	m_modelRender.SetPosition(o_position);
}



void Object::Update()
{   

	

	Vector3 diff = o_player->m_position - o_position;//obj->o_position;
	float distance = diff.Length();
	float collisionRadius = 20.0f;
	if (distance < collisionRadius)
	{
		NewGO<GameOver>(0, "gameover");
		DeleteGO(this);
		DeleteGO(game);
		return;
	}

	const float groundY = 0.0f;
	if (o_position.y <= groundY)
	{
		DeleteGO(this);
		
	}


	//移動処理。
	Move();
	//モデルの位置更新
	m_modelRender.SetPosition(o_position);

	//絵描きさんの更新処理。
	m_modelRender.Update();
	
}

void Object::Move()
{
	//重力
	const float gravity = -250.0f;
	const float deltaTime = 1.0f / 60.0f;

	//重力加速度を速度に加算
	m_moveSpeed.y += gravity * deltaTime;

	//位置を更新
	o_position += m_moveSpeed * deltaTime;
	m_modelRender.SetPosition(o_position);
}



void Object::Render(RenderContext& rc)
{
	//オブジェクトを描画する
	m_modelRender.Draw(rc);
}





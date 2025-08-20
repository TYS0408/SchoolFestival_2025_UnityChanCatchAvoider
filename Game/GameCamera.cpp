#include "stdafx.h"
#include "GameCamera.h"
#include "Player.h"

GameCamera::GameCamera()
{

}


GameCamera::~GameCamera()
{

}
bool GameCamera::Start()
{
	//これがないとFindGOで見つからない。
	SetName("player");
	//注視点から視点までのベクトルを設定。
	m_toCameraPos.Set(0.0f, 500.0f, -800.0f);
	//プレイヤーのインスタンスを探す。
	m_player = FindGO<Player>("player");
	//カメラのニアクリップとファークリップを設定する。
	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(10000.0f);
	return true;
}
void GameCamera::Update()
{

	//0ベクトルに近くなっていないか確認
	if (m_toCameraPos.Length() < 0.001f)
	{
		m_toCameraPos.Set(0.0f, 10.0f, -250.0f);
	}

	if (m_player == nullptr)
	{
		//安全のため処理をスキップ
		return;
	}
	//カメラを更新。
	//注視点を計算する。
	//Vector3 target;
	////プレイヤの足元からちょっと上を注視点とする。
	//target.y += 0.0f;
	//target = m_player->m_position;
	//Vector3 toCameraPosOld = m_toCameraPos;
	////パッドの入力を使ってカメラを回す。
	//float x = g_pad[0]->GetRStickXF();
	//float y = 0.0f;//g_pad[0]->GetRStickYF();
	//if (g_pad[0]!=nullptr)
	//{
	//	y = g_pad[0]->GetRStickYF();
	//}
	//Y軸周りの回転
	/*Quaternion qRot;
	qRot.SetRotationDeg(Vector3::AxisY, 1.3f * x);
	qRot.Apply(m_toCameraPos);*/
	////X軸周りの回転。
	/*Vector3 axisX;
	axisX.Cross(Vector3::AxisY, m_toCameraPos);
	axisX.Normalize();
	
	qRot.SetRotationDeg(axisX, 1.3f * y);
	qRot.Apply(m_toCameraPos);*/
	//カメラの回転の上限をチェックする。
	//注視点から視点までのベクトルを正規化する。
	//正規化すると、ベクトルの大きさが１になる。
	//大きさが１になるということは、ベクトルから強さがなくなり、方向のみの情報となるということ。
	//Vector3 toPosDir = m_toCameraPos;
	//toPosDir.Normalize();
	//if (toPosDir.y < -0.5f) 
	//{
	//	//カメラが上向きすぎ。
	//	m_toCameraPos = toCameraPosOld;
	//}
	//else if (toPosDir.y > 0.5f)
	//{
	//	//カメラが下向きすぎ。
	//	m_toCameraPos = toCameraPosOld;
	//}


	//視点を計算する。
	Vector3 pos =  m_toCameraPos;

	if ((pos /* - target*/).Length() < 0.001f)
	{
		pos.z += 10.0f; // 無理やり離す（安全策）
	}

	//メインカメラに注視点と視点を設定する。
	//g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(pos);
	//カメラの更新。
	g_camera3D->Update();
}
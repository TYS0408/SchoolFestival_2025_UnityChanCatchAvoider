#include "stdafx.h"
#include "Player.h"
#include"GameOver.h"
Player::Player()
{
    animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
    animationClips[enAnimationClip_Idle].SetLoopFlag(true);
    animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
    animationClips[enAnimationClip_Walk].SetLoopFlag(true);
    //ユニティちゃんのモデルを読み込む。
    m_modelRender.Init("Assets/modelData/unityChan.tkm" ,animationClips, enAnimationClip_Num, enModelUpAxisY);
    //キャラクターポジション
    m_position = Vector3(0.0f, 10.0f, 0.0f);
    //キャラコンを初期化する。
    m_characterController.Init(atrihantei2, atrihantei, m_position);
    StarCount = 0;

}

 Player::~Player()
 {

 }

 bool Player::Start()
 {
     return true;
   
 }


 void Player::Update()
 {
     if(!m_isControlEnabled)
    {
         return;
    }

     if(g_pad[0]->IsPress(enButtonUp))
     {
         m_position.y += 5.0f;
     }
	 
     Move(); //移動処理

     Rotation();//回転処理

     //ステート管理。
     ManageState();

     //アニメーションの再生
     PlayAnimation();

	 //モデルを更新する。
	 m_modelRender.Update();
     
     //座標を絵描きさんに教える。
     m_modelRender.SetPosition(m_position);
 }

 void Player::Move()
 {
     m_moveSpeed.x = 0.0f;
     //m_moveSpeed.z = 0.0f;
     //左スティックの入力量を取得。
     Vector3 stickL;
     stickL.x = g_pad[0]->GetLStickXF();
     // stickL.y= g_pad[0]->GetLStickYF();

     //カメラの前方向と右方向のベクトルを持ってくる。
     //Vector3 forward = g_camera3D->GetForward();
     Vector3 right = g_camera3D->GetRight();
     //y方向には移動させない。
     //forward.y = 0.0f;
     right.y = 0.0f;
     //移動速度にスティックの入力量を加算する。
     m_moveSpeed.x += stickL.x * 120.0f;
     //m_moveSpeed.z += stickL.y * 120.0f;
     //左スティックの入力量と120.0fを乗算
     right *= stickL.x * 120.0f;
     //forward *= stickL.y * 120.0f;
     //移動速度にスティックの入力量を加算する。
     m_moveSpeed += right; //+ forward;

     //キャラクターコントローラーを使って座標を移動させる。
     m_position = m_characterController.Execute(m_moveSpeed, 1.0f / 60.0f);
     //重力。
     m_position.y -= 0.5f;
     //絵描きさんに座標を教える。
     m_modelRender.SetPosition(m_position);

 }


 void Player::Rotation()
 {
     //パッドの右ボタンが押されたら、キャラクターが右を向く。
   if (g_pad[0]->GetLStickXF() >0.0f)
    {
          rot.SetRotationDegY(90.0f);
    }

   //パッドの左ボタンが押されたら、キャラクターが左を向く
   else if (g_pad[0]->GetLStickXF() < 0.0f)
   {
       rot.SetRotationDegY(-90.0f);
   }


     //回転を絵描きさんに教える。
    m_modelRender.SetRotation(rot);
 }

 void Player::ManageState()
 {
     //地面に付いていたら。
    //xかzの移動速度があったら(スティックの入力があったら)。
     if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
     {
         //ステートを1(歩き)にする。
         m_playerState = 1;
     }
     //xとzの移動速度が無かったら(スティックの入力が無かったら)。
     else
     {
         //ステートを0(待機)にする。
         m_playerState = 0;
     }
 }

 //アニメーションの再生。
 void Player::PlayAnimation()
 {
     //switch文。
     switch (m_playerState) {
         //プレイヤーステートが0(待機)だったら。
     case 0:
         //待機アニメーションを再生する。
         m_modelRender.PlayAnimation(enAnimationClip_Idle);
         break;
         //プレイヤーステートが1(歩き)だったら。
     case 1:
         //歩きアニメーションを再生する。
         m_modelRender.PlayAnimation(enAnimationClip_Walk);
         break;
     }
 }



 void Player::Render(RenderContext& renderContext)
 {
	 //モデルを表示。
	 m_modelRender.Draw(renderContext);
 }
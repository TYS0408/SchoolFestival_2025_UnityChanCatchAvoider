#pragma once

class Player :public IGameObject
{
public:
	Player();
	~Player();
	bool Start() override;
	void Update();
	Vector3 m_position;//座標。
	void Render(RenderContext& renderContext);
	void Move();
	void Rotation();
	void ManageState();
	void PlayAnimation();
	int StarCount = 0;
	void SetControlEnabled(bool enabled) { m_isControlEnabled= enabled; }//プレイヤーの操作
	//Vector3 GetPosition() const { return m_position; }
	//float GetCollisionRadius() const { return m_radius; }
	//ここからメンバ変数。
	float atrihantei = 75.0f;  //縦当たり判定
	float atrihantei2 = 25.0f; //横の当たり判定
private:
	ModelRender m_modelRender;  //モデルレンダー
	CharacterController m_characterController;//キャラクターコントローラー
	Vector3 m_moveSpeed;  //移動速度。
	Quaternion rot; //クォータニオン。
	int m_playerState = 0; //プレイヤーステータス
	bool m_isControlEnabled = true; //操作可能フラグ
	int objectCount = 0;//カウント
	float m_radius = 50.0f; // プレイヤーの当たり判定用半径
	enum EnPlayAnimationClip
	{		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		//enAnimationClip_Jump,
		enAnimationClip_Num,
	};
	AnimationClip animationClips[enAnimationClip_Num];
};
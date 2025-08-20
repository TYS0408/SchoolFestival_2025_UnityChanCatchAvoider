#pragma once
class Player;
class Game;
class Object : public IGameObject
{
public:
	Vector3 o_position;
	bool isDeleted = false; //削除されたかどうかのフラグ
	Object();
	~Object();
	//更新処理。
	void Update();
	//描画処理
	void Render(RenderContext& rc);
	void Length();
	bool IsActive()const { return m_isActive; }
	virtual bool Start() override;
	void SetActive(bool active) { m_isActive = active; }
	void SetPosition(Vector3& position) { o_position = position; }
	// 初期化
	void Init(const Vector3& startPosition);
	//移動処理。
	void Move();

private:
	
	ModelRender m_modelRender; //モデルレンダー
	Vector3 m_moveSpeed;
	Vector3 m_firstPosition;//オブジェクトの初期位置
	Vector3 m_size;
	Object* object;
	Player* o_player;
	float m_fallSpeed;         // 落下速度
	Game* game;

};
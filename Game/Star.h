#pragma once
class Player;
class Star : public IGameObject
{
public:
	Star();
	~Star();
	void Update();
	void Render(RenderContext& renderContext);
	void Rotation();
	void Move();
	bool isDeleted = false;
	Player* player;
	float m_starlifeTime = 2.0;//2秒立つと消える

	ModelRender modelRender;
	//ここからメンバ変数。
	//座標。
	Vector3 m_position;
	Vector3 m_firstposition;//☆の最初の座標
private:
	//回転。
	Quaternion m_rot;
	int moveCount = 0;
};



#pragma once
class Player;
class Object;
class GameOver:public IGameObject
{
public:
	GameOver();
	~GameOver();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	//ここからメンバ変数
private:
	SpriteRender spriteRender; //スプライトレンダー
	bool isDeleteRequested = false;//削除要求フラグ
	Object* object;
};


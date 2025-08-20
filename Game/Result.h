#pragma once
class Player;
class Result:public IGameObject
{
public:
	Result();
	~Result();
	void Update();
	void Render(RenderContext& rc);
	void InitResult(int starCount);
	//メンバ変数
private:
	SpriteRender m_resultspriteRender;//スプライトレンダー
	FontRender m_resultfontRender; //スコアの描画用
	int m_starCount = 0;
	bool isDeleteRequested = false;//削除要求フラグ
};


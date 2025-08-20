#pragma once
#include "sound/SoundSource.h"
class Player;
class GameCamera;
class GameClear;
class BackGround;
class Object;
class Title;
class Star;
class Result;
class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc);
	void AddStarCount() { m_starCount++; }//スターの取得数を加算
	int GetStarCount() const { return m_starCount; }//スターの取得数を取得
	void MakeStar(const Vector3& pos);//星をまとめる関数
	void MakeObject(const Vector3& pos);
	SoundSource* bgm;
	Player* m_player = nullptr;
private:
	float m_timer = 60.0f;//ゲーム時間
	//float m_timer = 6.0f; //秒数
	FontRender timerFontRender;
	FontRender fontRender;
	bool m_isCountDown = true;
	float m_CountDownTime = 4.0f;//カウントダウン+STARTの文字の出力
	FontRender m_countDownFontRender;
	GameCamera* gamecamera;
	BackGround* backGround;
	Title* title;
	Object* m_object = nullptr;
	int m_starCount = 0; //スターの数
	float m_objSpawnTimer = 0.0f;//オブジェクトの経過時間
	float m_obSpawnInterval = 1.5f;//オブジェクトを1.5秒ごとに生成する
	float m_starSpawnTimer = 0.0f;//スターの経過時間
	float m_starSpawnInterval = 2.5f; //2.5秒ごとに生成する
	std::vector<Object*>m_objects;//複数オブジェクト管理用
	std::vector<Star*>m_stars;//星をまとめる際に使う変数
	

};


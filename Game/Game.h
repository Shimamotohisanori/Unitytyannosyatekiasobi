#pragma once

#include "Level3DRender/LevelRender.h"

class Star;
class Player;
class GameCamera;
class Shell;
class Result;

struct Starinfo//星の構造体
{
	std::string objectName;//オブジェクトネームを入れる変数を作る
	Vector3 STAR_POSITION = Vector3::Zero;//星の位置を初期化する
};

//星の構造体の一覧
const Starinfo STAR_INFOMATIONS[] =
{
	{"Star1",{ -1250.0f,180.0f,900.0f}},
	{"Star2",{ -1250.0f,430.0f,900.0f}},
	{"Star3",{ -1250.0f,680.0f,900.0f}},
};

class Game : public IGameObject
{
public:
	Game() {}
	~Game();
	bool Start();
	void Update();
	void StarManager();
	void StarScoreUpdate();
	void ScoreComboManager();
	void TimeOver();
	void ViewCountDown();
	void Render(RenderContext& rc);
	
	int m_StarScore = 0; // 星のスコア
	float m_GameTimer = 60.0f;// ゲームタイマー

private:
	LevelRender p_levelRender;// レベルレンダラー
	FontRender p_comboFontRender;// コンボフォントレンダラー
	FontRender p_starScoreFontRender;// フォントレンダラー
	FontRender p_timerFontRender;// タイマーフォントレンダラー
	Player* p_player;// プレイヤー
	Result* p_result;// リザルト
	GameCamera* p_gameCamera;// ゲームカメラ
	Shell* p_shell = nullptr;// シェル
	SkyCube* p_skyCube = nullptr;//スカイキューブ(空の実装)

	SoundSource* p_inGameBGM;// ゲームBGMs
	SoundSource* p_10comboSE;//10コンボ目のSE
	SoundSource* p_20comboSE;//20コンボ目のSE
	SoundSource* p_30comboSE;//30コンボ目のSE
	SoundSource* p_40comboSE;//40コンボ目のSE
	
	float p_starSpawnTimer = 0.0f;// 星生成タイマー
	float p_time; // 経過時間

	int p_gameTimeMinute = 0;//ゲーム時間の分
	int p_gameTimeSecond = 0;//ゲーム時間の秒
	int p_comboCount = 0; // コンボスコア
	int p_skyCubeType = enSkyCubeType_DayToon; //ここで空の種類が変えれる。
	
	bool p_10combo = false;//10コンボ目
	bool p_20combo = false;//20コンボ目以降
	bool p_30combo = false;//30コンボ目
	bool p_40combo = false;//40コンボ目
	
	enum EnStarInstance
	{
		enStarInstance_First,
		enStarInstance_Second,
		enStarInstance_Third,
		enStarInstance_Num,
	};
	Star* p_star[enStarInstance_Num];

	void InitSky();
};


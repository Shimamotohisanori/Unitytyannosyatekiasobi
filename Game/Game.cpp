#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "Star.h"
#include "Shell.h"
#include "Result.h"
#include "nature/SkyCube.h"
#include "SoundManager.h"
namespace
{
	//コンボ達成条件の定義
	enum EnComboSuccessConditions
	{
		TEN = 10,
		TWENTY = 20,
		THIRTY = 30,
		FORTY = 40,
	};

	//要素数とは別で定数にする
	constexpr int ENCOMBO_SUCCESS_CONDITIONS = 4;

	//効果音IDをまとめる(インデックスを揃える)
	const Sound COMBOSES[ENCOMBO_SUCCESS_CONDITIONS] =
	{
	enSound_10ComboSE,//10コンボ目のSE
	enSound_20ComboSE,//20コンボ目のSE
	enSound_30ComboSE,//30コンボ目のSE
	enSound_40ComboSE,//40コンボ目以降のSE
	};

	//コンボ閾値を配列にまとめる
	const int COMBOTHRESHOLDS[ENCOMBO_SUCCESS_CONDITIONS]
	{
		TEN, TWENTY, THIRTY, FORTY
	};

	//フラグ管理用
	bool COMBOTRIGGERED[ENCOMBO_SUCCESS_CONDITIONS] = { false };

	const char* STAGE_FILE_PATH = "Assets/modelData/GameStage.tkl";

	const Vector4 COMBO_FONT_COLOR_GREEN = { 0.0f,1.0f,0.0f,1.0f };
	const Vector4 COMBO_FONT_COLOR_BLUE = { 0.0f,0.0f,1.0f,1.0f };
	const Vector4 COMBO_FONT_COLOR_RED = { 1.0f,0.0f,0.0f,1.0f };
	const Vector4 COMBO_FONT_COLOR_YELLOW = { 1.0f,1.0f,0.0f,0.0f };
	const Vector4 COMBO_FONT_COLORS[ENCOMBO_SUCCESS_CONDITIONS] =
	{
	COMBO_FONT_COLOR_GREEN,
	COMBO_FONT_COLOR_BLUE,
	COMBO_FONT_COLOR_RED,
	COMBO_FONT_COLOR_YELLOW
	};

	const Vector3 STAR_SCORE_FONT_POS = { -850.0f, -400.0f, -10.0f };
	const Vector3 TIMER_FONT_POS = { -100.0f, 500.0f, -10.0f };
	const Vector3 COMBO_FONT_POS = { -850.0f, -350.0f, -10.0f };
	
	const float STAR_SCORE_FONT_SCALE = 1.2f;
	const float TIMER_FONT_SCALE = 1.3f;
	const float COMBO_FONT_SCALE = 1.2f;
	const float SUBSTITUTION_PLACE = 3.0f;
	const float GAME_TIMER_LIMIT = 0.0f;
	const float COMBO_TIME_LIMIT = 0.0f;
	const float COMBO_SOUND_VOLUME = 1.7f;
	const float AMBIENT_LIGHT_INTENSITY = 0.3f;
	const float STAR_SPAWN_INTERVAL = 3.0f;
	
	const int SCORE = 100;
	const int ZERO = 0;
}

Game::~Game()
{
	DeleteGO(p_player);
	DeleteGO(p_gameCamera);
	DeleteGO(p_inGameBGM);
	//_countofは配列の要素数を自動で計算して持ってくる奴
	for (int i = 0; i < _countof(STAR_INFOMATIONS); i++)
	{
		DeleteGO(FindGO<Star>(STAR_INFOMATIONS[i].objectName.c_str()));
	}
}
bool Game::Start()
{
	p_player = NewGO<Player>(0, "Player");

	p_gameCamera = NewGO<GameCamera>(0, "GameCamera");

	p_levelRender.Init(STAGE_FILE_PATH, [&](LevelObjectData& objData)
	{
			return false;
	});
	
	p_shell = FindGO<Shell>("Shell");	

	InitSky();

	SoundManager* sound = FindGO<SoundManager>("SoundManager");
	p_inGameBGM = sound->PlayingSound(enSound_InGameBGM);
	return true;
}

void Game::Update()
{
	TimeOver();
	StarScoreUpdate();
	ScoreComboManager();
	StarManager();
	ViewCountDown();
}

void Game::StarScoreUpdate()
{
	if (p_player->m_isStar == true)
	{
		p_comboCount++;
		p_time = SUBSTITUTION_PLACE;
		m_StarScore += SCORE * p_comboCount;
		p_player->m_isStar = false;
	}
	
	wchar_t t_Star[256];
	swprintf_s(t_Star, 256, L"StarScore:%d", m_StarScore);
	p_starScoreFontRender.SetText(t_Star);
	p_starScoreFontRender.SetPosition(STAR_SCORE_FONT_POS);
	p_starScoreFontRender.SetScale(STAR_SCORE_FONT_SCALE);
	p_starScoreFontRender.SetColor(g_vec4White);
}

void Game::ScoreComboManager()
{
	if (p_comboCount > ZERO)
	{
		p_time -= g_gameTime->GetFrameDeltaTime();
		if(p_time <= COMBO_TIME_LIMIT)
		{
			p_comboCount = ZERO;
			
			//ループで全フラグをリセット
			for (int i = 0; i < ENCOMBO_SUCCESS_CONDITIONS; i++)
			{
				COMBOTRIGGERED[i] = false;
			}
		}
	}
		
	//コンボ判定ループ
	for (int i = 0; i < ENCOMBO_SUCCESS_CONDITIONS; i++)
	{
		if (p_comboCount == COMBOTHRESHOLDS[i] && !COMBOTRIGGERED[i])
		{
			SoundManager* sound = FindGO<SoundManager>("SoundManager");
			sound->PlayingSound(COMBOSES[i], false, COMBO_SOUND_VOLUME);

			COMBOTRIGGERED[i] = true;
		}
	}
}

void Game::StarManager()
{
	p_starSpawnTimer += g_gameTime->GetFrameDeltaTime();

	if (p_starSpawnTimer >= STAR_SPAWN_INTERVAL)
	{
		p_starSpawnTimer = 0.0f;

		for (int i = 0; i < enStarInstance_Num; i++)
		{
			p_star[i] = NewGO<Star>(0, STAR_INFOMATIONS[i].objectName.c_str());
			p_star[i]->m_starPosition = STAR_INFOMATIONS[i].STAR_POSITION;
		}
	}
}

void Game::TimeOver()
{
	if (m_GameTimer <= GAME_TIMER_LIMIT)
	{
		m_GameTimer = 0.0f;//制限時間を切ったら時間を止める
		// ゲームオーバー処理をここに追加
		p_result = NewGO<Result>(0, "Result");
		p_result->m_resultStarScore = m_StarScore;
		DeleteGO(this);
		return;
	}
}

void Game::ViewCountDown()
{
	m_GameTimer -= g_gameTime->GetFrameDeltaTime();
	p_gameTimeMinute = (int)m_GameTimer / 60;
	p_gameTimeSecond = (int)m_GameTimer % 60;
	wchar_t t_Timer[256];
	swprintf_s(t_Timer, 256, L"Time:%02d:%02d", p_gameTimeMinute, p_gameTimeSecond);
	p_timerFontRender.SetText(t_Timer);
	p_timerFontRender.SetPosition(TIMER_FONT_POS);
	p_timerFontRender.SetScale(TIMER_FONT_SCALE);
	p_timerFontRender.SetColor(g_vec4White);

}

void Game::InitSky()
{
	DeleteGO(p_skyCube);

	p_skyCube = NewGO<SkyCube>(0, "SkyCube");
	p_skyCube->SetType((EnSkyCubeType)p_skyCubeType);

	//環境光の計算のためのIBLテクスチャの設定
	g_renderingEngine->SetAmbientByIBLTexture(p_skyCube->GetTextureFilePath(),AMBIENT_LIGHT_INTENSITY);
}

void Game::Render(RenderContext& rc)
{
	p_levelRender.Draw(rc);
	p_timerFontRender.Draw(rc);
	//Fontの描画
	p_starScoreFontRender.Draw(rc);
	if(p_comboCount > ZERO)
	{
		wchar_t t_Combo[256];
		swprintf_s(t_Combo, 256, L"Combo x%d", p_comboCount);
		p_comboFontRender.SetText(t_Combo);
		p_comboFontRender.SetPosition(COMBO_FONT_POS);
		p_comboFontRender.SetScale(COMBO_FONT_SCALE);
		p_comboFontRender.SetColor(g_vec4White);

		for (int i = 0; i < ENCOMBO_SUCCESS_CONDITIONS; i++)
		{
			if (p_comboCount >= COMBOTHRESHOLDS[i])
			{
				p_comboFontRender.SetColor(COMBO_FONT_COLORS[i]);
			}
		}
		p_comboFontRender.Draw(rc);
	}
}
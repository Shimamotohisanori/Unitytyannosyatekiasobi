#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "SoundManager.h"
namespace
{
	const char* TITLE_SPRITE_FILE_PATH = "Assets/modelData/Title.dds";

	const Vector3 TITLE_FONT_POS = { -460.0f, -300.0f, -10.0f };
	
	const float TITLE_SPRITE_WIDTH = 1920.0f;
	const float TITLE_SPRITE_HEIGHT = 1080.0f;
	const float TITLE_FONT_SCALE = 2.0f;
	const float MIN_ALPHA = 0.0f;
	const float MAX_ALPHA = 1.0f;
	const float FADE_IN_CHANGE_VALUE = 0.5f;
	const float FADE_OUT_CHANGE_VALUE = 0.5f;
	const float MIN_VISIBLE_ALPHA = 0.0f;
	const float TITLE_FONT_COLOR_RED = 0.0f;
	const float TITLE_FONT_COLOR_GREEN = 1.0f;
	const float TITLE_FONT_COLOR_BLUE = 0.0f;
}
Title::Title()
{
}

Title::~Title()
{
}
bool Title::Start()
{
	p_titleSpriteRender.Init(TITLE_SPRITE_FILE_PATH,TITLE_SPRITE_WIDTH,TITLE_SPRITE_HEIGHT);
	
	p_titleFontRender.SetText(L"Press Enter To Start");
	p_titleFontRender.SetPosition(TITLE_FONT_POS);
	p_titleFontRender.SetScale(TITLE_FONT_SCALE);
	//PlayingSound()を使用するため、SoundManagerのインスタンスを取得。
	SoundManager* sound = FindGO<SoundManager>("SoundManager");
	//BGMの再生。
	p_titleBGM = sound->PlayingSound(enSound_TitleBGM);
	return true;
}

void Title::Update()
{
	FadeManager();
	TitleOperation();
}

void Title::FadeManager()
{
	switch (p_state) {
	case enState_FadeIn:
		p_currentAlpha -= FADE_IN_CHANGE_VALUE * g_gameTime->GetFrameDeltaTime();
		if (p_currentAlpha <= MIN_ALPHA) {
			p_currentAlpha = MIN_ALPHA;
			p_state = enState_FadeOut; // フェードアウト状態に遷移
		}
		break;
	case enState_FadeOut:
		p_currentAlpha += FADE_OUT_CHANGE_VALUE * g_gameTime->GetFrameDeltaTime();
		if (p_currentAlpha >= MAX_ALPHA) {
			p_currentAlpha = MAX_ALPHA;
			p_state = enState_FadeIn; // フェードイン状態に遷移
		}
		break;
	}
}
void Title::TitleOperation()
{
	if (g_pad[0]->IsTrigger(enButtonStart))
	{
		// 決定音の再生
		SoundManager* sound = FindGO<SoundManager>("SoundManager");
		p_titleDecisionSE = sound->PlayingSound(enSound_DecisionSE, false);
		NewGO<Game>(0, "Game");
		DeleteGO(p_titleBGM);
		DeleteGO(this);
	}
}
void Title::Render(RenderContext& rc)
{
	p_titleSpriteRender.Draw(rc);
	if (p_currentAlpha > MIN_VISIBLE_ALPHA)
	{
		p_titleFontRender.SetColor(
			TITLE_FONT_COLOR_RED,
			TITLE_FONT_COLOR_GREEN * p_currentAlpha,
			TITLE_FONT_COLOR_BLUE,
			p_currentAlpha
		);
		p_titleFontRender.Draw(rc);
	}
}
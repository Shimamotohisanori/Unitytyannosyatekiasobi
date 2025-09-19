#include "stdafx.h"
#include "Result.h"
#include "Title.h"
#include "SoundManager.h"
namespace
{
	const char* RESULT_SPRITE_FILE_PATH = "Assets/modelData/Result.dds";

	const Vector3 RESULT_FONT_POS = { -460.0f, -300.0f, -10.0f };
	const Vector3 RESULT_STAR_SCORE_FONT_POS = { -460.0f, 100.0f, -10.0f };

	const float RESULT_SPRITE_WIDTH = 1920.0f;
	const float RESULT_SPRITE_HEIGHT = 1080.0f;
	const float RESULT_FONT_SCALE = 2.0f;
	const float RESULT_STAR_SCORE_FONT_SCALE = 2.0f;
	const float MIN_ALPHA = 0.0f;
	const float MAX_ALPHA = 1.0f;
	const float FADE_IN_CHANGE_VALUE = 0.5f;
	const float FADE_OUT_CHANGE_VALUE = 0.5f;
	const float MIN_VISIBLE_ALPHA = 0.0f;
	const float RESULT_FONT_COLOR_RED = 0.0f;
	const float RESULT_FONT_COLOR_GREEN = 1.0f;
	const float RESULT_FONT_COLOR_BLUE = 0.0f;
}
Result::Result()
{
}
Result::~Result()
{
}
bool Result::Start()
{
	p_resultSpriteRender.Init(RESULT_SPRITE_FILE_PATH, RESULT_SPRITE_WIDTH, RESULT_SPRITE_HEIGHT);
	p_resultFontRender.SetText(L"Press Enter To Title");
	p_resultFontRender.SetPosition(RESULT_FONT_POS);
	p_resultFontRender.SetScale(RESULT_FONT_SCALE);

	wchar_t t_StarScore[256];
	swprintf_s(t_StarScore, 256, L"ResultScore:%d", m_resultStarScore);
	p_starScoreFontRender.SetText(t_StarScore);
	p_starScoreFontRender.SetPosition(RESULT_STAR_SCORE_FONT_POS);
	p_starScoreFontRender.SetScale(RESULT_STAR_SCORE_FONT_SCALE);
	p_starScoreFontRender.SetColor(g_vec4White);

	SoundManager* sound = FindGO<SoundManager>("SoundManager");
	p_resultBGM = sound->PlayingSound(enSound_ResultBGM);
	return true;
}
void Result::Update()
{
	FadeManager();
	ResultOperation();
}

void Result::FadeManager()
{
	switch (m_state) {
	case enState_FadeIn:
		p_currentAlpha -= FADE_IN_CHANGE_VALUE * g_gameTime->GetFrameDeltaTime();
		if (p_currentAlpha <= MIN_ALPHA) {
			p_currentAlpha = MIN_ALPHA;
			m_state = enState_FadeOut; // フェードアウト状態に遷移
		}
		break;
	case enState_FadeOut:
		p_currentAlpha += FADE_OUT_CHANGE_VALUE * g_gameTime->GetFrameDeltaTime();
		if (p_currentAlpha >= MAX_ALPHA) {
			p_currentAlpha = MAX_ALPHA;
			m_state = enState_FadeIn; // フェードイン状態に遷移
		}
		break;
	}
}

void Result::ResultOperation()
{
	if (g_pad[0]->IsTrigger(enButtonStart))
	{
		SoundManager* sound = FindGO<SoundManager>("SoundManager");
		p_resultDecisionSE = sound->PlayingSound(enSound_DecisionSE, false);
		NewGO<Title>(0, "Title");
		DeleteGO(p_resultBGM);
		DeleteGO(this);
	}
}

void Result::Render(RenderContext& rc)
{
	p_resultSpriteRender.Draw(rc);
	p_starScoreFontRender.Draw(rc);
	if (p_currentAlpha > MIN_VISIBLE_ALPHA)
	{
		p_resultFontRender.SetColor(
			RESULT_FONT_COLOR_RED,
			RESULT_FONT_COLOR_GREEN * p_currentAlpha,
			RESULT_FONT_COLOR_BLUE,
			p_currentAlpha
		);
		p_resultFontRender.Draw(rc);
	}
}
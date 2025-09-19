#pragma once
class Result : public IGameObject
{
public:
	Result();
	~Result();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void FadeManager();
	void ResultOperation();
	int m_resultStarScore = 0;

private:
	SpriteRender p_resultSpriteRender;
	FontRender p_resultFontRender;
	FontRender p_starScoreFontRender;
	SoundSource* p_resultBGM;
	SoundSource* p_resultDecisionSE;

	enum enState {
		enState_FadeIn,
		enState_FadeOut,
	};
	enState m_state = enState_FadeIn;
	float p_currentAlpha = 1.0f;
};


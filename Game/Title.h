#pragma once
class Title : public IGameObject
{
	public:
	Title();
	~Title();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void FadeManager();
	void TitleOperation();

private:
	SpriteRender p_titleSpriteRender;
	FontRender p_titleFontRender;
	SoundSource* p_titleBGM;
	SoundSource* p_titleDecisionSE;

	enum EnState
	{
		enState_FadeIn, //フェードイン中
		enState_FadeOut,//フェードアウト中
	};
	EnState p_state = enState_FadeIn;//状態
	float p_currentAlpha = 1.0f;//現在のα値。ここを変更すると画像が透明になる。
};


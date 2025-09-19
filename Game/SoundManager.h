#pragma once
#include "sound/SoundSource.h"

//ファイルパスを追加する際は、
//cppのnamespaceと下記のenumを使用してください。
enum Sound {
	enSound_TitleBGM,//タイトルBGM
	enSound_InGameBGM,//ゲーム中BGM
	enSound_ResultBGM,//リザルトBGM
	enSound_DecisionSE,//決定音
	enSound_FireSE,//発射音
	enSound_HitSE,//ヒット音
	enSound_JumpSE,//ジャンプ音
	enSound_10ComboSE,//10コンボ目のSE
	enSound_20ComboSE,//20コンボ目のSE
	enSound_30ComboSE,//30コンボ目のSE
	enSound_40ComboSE,//40コンボ目以降のSE
	enSound_Num//このステータスは、サウンドの総数を表しているため、この下には追加しないでください。
};
class SoundManager : public IGameObject
{
public:
	SoundManager();
	~SoundManager() {};
	///<summary>
	///指定したサウンドを再生し、再生中のサウンドソースを返します。
	/// </summary>
	/// <param name="number">再生するサウンドを指定します。</param>
	/// <param name="isLoop">サウンドをループ再生するかどうかをしていします。デフォルトは true です。</param>
	/// <param name="volume">再生音量を指定します。デフォルトは1.0fです。</param>
	/// <returns>再生中のサウンドソースへのポインタ。</returns>
	SoundSource* PlayingSound(Sound number, bool isLoop = true, float volume = 1.0f);
};

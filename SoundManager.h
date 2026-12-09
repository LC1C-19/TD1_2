#pragma once

// BGMの種類
// BGMの種類
enum BGMType
{
    BGM_TITLE,
    BGM_PLAY,
    BGM_PINK_BOSS,
    BGM_BLUE_BOSS,
    BGM_GREEN_BOSS,
    BGM_BOSS_DEFEATED,
    BGM_CLEAR,
    BGM_GAME_OVER,

    BGM_COUNT
};
// SEの種類
enum SEType
{
    // メニュー関連
    SE_SELECT,
    SE_DECISION,
    SE_CANCEL,
    SE_MENU_OPEN,

    // 戦闘関連
    SE_ATTACK_A,
    SE_ATTACK_B,
    SE_PLAYER_DAMAGE,
    SE_BOSS_DAMAGE,
    SE_BREAK,
    SE_OBJECT_BREAK,
    SE_CRITICAL_HIT,

    // QTE関連
    SE_QTE_CORRECT,
    SE_QTE_WRONG,
    SE_QTE_SUCCESS,
    SE_QTE_COMPLETE,
    SE_QTE_FAILED,

    SE_COUNT
};

class SoundManager
{
public:
    void Initialize();

    void PlayBGM(BGMType type);
    void StopBGM();

    void PlaySE(SEType type);

    void SetBGMVolume(float volume);
    void SetSEVolume(float volume);
    // BGMが再生中か確認
    bool IsBGMPlaying() const;

private:
    // BGMの音声ハンドル
    int bgm_[BGM_COUNT];

    // SEの音声ハンドル
    int se_[SE_COUNT];

    // BGMの再生ハンドル
    int bgmHandle_;

    // 音量
    float bgmVolume_;
    float seVolume_;
};
#include "SoundManager.h"
#include <Novice.h>

void SoundManager::Initialize()
{
    // BGMの読み込み
    bgm_[BGM_TITLE] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/title.mp3"
    );

    bgm_[BGM_PLAY] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/play.mp3"
    );

    bgm_[BGM_PINK_BOSS] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/pinkBoss.mp3"
    );

    bgm_[BGM_BLUE_BOSS] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/blueBoss.mp3"
    );

    bgm_[BGM_GREEN_BOSS] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/greenBoss.mp3"
    );

    bgm_[BGM_BOSS_DEFEATED] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/bossDefeated.mp3"
    );

    bgm_[BGM_CLEAR] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/clear.mp3"
    );

    bgm_[BGM_GAME_OVER] = Novice::LoadAudio(
        "./Resources/Sounds/BGM/gameover.mp3"
    );

    // メニュー関連
    se_[SE_SELECT] = Novice::LoadAudio("./Resources/Sounds/SE/select.mp3");
    se_[SE_DECISION] = Novice::LoadAudio("./Resources/Sounds/SE/decision.mp3");
    se_[SE_CANCEL] = Novice::LoadAudio("./Resources/Sounds/SE/cancel.mp3");
    se_[SE_MENU_OPEN] = Novice::LoadAudio("./Resources/Sounds/SE/menuOpen.mp3");

    // 戦闘関連
    se_[SE_ATTACK_A] = Novice::LoadAudio("./Resources/Sounds/SE/attackA.mp3");
    se_[SE_ATTACK_B] = Novice::LoadAudio("./Resources/Sounds/SE/attackB.mp3");
    se_[SE_PLAYER_DAMAGE] = Novice::LoadAudio("./Resources/Sounds/SE/playerDamage.mp3");
    se_[SE_BOSS_DAMAGE] = Novice::LoadAudio("./Resources/Sounds/SE/bossDamage.mp3");
    se_[SE_BREAK] = Novice::LoadAudio("./Resources/Sounds/SE/break.mp3");
    se_[SE_OBJECT_BREAK] = Novice::LoadAudio("./Resources/Sounds/SE/objectBreak.mp3");
    se_[SE_CRITICAL_HIT] = Novice::LoadAudio("./Resources/Sounds/SE/criticalHit.mp3");

    // QTE関連
    se_[SE_QTE_CORRECT] = Novice::LoadAudio("./Resources/Sounds/SE/qteCorrect.mp3");
    se_[SE_QTE_WRONG] = Novice::LoadAudio("./Resources/Sounds/SE/qteWrong.mp3");
    se_[SE_QTE_SUCCESS] = Novice::LoadAudio("./Resources/Sounds/SE/qteSuccess.mp3");
    se_[SE_QTE_COMPLETE] = Novice::LoadAudio("./Resources/Sounds/SE/qteComplete.mp3");
    se_[SE_QTE_FAILED] = Novice::LoadAudio("./Resources/Sounds/SE/qteFailed.mp3");

    // 再生ハンドルの初期化
    bgmHandle_ = -1;

    // 音量の初期化
    bgmVolume_ = 0.5f;
    seVolume_ = 0.7f;
}
void SoundManager::PlayBGM(BGMType type)
{
    // 範囲外チェック
    if (type < 0 || type >= BGM_COUNT)
    {
        return;
    }

    // 音声が読み込まれていない場合
    if (bgm_[type] == -1)
    {
        return;
    }

    // 現在再生しているBGMを停止
    StopBGM();

    // ループ再生の設定

    bool isLoop = true;

    if (type == BGM_CLEAR ||
        type == BGM_GAME_OVER ||
        type == BGM_BOSS_DEFEATED)
    {
        isLoop = false;
    }

    // BGMの再生
    bgmHandle_ = Novice::PlayAudio(
        bgm_[type],
        isLoop,
        bgmVolume_
    );
}

void SoundManager::StopBGM()
{
    // BGMの停止
    if (bgmHandle_ != -1)
    {
        Novice::StopAudio(bgmHandle_);
        bgmHandle_ = -1;
    }
}

void SoundManager::PlaySE(SEType type)
{
    // 範囲外チェック
    if (type < 0 || type >= SE_COUNT)
    {
        return;
    }

    // 読み込み失敗チェック
    if (se_[type] == -1)
    {
        return;
    }

    // SEの再生（ループなし）
    Novice::PlayAudio(se_[type], false, seVolume_);
}



void SoundManager::SetBGMVolume(float volume)
{
    // 音量を0.0f～1.0fに制限
    if (volume < 0.0f)
    {
        volume = 0.0f;
    }
    else if (volume > 1.0f)
    {
        volume = 1.0f;
    }

    bgmVolume_ = volume;

    // 再生中のBGMにも音量を反映
    if (bgmHandle_ != -1)
    {
        Novice::SetAudioVolume(
            bgmHandle_,
            bgmVolume_
        );
    }
}

void SoundManager::SetSEVolume(float volume)
{
    // 音量を0.0f～1.0fに制限
    if (volume < 0.0f)
    {
        volume = 0.0f;
    }
    else if (volume > 1.0f)
    {
        volume = 1.0f;
    }

    seVolume_ = volume;
}

bool SoundManager::IsBGMPlaying() const
{
    // 再生ハンドルが無効の場合
    if (bgmHandle_ == -1)
    {
        return false;
    }

    // BGMが再生中か確認
    return Novice::IsPlayingAudio(bgmHandle_);
}
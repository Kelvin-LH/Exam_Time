#pragma once
#include "DataModels.h"
#include <QObject>
#include <QMediaPlayer>
#include <QTextToSpeech>
#include <QAudioOutput>

// ============================================================
// AudioManager — 语音播报管理器
// 优先播放绑定的音频文件，否则使用 TTS 现场合成
// ============================================================
class AudioManager : public QObject {
    Q_OBJECT
public:
    explicit AudioManager(QObject *parent = nullptr);
    ~AudioManager();

    // 根据 Checkpoint 配置播报
    void announce(const Checkpoint &cp);

    // 直接播放音频文件
    void playAudioFile(const QString &filePath);

    // 直接 TTS 朗读文本
    void speak(const QString &text);

    // 停止当前播放
    void stop();

    bool isBusy() const;

    // 音量 0-100
    void setVolume(int vol);
    int  volume() const { return m_volume; }

signals:
    void announcementStarted(const QString &description);
    void announcementFinished();

private slots:
    void onPlayerStateChanged(QMediaPlayer::PlaybackState state);
    void onTtsStateChanged(QTextToSpeech::State state);

private:
    QMediaPlayer    *m_player  = nullptr;
    QAudioOutput    *m_audio   = nullptr;
    QTextToSpeech   *m_tts     = nullptr;
    int              m_volume  = 80;
    bool             m_busy    = false;
};

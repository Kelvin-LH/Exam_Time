#include "AudioManager.h"
#include <QUrl>
#include <QFileInfo>
#include <QDebug>

AudioManager::AudioManager(QObject *parent)
    : QObject(parent)
{
    // 初始化媒体播放器
    m_player = new QMediaPlayer(this);
    m_audio  = new QAudioOutput(this);
    m_player->setAudioOutput(m_audio);
    m_audio->setVolume(m_volume / 100.0f);

    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &AudioManager::onPlayerStateChanged);

    // 初始化 TTS
    m_tts = new QTextToSpeech(this);
    connect(m_tts, &QTextToSpeech::stateChanged,
            this, &AudioManager::onTtsStateChanged);

    // 设置 TTS 语言为中文（如果可用）
    QVector<QLocale> locales = m_tts->availableLocales();
    for (const QLocale &locale : locales) {
        if (locale.language() == QLocale::Chinese) {
            m_tts->setLocale(locale);
            break;
        }
    }
}

AudioManager::~AudioManager() {
    stop();
}

void AudioManager::announce(const Checkpoint &cp) {
    if (!cp.audioFilePath.isEmpty() && QFileInfo::exists(cp.audioFilePath)) {
        // 优先播放绑定的音频文件
        playAudioFile(cp.audioFilePath);
        emit announcementStarted(QString("[音频] %1").arg(cp.name));
    } else if (!cp.ttsText.isEmpty()) {
        // 降级使用 TTS
        speak(cp.ttsText);
        emit announcementStarted(QString("[TTS] %1").arg(cp.name));
    } else {
        qWarning() << "[Audio] Checkpoint has no audio or TTS text:" << cp.name;
    }
}

void AudioManager::playAudioFile(const QString &filePath) {
    if (m_player->playbackState() == QMediaPlayer::PlayingState)
        m_player->stop();

    m_player->setSource(QUrl::fromLocalFile(filePath));
    m_audio->setVolume(m_volume / 100.0f);
    m_player->play();
    m_busy = true;
    qDebug() << "[Audio] Playing file:" << filePath;
}

void AudioManager::speak(const QString &text) {
    if (m_tts->state() == QTextToSpeech::Speaking)
        m_tts->stop();

    m_tts->setVolume(m_volume / 100.0);
    m_tts->say(text);
    m_busy = true;
    qDebug() << "[Audio] TTS speaking:" << text;
}

void AudioManager::stop() {
    if (m_player && m_player->playbackState() == QMediaPlayer::PlayingState)
        m_player->stop();
    if (m_tts && m_tts->state() == QTextToSpeech::Speaking)
        m_tts->stop();
    m_busy = false;
}

bool AudioManager::isBusy() const {
    return m_busy;
}

void AudioManager::setVolume(int vol) {
    m_volume = qBound(0, vol, 100);
    if (m_audio)  m_audio->setVolume(m_volume / 100.0f);
    if (m_tts)    m_tts->setVolume(m_volume / 100.0);
}

void AudioManager::onPlayerStateChanged(QMediaPlayer::PlaybackState state) {
    if (state == QMediaPlayer::StoppedState) {
        m_busy = false;
        emit announcementFinished();
    }
}

void AudioManager::onTtsStateChanged(QTextToSpeech::State state) {
    if (state == QTextToSpeech::Ready) {
        m_busy = false;
        emit announcementFinished();
    }
}

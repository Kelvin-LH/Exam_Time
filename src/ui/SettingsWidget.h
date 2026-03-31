#pragma once
#include <QWidget>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>

class AudioManager;

class SettingsWidget : public QWidget {
    Q_OBJECT
public:
    explicit SettingsWidget(AudioManager *audioMgr, QWidget *parent = nullptr);

private slots:
    void onVolumeChanged(int val);
    void onTestAudioClicked();
    void onTestTtsClicked();

private:
    void setupUI();

    AudioManager    *m_audioMgr     = nullptr;
    QSlider         *m_volumeSlider = nullptr;
    QLabel          *m_volumeLabel  = nullptr;
    QPushButton     *m_testAudioBtn = nullptr;
    QPushButton     *m_testTtsBtn   = nullptr;
};

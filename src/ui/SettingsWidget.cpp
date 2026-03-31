#include "SettingsWidget.h"
#include "AudioManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QLabel>

SettingsWidget::SettingsWidget(AudioManager *audioMgr, QWidget *parent)
    : QWidget(parent), m_audioMgr(audioMgr)
{
    setupUI();
}

void SettingsWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);

    auto *titleLabel = new QLabel("系统设置", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #7eb8f7;");
    mainLayout->addWidget(titleLabel);

    // 音量设置
    auto *audioGroup = new QGroupBox("音频设置", this);
    auto *audioLayout = new QVBoxLayout(audioGroup);

    auto *volLayout = new QHBoxLayout();
    auto *volLabel = new QLabel("播报音量：", this);
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(80);
    m_volumeSlider->setFixedWidth(260);
    m_volumeLabel = new QLabel("80%", this);
    m_volumeLabel->setFixedWidth(40);
    volLayout->addWidget(volLabel);
    volLayout->addWidget(m_volumeSlider);
    volLayout->addWidget(m_volumeLabel);
    volLayout->addStretch();
    audioLayout->addLayout(volLayout);

    auto *testLayout = new QHBoxLayout();
    m_testAudioBtn = new QPushButton("🔊 测试音频文件播放", this);
    m_testTtsBtn   = new QPushButton("🗣 测试 TTS 语音合成", this);
    testLayout->addWidget(m_testAudioBtn);
    testLayout->addWidget(m_testTtsBtn);
    testLayout->addStretch();
    audioLayout->addLayout(testLayout);

    mainLayout->addWidget(audioGroup);

    // 关于
    auto *aboutGroup = new QGroupBox("关于", this);
    auto *aboutLayout = new QVBoxLayout(aboutGroup);
    auto *aboutLabel = new QLabel(
        "<b>Exam_Time</b> — 考试时间语音播报管理系统<br>"
        "版本：1.0.0<br>"
        "技术栈：C++17 + Qt 5.15 + SQLite3<br>"
        "功能：支持导入音频文件播放（优先）或 TTS 现场合成，"
        "支持考试模板复用、手动时间节点配置、提前结束考试等。<br>"
        "GitHub：<a href='https://github.com/'>Exam_Time</a>",
        this);
    aboutLabel->setTextFormat(Qt::RichText);
    aboutLabel->setWordWrap(true);
    aboutLabel->setStyleSheet("color: #a0b0d0; font-size: 13px; line-height: 1.8;");
    aboutLayout->addWidget(aboutLabel);
    mainLayout->addWidget(aboutGroup);

    mainLayout->addStretch();

    connect(m_volumeSlider, &QSlider::valueChanged, this, &SettingsWidget::onVolumeChanged);
    connect(m_testAudioBtn, &QPushButton::clicked, this, &SettingsWidget::onTestAudioClicked);
    connect(m_testTtsBtn,   &QPushButton::clicked, this, &SettingsWidget::onTestTtsClicked);
}

void SettingsWidget::onVolumeChanged(int val) {
    m_volumeLabel->setText(QString("%1%").arg(val));
    if (m_audioMgr) m_audioMgr->setVolume(val);
}

void SettingsWidget::onTestAudioClicked() {
    if (!m_audioMgr) return;
    QString path = QFileDialog::getOpenFileName(this, "选择测试音频文件", "",
        "音频文件 (*.mp3 *.wav *.ogg *.flac)");
    if (!path.isEmpty())
        m_audioMgr->playAudioFile(path);
}

void SettingsWidget::onTestTtsClicked() {
    if (!m_audioMgr) return;
    m_audioMgr->speak("考试时间语音播报管理系统，TTS 语音合成测试。");
}

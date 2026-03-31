#include "CheckpointEditDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QLabel>

CheckpointEditDialog::CheckpointEditDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("添加时间节点");
    setupUI();
}

CheckpointEditDialog::CheckpointEditDialog(const Checkpoint &cp, QWidget *parent)
    : QDialog(parent), m_checkpoint(cp)
{
    setWindowTitle("编辑时间节点");
    setupUI();
    populateFromCheckpoint(cp);
}

void CheckpointEditDialog::setupUI() {
    setMinimumWidth(520);
    auto *mainLayout = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setSpacing(12);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("如：考试开始、距结束15分钟");

    m_anchorTypeCombo = new QComboBox(this);
    m_anchorTypeCombo->addItems({"开考前（相对）", "开考时刻", "开考后（相对）", "考试结束时刻", "绝对时间"});

    m_offsetSpin = new QSpinBox(this);
    m_offsetSpin->setRange(-300, 300);
    m_offsetSpin->setValue(0);
    m_offsetSpin->setSuffix(" 分钟");

    auto *offsetHint = new QLabel("负数=开考前，正数=开考后（仅相对类型有效）", this);
    offsetHint->setStyleSheet("color: #8899cc; font-size: 11px;");

    m_ttsTextEdit = new QTextEdit(this);
    m_ttsTextEdit->setPlaceholderText("当未绑定音频文件时，将使用此文本进行 TTS 语音合成播报");
    m_ttsTextEdit->setFixedHeight(80);

    auto *audioLayout = new QHBoxLayout();
    m_audioPathEdit = new QLineEdit(this);
    m_audioPathEdit->setPlaceholderText("选择音频文件（优先于TTS）");
    m_browseBtn = new QPushButton("浏览...", this);
    m_browseBtn->setFixedWidth(70);
    audioLayout->addWidget(m_audioPathEdit);
    audioLayout->addWidget(m_browseBtn);

    m_enabledCheck = new QCheckBox("启用此节点", this);
    m_enabledCheck->setChecked(true);

    form->addRow("节点名称：", m_nameEdit);
    form->addRow("锚点类型：", m_anchorTypeCombo);
    form->addRow("时间偏移：", m_offsetSpin);
    form->addRow("",           offsetHint);
    form->addRow("TTS 文本：", m_ttsTextEdit);
    form->addRow("音频文件：", audioLayout);
    form->addRow("",           m_enabledCheck);

    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(btnBox, &QDialogButtonBox::accepted, this, &CheckpointEditDialog::onAccepted);
    connect(btnBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_browseBtn, &QPushButton::clicked, this, &CheckpointEditDialog::onBrowseAudioClicked);

    mainLayout->addLayout(form);
    mainLayout->addWidget(btnBox);
}

void CheckpointEditDialog::populateFromCheckpoint(const Checkpoint &cp) {
    m_nameEdit->setText(cp.name);
    m_anchorTypeCombo->setCurrentIndex(static_cast<int>(cp.anchorType));
    m_offsetSpin->setValue(cp.offsetMinutes);
    m_ttsTextEdit->setPlainText(cp.ttsText);
    m_audioPathEdit->setText(cp.audioFilePath);
    m_enabledCheck->setChecked(cp.enabled);
}

void CheckpointEditDialog::onBrowseAudioClicked() {
    QString path = QFileDialog::getOpenFileName(this, "选择音频文件", "",
        "音频文件 (*.mp3 *.wav *.ogg *.flac *.aac *.m4a)");
    if (!path.isEmpty())
        m_audioPathEdit->setText(path);
}

void CheckpointEditDialog::onAccepted() {
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写节点名称");
        return;
    }
    if (m_ttsTextEdit->toPlainText().trimmed().isEmpty() &&
        m_audioPathEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "请至少填写 TTS 文本或选择音频文件之一");
        return;
    }
    accept();
}

Checkpoint CheckpointEditDialog::getCheckpoint() const {
    Checkpoint cp = m_checkpoint;
    cp.name          = m_nameEdit->text().trimmed();
    cp.anchorType    = static_cast<AnchorType>(m_anchorTypeCombo->currentIndex());
    cp.offsetMinutes = m_offsetSpin->value();
    cp.ttsText       = m_ttsTextEdit->toPlainText().trimmed();
    cp.audioFilePath = m_audioPathEdit->text().trimmed();
    cp.enabled       = m_enabledCheck->isChecked();
    return cp;
}

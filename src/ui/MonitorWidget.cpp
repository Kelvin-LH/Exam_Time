#include "MonitorWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QDateTime>
#include <QFont>

MonitorWidget::MonitorWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void MonitorWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);

    // 顶部时钟区域
    auto *topGroup = new QGroupBox("实时监控", this);
    auto *topLayout = new QVBoxLayout(topGroup);

    m_clockLabel = new QLabel("--:--:--", this);
    QFont clockFont("Microsoft YaHei", 52, QFont::Bold);
    m_clockLabel->setFont(clockFont);
    m_clockLabel->setAlignment(Qt::AlignCenter);
    m_clockLabel->setStyleSheet("color: #7eb8f7;");

    m_subjectLabel = new QLabel("暂无进行中的考试", this);
    QFont subjectFont("Microsoft YaHei", 18);
    m_subjectLabel->setFont(subjectFont);
    m_subjectLabel->setAlignment(Qt::AlignCenter);
    m_subjectLabel->setStyleSheet("color: #a0c8f0;");

    m_statusLabel = new QLabel("状态：待机", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("color: #8899cc; font-size: 14px;");

    m_countdownLabel = new QLabel("--", this);
    QFont countdownFont("Microsoft YaHei", 28, QFont::Bold);
    m_countdownLabel->setFont(countdownFont);
    m_countdownLabel->setAlignment(Qt::AlignCenter);
    m_countdownLabel->setStyleSheet("color: #f0c060;");

    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setFixedHeight(12);
    m_progressBar->setTextVisible(false);

    topLayout->addWidget(m_clockLabel);
    topLayout->addWidget(m_subjectLabel);
    topLayout->addWidget(m_statusLabel);
    topLayout->addSpacing(8);
    topLayout->addWidget(m_countdownLabel);
    topLayout->addWidget(m_progressBar);

    // 时间节点列表
    auto *cpGroup = new QGroupBox("时间节点", this);
    auto *cpLayout = new QVBoxLayout(cpGroup);

    m_checkpointTable = new QTableWidget(0, 4, this);
    m_checkpointTable->setHorizontalHeaderLabels({"节点名称", "触发时间", "播报内容", "状态"});
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_checkpointTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_checkpointTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_checkpointTable->verticalHeader()->setVisible(false);
    cpLayout->addWidget(m_checkpointTable);

    // 日志区域
    m_logLabel = new QLabel("", this);
    m_logLabel->setWordWrap(true);
    m_logLabel->setStyleSheet("color: #a0d0a0; font-size: 13px; padding: 6px; "
                               "background-color: #1a2030; border-radius: 4px;");

    // 控制按钮区域
    auto *btnLayout = new QHBoxLayout();
    m_startBtn = new QPushButton("▶  开始监控", this);
    m_startBtn->setObjectName("startBtn");
    m_startBtn->setFixedHeight(44);

    m_forceFinishBtn = new QPushButton("⏹  提前结束考试", this);
    m_forceFinishBtn->setObjectName("dangerBtn");
    m_forceFinishBtn->setFixedHeight(44);
    m_forceFinishBtn->setEnabled(false);

    btnLayout->addStretch();
    btnLayout->addWidget(m_startBtn);
    btnLayout->addSpacing(12);
    btnLayout->addWidget(m_forceFinishBtn);
    btnLayout->addStretch();

    connect(m_startBtn, &QPushButton::clicked, this, &MonitorWidget::onStartClicked);
    connect(m_forceFinishBtn, &QPushButton::clicked, this, &MonitorWidget::onForceFinishClicked);

    mainLayout->addWidget(topGroup, 2);
    mainLayout->addWidget(cpGroup, 3);
    mainLayout->addWidget(m_logLabel);
    mainLayout->addLayout(btnLayout);
}

void MonitorWidget::setSession(const ExamSession &session) {
    m_session    = session;
    m_hasSession = true;
    m_subjectLabel->setText(session.subject.isEmpty() ? session.templateName : session.subject);
    m_statusLabel->setText(QString("状态：%1  |  考场：%2  |  开考：%3  |  结束：%4")
                               .arg(session.statusText())
                               .arg(session.room.isEmpty() ? "—" : session.room)
                               .arg(session.startTime.toString("HH:mm"))
                               .arg(session.endTime.toString("HH:mm")));
    m_startBtn->setEnabled(session.status == SessionStatus::Pending);
    m_forceFinishBtn->setEnabled(false);
    refreshCheckpointTable();
}

void MonitorWidget::clearSession() {
    m_hasSession = false;
    m_subjectLabel->setText("暂无进行中的考试");
    m_statusLabel->setText("状态：待机");
    m_countdownLabel->setText("--");
    m_progressBar->setValue(0);
    m_checkpointTable->setRowCount(0);
    m_startBtn->setEnabled(false);
    m_forceFinishBtn->setEnabled(false);
}

void MonitorWidget::refreshCheckpointTable() {
    m_checkpointTable->setRowCount(0);
    for (const Checkpoint &cp : m_session.checkpoints) {
        if (!cp.enabled) continue;
        int row = m_checkpointTable->rowCount();
        m_checkpointTable->insertRow(row);

        // 计算触发时间
        QDateTime triggerTime;
        switch (cp.anchorType) {
            case AnchorType::ExamStart:
                triggerTime = m_session.startTime; break;
            case AnchorType::ExamEnd:
                triggerTime = m_session.endTime.addSecs(static_cast<qint64>(cp.offsetMinutes) * 60); break;
            default:
                triggerTime = m_session.startTime.addSecs(static_cast<qint64>(cp.offsetMinutes) * 60); break;
        }

        m_checkpointTable->setItem(row, 0, new QTableWidgetItem(cp.name));
        m_checkpointTable->setItem(row, 1, new QTableWidgetItem(triggerTime.toString("HH:mm:ss")));
        QString content = cp.audioFilePath.isEmpty() ? cp.ttsText : "[音频] " + cp.audioFilePath.section('/', -1);
        m_checkpointTable->setItem(row, 2, new QTableWidgetItem(content));
        m_checkpointTable->setItem(row, 3, new QTableWidgetItem("等待中"));
    }
}

void MonitorWidget::updateTick(const QDateTime &now, int remainingSecs) {
    m_clockLabel->setText(now.toString("HH:mm:ss"));

    if (!m_hasSession) return;

    int totalSecs = static_cast<int>(m_session.startTime.secsTo(m_session.endTime));
    int elapsed   = static_cast<int>(m_session.startTime.secsTo(now));
    if (totalSecs > 0) {
        int pct = qBound(0, elapsed * 100 / totalSecs, 100);
        m_progressBar->setValue(pct);
    }

    if (remainingSecs > 0) {
        int h = remainingSecs / 3600;
        int m = (remainingSecs % 3600) / 60;
        int s = remainingSecs % 60;
        if (h > 0)
            m_countdownLabel->setText(QString("距结束 %1:%2:%3")
                                          .arg(h).arg(m, 2, 10, QChar('0')).arg(s, 2, 10, QChar('0')));
        else
            m_countdownLabel->setText(QString("距结束 %1:%2")
                                          .arg(m, 2, 10, QChar('0')).arg(s, 2, 10, QChar('0')));

        // 最后15分钟变红色警告
        if (remainingSecs <= 900)
            m_countdownLabel->setStyleSheet("color: #f06060; font-size: 28px; font-weight: bold;");
        else
            m_countdownLabel->setStyleSheet("color: #f0c060; font-size: 28px; font-weight: bold;");
    } else {
        m_countdownLabel->setText("考试已结束");
        m_countdownLabel->setStyleSheet("color: #a0d0a0; font-size: 28px; font-weight: bold;");
    }
}

void MonitorWidget::markCheckpointFired(const Checkpoint &cp) {
    // 在表格中标记已触发的节点
    for (int row = 0; row < m_checkpointTable->rowCount(); ++row) {
        if (m_checkpointTable->item(row, 0) &&
            m_checkpointTable->item(row, 0)->text() == cp.name) {
            auto *statusItem = new QTableWidgetItem("已播报 ✓");
            statusItem->setForeground(QColor("#a0d0a0"));
            m_checkpointTable->setItem(row, 3, statusItem);
            break;
        }
    }
    m_logLabel->setText(QString("最新播报：[%1] %2")
                            .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
                            .arg(cp.name));
}

void MonitorWidget::onStartClicked() {
    if (!m_hasSession) return;
    m_startBtn->setEnabled(false);
    m_forceFinishBtn->setEnabled(true);
    m_statusLabel->setText(QString("状态：进行中  |  考场：%1  |  开考：%2  |  结束：%3")
                               .arg(m_session.room.isEmpty() ? "—" : m_session.room)
                               .arg(m_session.startTime.toString("HH:mm"))
                               .arg(m_session.endTime.toString("HH:mm")));
    emit startSessionRequested(m_session);
}

void MonitorWidget::onForceFinishClicked() {
    emit forceFinishRequested();
    m_forceFinishBtn->setEnabled(false);
}

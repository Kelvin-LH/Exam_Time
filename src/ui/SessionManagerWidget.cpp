#include "SessionManagerWidget.h"
#include "SessionEditDialog.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>

SessionManagerWidget::SessionManagerWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    loadSessions();
}

void SessionManagerWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(12);

    auto *titleLabel = new QLabel("考试场次管理", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #7eb8f7;");
    mainLayout->addWidget(titleLabel);

    // 工具栏
    auto *toolLayout = new QHBoxLayout();
    m_addBtn    = new QPushButton("+ 新建场次", this);
    m_editBtn   = new QPushButton("✏ 编辑", this);
    m_deleteBtn = new QPushButton("🗑 删除", this);
    m_deleteBtn->setObjectName("dangerBtn");
    m_monitorBtn = new QPushButton("📊 进入监控", this);
    m_monitorBtn->setObjectName("startBtn");

    toolLayout->addWidget(m_addBtn);
    toolLayout->addWidget(m_editBtn);
    toolLayout->addWidget(m_deleteBtn);
    toolLayout->addStretch();
    toolLayout->addWidget(m_monitorBtn);
    mainLayout->addLayout(toolLayout);

    // 表格
    m_table = new QTableWidget(0, 7, this);
    m_table->setHorizontalHeaderLabels({"ID", "科目", "考场", "开考时间", "结束时间", "模板", "状态"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->verticalHeader()->setVisible(false);
    mainLayout->addWidget(m_table);

    connect(m_addBtn,    &QPushButton::clicked, this, &SessionManagerWidget::onAddClicked);
    connect(m_editBtn,   &QPushButton::clicked, this, &SessionManagerWidget::onEditClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &SessionManagerWidget::onDeleteClicked);
    connect(m_monitorBtn,&QPushButton::clicked, this, &SessionManagerWidget::onMonitorClicked);
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, &SessionManagerWidget::onTableDoubleClicked);
}

void SessionManagerWidget::loadSessions() {
    m_sessions = DatabaseManager::instance().loadAllSessions();
    m_table->setRowCount(0);
    for (const ExamSession &s : m_sessions) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(s.id)));
        m_table->setItem(row, 1, new QTableWidgetItem(s.subject));
        m_table->setItem(row, 2, new QTableWidgetItem(s.room));
        m_table->setItem(row, 3, new QTableWidgetItem(s.startTime.toString("yyyy-MM-dd HH:mm")));
        m_table->setItem(row, 4, new QTableWidgetItem(s.endTime.toString("yyyy-MM-dd HH:mm")));
        m_table->setItem(row, 5, new QTableWidgetItem(s.templateName));
        auto *statusItem = new QTableWidgetItem(s.statusText());
        if (s.status == SessionStatus::Running)
            statusItem->setForeground(QColor("#a0d0a0"));
        else if (s.status == SessionStatus::Finished)
            statusItem->setForeground(QColor("#8899cc"));
        m_table->setItem(row, 6, statusItem);
    }
}

void SessionManagerWidget::refresh() {
    loadSessions();
}

void SessionManagerWidget::onAddClicked() {
    SessionEditDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        ExamSession s = dlg.getSession();
        DatabaseManager::instance().saveSession(s);
        loadSessions();
    }
}

void SessionManagerWidget::onEditClicked() {
    int row = m_table->currentRow();
    if (row < 0 || row >= m_sessions.size()) {
        QMessageBox::information(this, "提示", "请先选择一个场次");
        return;
    }
    SessionEditDialog dlg(m_sessions[row], this);
    if (dlg.exec() == QDialog::Accepted) {
        ExamSession s = dlg.getSession();
        DatabaseManager::instance().saveSession(s);
        loadSessions();
    }
}

void SessionManagerWidget::onDeleteClicked() {
    int row = m_table->currentRow();
    if (row < 0 || row >= m_sessions.size()) {
        QMessageBox::information(this, "提示", "请先选择一个场次");
        return;
    }
    auto ret = QMessageBox::question(this, "确认删除",
        QString("确定要删除场次「%1」吗？").arg(m_sessions[row].subject));
    if (ret == QMessageBox::Yes) {
        DatabaseManager::instance().deleteSession(m_sessions[row].id);
        loadSessions();
    }
}

void SessionManagerWidget::onMonitorClicked() {
    int row = m_table->currentRow();
    if (row < 0 || row >= m_sessions.size()) {
        QMessageBox::information(this, "提示", "请先选择一个场次");
        return;
    }
    emit monitorSession(m_sessions[row]);
}

void SessionManagerWidget::onTableDoubleClicked(int row, int /*col*/) {
    if (row < 0 || row >= m_sessions.size()) return;
    emit monitorSession(m_sessions[row]);
}

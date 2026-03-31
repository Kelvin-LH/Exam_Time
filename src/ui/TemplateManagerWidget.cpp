#include "TemplateManagerWidget.h"
#include "TemplateEditDialog.h"
#include "CheckpointEditDialog.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>

TemplateManagerWidget::TemplateManagerWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    loadTemplates();
}

void TemplateManagerWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(12);

    auto *titleLabel = new QLabel("考试模板管理", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #7eb8f7;");
    mainLayout->addWidget(titleLabel);

    auto *splitter = new QSplitter(Qt::Horizontal, this);

    // 左侧：模板列表
    auto *leftWidget = new QWidget(splitter);
    auto *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    auto *tmplLabel = new QLabel("模板列表", leftWidget);
    tmplLabel->setStyleSheet("font-size: 13px; color: #8899cc;");
    leftLayout->addWidget(tmplLabel);

    m_templateList = new QListWidget(leftWidget);
    leftLayout->addWidget(m_templateList);

    auto *tmplBtnLayout = new QHBoxLayout();
    m_addTmplBtn    = new QPushButton("+ 新建", leftWidget);
    m_editTmplBtn   = new QPushButton("✏ 编辑", leftWidget);
    m_deleteTmplBtn = new QPushButton("🗑 删除", leftWidget);
    m_deleteTmplBtn->setObjectName("dangerBtn");
    tmplBtnLayout->addWidget(m_addTmplBtn);
    tmplBtnLayout->addWidget(m_editTmplBtn);
    tmplBtnLayout->addWidget(m_deleteTmplBtn);
    leftLayout->addLayout(tmplBtnLayout);

    // 右侧：节点配置
    auto *rightWidget = new QWidget(splitter);
    auto *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    m_tmplDetailLabel = new QLabel("请选择一个模板", rightWidget);
    m_tmplDetailLabel->setStyleSheet("font-size: 13px; color: #8899cc;");
    rightLayout->addWidget(m_tmplDetailLabel);

    m_checkpointTable = new QTableWidget(0, 5, rightWidget);
    m_checkpointTable->setHorizontalHeaderLabels({"节点名称", "锚点类型", "偏移(分钟)", "播报内容/音频", "启用"});
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_checkpointTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_checkpointTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_checkpointTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_checkpointTable->verticalHeader()->setVisible(false);
    rightLayout->addWidget(m_checkpointTable);

    auto *cpBtnLayout = new QHBoxLayout();
    m_addCpBtn    = new QPushButton("+ 添加节点", rightWidget);
    m_editCpBtn   = new QPushButton("✏ 编辑节点", rightWidget);
    m_deleteCpBtn = new QPushButton("🗑 删除节点", rightWidget);
    m_deleteCpBtn->setObjectName("dangerBtn");
    cpBtnLayout->addWidget(m_addCpBtn);
    cpBtnLayout->addWidget(m_editCpBtn);
    cpBtnLayout->addWidget(m_deleteCpBtn);
    cpBtnLayout->addStretch();
    rightLayout->addLayout(cpBtnLayout);

    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setSizes({280, 700});
    mainLayout->addWidget(splitter);

    // 连接信号
    connect(m_templateList, &QListWidget::currentRowChanged,
            this, &TemplateManagerWidget::onTemplateSelected);
    connect(m_addTmplBtn,    &QPushButton::clicked, this, &TemplateManagerWidget::onAddTemplateClicked);
    connect(m_editTmplBtn,   &QPushButton::clicked, this, &TemplateManagerWidget::onEditTemplateClicked);
    connect(m_deleteTmplBtn, &QPushButton::clicked, this, &TemplateManagerWidget::onDeleteTemplateClicked);
    connect(m_addCpBtn,    &QPushButton::clicked, this, &TemplateManagerWidget::onAddCheckpointClicked);
    connect(m_editCpBtn,   &QPushButton::clicked, this, &TemplateManagerWidget::onEditCheckpointClicked);
    connect(m_deleteCpBtn, &QPushButton::clicked, this, &TemplateManagerWidget::onDeleteCheckpointClicked);
}

void TemplateManagerWidget::loadTemplates() {
    m_templates = DatabaseManager::instance().loadAllTemplates();
    m_templateList->clear();
    for (const ExamTemplate &t : m_templates) {
        m_templateList->addItem(QString("%1  (%2分钟)").arg(t.name).arg(t.durationMinutes));
    }
    m_checkpointTable->setRowCount(0);
    m_selectedTemplateIndex = -1;
}

void TemplateManagerWidget::refresh() {
    loadTemplates();
}

void TemplateManagerWidget::onTemplateSelected(int row) {
    m_selectedTemplateIndex = row;
    if (row < 0 || row >= m_templates.size()) return;
    const ExamTemplate &t = m_templates[row];
    m_tmplDetailLabel->setText(QString("模板：%1  |  科目：%2  |  时长：%3 分钟  |  %4")
                                    .arg(t.name).arg(t.subject).arg(t.durationMinutes).arg(t.description));
    refreshCheckpointTable(t);
}

void TemplateManagerWidget::refreshCheckpointTable(const ExamTemplate &tmpl) {
    m_checkpointTable->setRowCount(0);
    static const QStringList anchorNames = {"开考前(相对)", "开考时刻", "开考后(相对)", "考试结束", "绝对时间"};
    for (const Checkpoint &cp : tmpl.checkpoints) {
        int row = m_checkpointTable->rowCount();
        m_checkpointTable->insertRow(row);
        m_checkpointTable->setItem(row, 0, new QTableWidgetItem(cp.name));
        int anchorIdx = static_cast<int>(cp.anchorType);
        m_checkpointTable->setItem(row, 1, new QTableWidgetItem(
            anchorIdx < anchorNames.size() ? anchorNames[anchorIdx] : ""));
        m_checkpointTable->setItem(row, 2, new QTableWidgetItem(QString::number(cp.offsetMinutes)));
        QString content = cp.audioFilePath.isEmpty() ? cp.ttsText : "[音频] " + cp.audioFilePath.section('/', -1).section('\\', -1);
        m_checkpointTable->setItem(row, 3, new QTableWidgetItem(content));
        m_checkpointTable->setItem(row, 4, new QTableWidgetItem(cp.enabled ? "✓" : "✗"));
    }
}

void TemplateManagerWidget::onAddTemplateClicked() {
    TemplateEditDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        ExamTemplate t = dlg.getTemplate();
        DatabaseManager::instance().saveTemplate(t);
        loadTemplates();
    }
}

void TemplateManagerWidget::onEditTemplateClicked() {
    if (m_selectedTemplateIndex < 0 || m_selectedTemplateIndex >= m_templates.size()) {
        QMessageBox::information(this, "提示", "请先选择一个模板");
        return;
    }
    TemplateEditDialog dlg(m_templates[m_selectedTemplateIndex], this);
    if (dlg.exec() == QDialog::Accepted) {
        ExamTemplate t = dlg.getTemplate();
        // 保留原有节点
        t.checkpoints = m_templates[m_selectedTemplateIndex].checkpoints;
        DatabaseManager::instance().saveTemplate(t);
        loadTemplates();
    }
}

void TemplateManagerWidget::onDeleteTemplateClicked() {
    if (m_selectedTemplateIndex < 0 || m_selectedTemplateIndex >= m_templates.size()) {
        QMessageBox::information(this, "提示", "请先选择一个模板");
        return;
    }
    auto ret = QMessageBox::question(this, "确认删除",
        QString("确定要删除模板「%1」吗？").arg(m_templates[m_selectedTemplateIndex].name));
    if (ret == QMessageBox::Yes) {
        DatabaseManager::instance().deleteTemplate(m_templates[m_selectedTemplateIndex].id);
        loadTemplates();
    }
}

void TemplateManagerWidget::onAddCheckpointClicked() {
    if (m_selectedTemplateIndex < 0 || m_selectedTemplateIndex >= m_templates.size()) {
        QMessageBox::information(this, "提示", "请先选择一个模板");
        return;
    }
    CheckpointEditDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Checkpoint cp = dlg.getCheckpoint();
        // 生成唯一ID
        int maxId = 0;
        for (const auto &c : m_templates[m_selectedTemplateIndex].checkpoints)
            maxId = qMax(maxId, c.id);
        cp.id = maxId + 1;
        m_templates[m_selectedTemplateIndex].checkpoints.append(cp);
        DatabaseManager::instance().saveTemplate(m_templates[m_selectedTemplateIndex]);
        refreshCheckpointTable(m_templates[m_selectedTemplateIndex]);
    }
}

void TemplateManagerWidget::onEditCheckpointClicked() {
    if (m_selectedTemplateIndex < 0 || m_selectedTemplateIndex >= m_templates.size()) {
        QMessageBox::information(this, "提示", "请先选择一个模板");
        return;
    }
    int cpRow = m_checkpointTable->currentRow();
    if (cpRow < 0 || cpRow >= m_templates[m_selectedTemplateIndex].checkpoints.size()) {
        QMessageBox::information(this, "提示", "请先选择一个节点");
        return;
    }
    CheckpointEditDialog dlg(m_templates[m_selectedTemplateIndex].checkpoints[cpRow], this);
    if (dlg.exec() == QDialog::Accepted) {
        m_templates[m_selectedTemplateIndex].checkpoints[cpRow] = dlg.getCheckpoint();
        DatabaseManager::instance().saveTemplate(m_templates[m_selectedTemplateIndex]);
        refreshCheckpointTable(m_templates[m_selectedTemplateIndex]);
    }
}

void TemplateManagerWidget::onDeleteCheckpointClicked() {
    if (m_selectedTemplateIndex < 0 || m_selectedTemplateIndex >= m_templates.size()) {
        QMessageBox::information(this, "提示", "请先选择一个模板");
        return;
    }
    int cpRow = m_checkpointTable->currentRow();
    if (cpRow < 0 || cpRow >= m_templates[m_selectedTemplateIndex].checkpoints.size()) {
        QMessageBox::information(this, "提示", "请先选择一个节点");
        return;
    }
    m_templates[m_selectedTemplateIndex].checkpoints.removeAt(cpRow);
    DatabaseManager::instance().saveTemplate(m_templates[m_selectedTemplateIndex]);
    refreshCheckpointTable(m_templates[m_selectedTemplateIndex]);
}

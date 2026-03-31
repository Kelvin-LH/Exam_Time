#include "SessionEditDialog.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QMessageBox>

SessionEditDialog::SessionEditDialog(QWidget *parent)
    : QDialog(parent), m_editMode(false)
{
    setWindowTitle("新建考试场次");
    setupUI();
    loadTemplates();
}

SessionEditDialog::SessionEditDialog(const ExamSession &session, QWidget *parent)
    : QDialog(parent), m_session(session), m_editMode(true)
{
    setWindowTitle("编辑考试场次");
    setupUI();
    loadTemplates();
    populateFromSession(session);
}

void SessionEditDialog::setupUI() {
    setMinimumWidth(480);
    auto *mainLayout = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setSpacing(12);

    m_subjectEdit   = new QLineEdit(this);
    m_subjectEdit->setPlaceholderText("如：语文、数学、英语");
    m_roomEdit      = new QLineEdit(this);
    m_roomEdit->setPlaceholderText("如：101考场");
    m_startTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    m_startTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    m_startTimeEdit->setCalendarPopup(true);
    m_templateCombo = new QComboBox(this);

    form->addRow("科目名称：", m_subjectEdit);
    form->addRow("考场/教室：", m_roomEdit);
    form->addRow("开考时间：", m_startTimeEdit);
    form->addRow("使用模板：", m_templateCombo);

    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(btnBox, &QDialogButtonBox::accepted, this, &SessionEditDialog::onAccepted);
    connect(btnBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addLayout(form);
    mainLayout->addWidget(btnBox);
}

void SessionEditDialog::loadTemplates() {
    m_templates = DatabaseManager::instance().loadAllTemplates();
    m_templateCombo->clear();
    for (const ExamTemplate &t : m_templates) {
        m_templateCombo->addItem(QString("%1 (%2分钟)").arg(t.name).arg(t.durationMinutes));
    }
}

void SessionEditDialog::populateFromSession(const ExamSession &session) {
    m_subjectEdit->setText(session.subject);
    m_roomEdit->setText(session.room);
    m_startTimeEdit->setDateTime(session.startTime);
    // 选中对应模板
    for (int i = 0; i < m_templates.size(); ++i) {
        if (m_templates[i].id == session.templateId) {
            m_templateCombo->setCurrentIndex(i);
            break;
        }
    }
}

void SessionEditDialog::onAccepted() {
    if (m_subjectEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写科目名称");
        return;
    }
    if (m_templates.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先在"模板管理"中创建至少一个考试模板");
        return;
    }
    accept();
}

ExamSession SessionEditDialog::getSession() const {
    ExamSession s = m_session;
    s.subject   = m_subjectEdit->text().trimmed();
    s.room      = m_roomEdit->text().trimmed();
    s.startTime = m_startTimeEdit->dateTime();

    int idx = m_templateCombo->currentIndex();
    if (idx >= 0 && idx < m_templates.size()) {
        const ExamTemplate &tmpl = m_templates[idx];
        s.templateId   = tmpl.id;
        s.templateName = tmpl.name;
        s.endTime      = s.startTime.addSecs(static_cast<qint64>(tmpl.durationMinutes) * 60);
        // 复制模板的节点
        s.checkpoints  = tmpl.checkpoints;
    }
    s.status = SessionStatus::Pending;
    return s;
}

void SessionEditDialog::onTemplateChanged(int /*index*/) {}

#include "TemplateEditDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>

TemplateEditDialog::TemplateEditDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("新建考试模板");
    setupUI();
}

TemplateEditDialog::TemplateEditDialog(const ExamTemplate &tmpl, QWidget *parent)
    : QDialog(parent), m_template(tmpl)
{
    setWindowTitle("编辑考试模板");
    setupUI();
    populateFromTemplate(tmpl);
}

void TemplateEditDialog::setupUI() {
    setMinimumWidth(440);
    auto *mainLayout = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setSpacing(12);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("如：标准笔试流程、英语听力考试");

    m_subjectEdit = new QLineEdit(this);
    m_subjectEdit->setPlaceholderText("如：语文（可选）");

    m_durationSpin = new QSpinBox(this);
    m_durationSpin->setRange(10, 600);
    m_durationSpin->setValue(120);
    m_durationSpin->setSuffix(" 分钟");

    m_descEdit = new QTextEdit(this);
    m_descEdit->setPlaceholderText("模板说明（可选）");
    m_descEdit->setFixedHeight(80);

    form->addRow("模板名称：", m_nameEdit);
    form->addRow("默认科目：", m_subjectEdit);
    form->addRow("考试时长：", m_durationSpin);
    form->addRow("说明：",     m_descEdit);

    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(btnBox, &QDialogButtonBox::accepted, this, &TemplateEditDialog::onAccepted);
    connect(btnBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addLayout(form);
    mainLayout->addWidget(btnBox);
}

void TemplateEditDialog::populateFromTemplate(const ExamTemplate &tmpl) {
    m_nameEdit->setText(tmpl.name);
    m_subjectEdit->setText(tmpl.subject);
    m_durationSpin->setValue(tmpl.durationMinutes);
    m_descEdit->setPlainText(tmpl.description);
}

void TemplateEditDialog::onAccepted() {
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写模板名称");
        return;
    }
    accept();
}

ExamTemplate TemplateEditDialog::getTemplate() const {
    ExamTemplate t = m_template;
    t.name            = m_nameEdit->text().trimmed();
    t.subject         = m_subjectEdit->text().trimmed();
    t.durationMinutes = m_durationSpin->value();
    t.description     = m_descEdit->toPlainText().trimmed();
    return t;
}

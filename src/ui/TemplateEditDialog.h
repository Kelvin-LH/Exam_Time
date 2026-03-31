#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include "DataModels.h"

class TemplateEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit TemplateEditDialog(QWidget *parent = nullptr);
    explicit TemplateEditDialog(const ExamTemplate &tmpl, QWidget *parent = nullptr);

    ExamTemplate getTemplate() const;

private slots:
    void onAccepted();

private:
    void setupUI();
    void populateFromTemplate(const ExamTemplate &tmpl);

    QLineEdit   *m_nameEdit     = nullptr;
    QLineEdit   *m_subjectEdit  = nullptr;
    QSpinBox    *m_durationSpin = nullptr;
    QTextEdit   *m_descEdit     = nullptr;
    QPushButton *m_okBtn        = nullptr;
    QPushButton *m_cancelBtn    = nullptr;

    ExamTemplate m_template;
};

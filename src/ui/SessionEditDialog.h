#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include "DataModels.h"

class SessionEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit SessionEditDialog(QWidget *parent = nullptr);
    explicit SessionEditDialog(const ExamSession &session, QWidget *parent = nullptr);

    ExamSession getSession() const;

private slots:
    void onTemplateChanged(int index);
    void onAccepted();

private:
    void setupUI();
    void loadTemplates();
    void populateFromSession(const ExamSession &session);

    QLineEdit       *m_subjectEdit  = nullptr;
    QLineEdit       *m_roomEdit     = nullptr;
    QDateTimeEdit   *m_startTimeEdit= nullptr;
    QComboBox       *m_templateCombo= nullptr;
    QPushButton     *m_okBtn        = nullptr;
    QPushButton     *m_cancelBtn    = nullptr;

    QList<ExamTemplate> m_templates;
    ExamSession         m_session;
    bool                m_editMode  = false;
};

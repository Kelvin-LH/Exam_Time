#pragma once
#include <QWidget>
#include <QListWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include "DataModels.h"

class TemplateManagerWidget : public QWidget {
    Q_OBJECT
public:
    explicit TemplateManagerWidget(QWidget *parent = nullptr);
    void refresh();

private slots:
    void onAddTemplateClicked();
    void onEditTemplateClicked();
    void onDeleteTemplateClicked();
    void onTemplateSelected(int row);
    void onAddCheckpointClicked();
    void onEditCheckpointClicked();
    void onDeleteCheckpointClicked();

private:
    void setupUI();
    void loadTemplates();
    void refreshCheckpointTable(const ExamTemplate &tmpl);

    QListWidget     *m_templateList     = nullptr;
    QPushButton     *m_addTmplBtn       = nullptr;
    QPushButton     *m_editTmplBtn      = nullptr;
    QPushButton     *m_deleteTmplBtn    = nullptr;

    QLabel          *m_tmplDetailLabel  = nullptr;
    QTableWidget    *m_checkpointTable  = nullptr;
    QPushButton     *m_addCpBtn         = nullptr;
    QPushButton     *m_editCpBtn        = nullptr;
    QPushButton     *m_deleteCpBtn      = nullptr;

    QList<ExamTemplate> m_templates;
    int m_selectedTemplateIndex = -1;
};

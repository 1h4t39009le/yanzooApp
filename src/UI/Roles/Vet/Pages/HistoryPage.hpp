#ifndef HISTORYPAGE_HPP
#define HISTORYPAGE_HPP

#include <QList>

#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

class ListPageWidget;

class HistoryPage : public TrWidget
{
    Q_OBJECT

public:
    explicit HistoryPage(QWidget* parent = nullptr);
    ~HistoryPage() override;

    void setHistory(const QList<VetData::MedicalHistoryEntry>& history);
    void setUnavailable();

protected:
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<VetData::MedicalHistoryEntry> m_history;
};

#endif // HISTORYPAGE_HPP

#include "HistoryPage.hpp"

#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

HistoryPage::HistoryPage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    setUnavailable();
}

HistoryPage::~HistoryPage() = default;

void HistoryPage::setHistory(const QList<VetData::MedicalHistoryEntry>& history)
{
    m_history = history;
    rebuild();
}

void HistoryPage::setUnavailable()
{
    m_history.clear();
    m_list->setUnavailable();
}

void HistoryPage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    rebuild();
}

QString HistoryPage::emptyText() const
{
    return tr("No history entries for this animal");
}

void HistoryPage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_history,
                          [this](const VetData::MedicalHistoryEntry& entry) {
                              return ListPageItem{
                                  {},
                                  entry.type,
                                  tr("%1 — %2")
                                      .arg(entry.date.toString(QStringLiteral("dd.MM.yyyy HH:mm")))
                                      .arg(entry.result),
                                  entry.date.toString(QStringLiteral("HH:mm"))};
                          });
    m_list->setItems(items);
}

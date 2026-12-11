#include "EnclosurePage.hpp"

#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

EnclosurePage::EnclosurePage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    connect(m_list, &ListPageWidget::itemClicked,
            this, &EnclosurePage::enclosureSelected);

    setUnavailable();
}

EnclosurePage::~EnclosurePage() = default;

void EnclosurePage::setEnclosures(const QList<KeeperData::EnclosureInfo>& enclosures)
{
    m_enclosures = enclosures;
    rebuild();
}

void EnclosurePage::setUnavailable()
{
    m_enclosures.clear();
    m_list->setUnavailable();
}

void EnclosurePage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    m_list->clearSelection();
}

void EnclosurePage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    rebuild();
}

QString EnclosurePage::emptyText() const
{
    return tr("No enclosures assigned");
}

void EnclosurePage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_enclosures,
                          [this](const KeeperData::EnclosureInfo& enclosure) {
                              return ListPageItem{
                                  enclosure.id,
                                  enclosure.name,
                                  tr("Animals: %1").arg(enclosure.animalCount),
                                  {}};
                          });
    m_list->setItems(items);
}

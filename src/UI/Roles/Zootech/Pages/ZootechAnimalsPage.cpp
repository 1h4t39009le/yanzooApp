#include "ZootechAnimalsPage.hpp"

#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

ZootechAnimalsPage::ZootechAnimalsPage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    connect(m_list, &ListPageWidget::itemClicked,
            this, &ZootechAnimalsPage::animalSelected);

    setUnavailable();
}

ZootechAnimalsPage::~ZootechAnimalsPage() = default;

void ZootechAnimalsPage::setAnimals(const QList<ZootechData::AnimalInfo>& animals)
{
    m_animals = animals;
    rebuild();
}

void ZootechAnimalsPage::setUnavailable()
{
    m_animals.clear();
    m_list->setUnavailable();
}

void ZootechAnimalsPage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    m_list->clearSelection();
}

void ZootechAnimalsPage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    rebuild();
}

QString ZootechAnimalsPage::emptyText() const
{
    return tr("No animals in this enclosure");
}

void ZootechAnimalsPage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_animals,
                          [this](const ZootechData::AnimalInfo& animal) {
                              return ListPageItem{
                                  animal.id,
                                  animal.nickname.isEmpty() ? animal.species : animal.nickname,
                                  tr("%1, age %2").arg(animal.species).arg(animal.age),
                                  {}};
                          });
    m_list->setItems(items);
}

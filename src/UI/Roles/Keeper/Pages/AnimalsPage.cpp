#include "AnimalsPage.hpp"

#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

AnimalsPage::AnimalsPage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    connect(m_list, &ListPageWidget::itemClicked,
            this, &AnimalsPage::animalSelected);

    setUnavailable();
}

AnimalsPage::~AnimalsPage() = default;

void AnimalsPage::setAnimals(const QList<KeeperData::AnimalInfo>& animals)
{
    m_animals = animals;
    rebuild();
}

void AnimalsPage::setUnavailable()
{
    m_animals.clear();
    m_list->setUnavailable();
}

void AnimalsPage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    m_list->clearSelection();
}

void AnimalsPage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    rebuild();
}

QString AnimalsPage::emptyText() const
{
    return tr("No animals in this enclosure");
}

void AnimalsPage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_animals,
                          [this](const KeeperData::AnimalInfo& animal) {
                              return ListPageItem{
                                  animal.id,
                                  animal.nickname,
                                  tr("%1, age %2, fed %3 h ago")
                                      .arg(animal.species)
                                      .arg(animal.age)
                                      .arg(animal.hoursSinceFed),
                                  {}};
                          });
    m_list->setItems(items);
}

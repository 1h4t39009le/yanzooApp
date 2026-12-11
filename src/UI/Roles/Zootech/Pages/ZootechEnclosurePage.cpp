#include "ZootechEnclosurePage.hpp"

#include <QAction>
#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

ZootechEnclosurePage::ZootechEnclosurePage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    m_registerAdmission = new QAction(tr("Register admission"), this);
    m_registerEnclosure = new QAction(tr("Register enclosure"), this);
    m_registerRation = new QAction(tr("Register ration"), this);

    connect(m_registerAdmission, &QAction::triggered,
            this, &ZootechEnclosurePage::admissionRegistrationRequested);
    connect(m_registerEnclosure, &QAction::triggered,
            this, &ZootechEnclosurePage::enclosureRegistrationRequested);
    connect(m_registerRation, &QAction::triggered,
            this, &ZootechEnclosurePage::rationRegistrationRequested);

    connect(m_list, &ListPageWidget::itemClicked,
            this, &ZootechEnclosurePage::enclosureSelected);

    setUnavailable();
}

ZootechEnclosurePage::~ZootechEnclosurePage() = default;

QList<QAction*> ZootechEnclosurePage::actions() const
{
    return {m_registerAdmission, m_registerEnclosure, m_registerRation};
}

void ZootechEnclosurePage::setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures)
{
    m_enclosures = enclosures;
    rebuild();
}

void ZootechEnclosurePage::setUnavailable()
{
    m_enclosures.clear();
    m_list->setUnavailable();
}

void ZootechEnclosurePage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    m_list->clearSelection();
}

void ZootechEnclosurePage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    m_registerAdmission->setText(tr("Register admission"));
    m_registerEnclosure->setText(tr("Register enclosure"));
    m_registerRation->setText(tr("Register ration"));
    rebuild();
}

QString ZootechEnclosurePage::emptyText() const
{
    return tr("No enclosures assigned");
}

void ZootechEnclosurePage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_enclosures,
                          [this](const ZootechData::EnclosureInfo& enclosure) {
                              return ListPageItem{
                                  enclosure.id,
                                  enclosure.name,
                                  enclosure.capacity > 0
                                      ? tr("Animals: %1 of %2")
                                            .arg(enclosure.animalCount)
                                            .arg(enclosure.capacity)
                                      : tr("Animals: %1").arg(enclosure.animalCount),
                                  {}};
                          });
    m_list->setItems(items);
}

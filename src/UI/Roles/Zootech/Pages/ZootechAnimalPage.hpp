#pragma once

#include <QList>
#include <memory>

#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class QAction;

namespace Ui {
class ZootechAnimalPage;
}

// Страница животного по образцу Keeper::FeedingPage:
// слева — Animal Details и Ration, справа — история кормлений вместо поля ввода.
class ZootechAnimalPage : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechAnimalPage(QWidget* parent = nullptr);
    ~ZootechAnimalPage() override;

    void setAnimalDetails(const ZootechData::AnimalDetails& animal,
                          const QList<ZootechData::RationIngredient>& ration);
    void setHistory(const QList<ZootechData::FeedingEntryInfo>& history);
    void setUnavailable();

    QList<QAction*> actions() const;

signals:
    void rationChangeRequested();
    void movementRequested();
    void exitRequested();
    void medEventAssignmentRequested();

protected:
    void retranslateUi() override;

private:
    void rebuild();
    void clearRationRows();
    QString emptyText() const;

    std::unique_ptr<Ui::ZootechAnimalPage> ui;
    ZootechData::AnimalDetails m_animal;
    QList<ZootechData::RationIngredient> m_ration;
    QList<ZootechData::FeedingEntryInfo> m_history;
};

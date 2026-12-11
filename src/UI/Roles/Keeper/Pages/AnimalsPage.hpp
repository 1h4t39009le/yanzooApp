#ifndef ANIMALSPAGE_HPP
#define ANIMALSPAGE_HPP

#include <QList>

#include "KeeperData.hpp"
#include "Widgets/TrWidget.hpp"

class ListPageWidget;

class AnimalsPage : public TrWidget
{
    Q_OBJECT

public:
    explicit AnimalsPage(QWidget* parent = nullptr);
    ~AnimalsPage() override;

    void setAnimals(const QList<KeeperData::AnimalInfo>& animals);
    void setUnavailable();

signals:
    void animalSelected(int animalId);

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<KeeperData::AnimalInfo> m_animals;
};

#endif // ANIMALSPAGE_HPP

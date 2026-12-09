#ifndef ZOOTECHANIMALSPAGE_HPP
#define ZOOTECHANIMALSPAGE_HPP

#include <QList>
#include <memory>

#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

namespace Ui {
class ZootechAnimalsPage;
}

// Список животных выбранного вольера.
// Данные приходят из ZootechSession::enclosureLayerChanged()
// после selectEnclosure().
class ZootechAnimalsPage : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechAnimalsPage(QWidget* parent = nullptr);
    ~ZootechAnimalsPage() override;

    void setAnimals(const QList<ZootechData::AnimalInfo>& animals);
    void setUnavailable();

signals:
    void animalSelected(int animalId);

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();

    std::unique_ptr<Ui::ZootechAnimalsPage> ui;
    QList<ZootechData::AnimalInfo> m_animals;
};

#endif // ZOOTECHANIMALSPAGE_HPP

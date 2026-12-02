#ifndef REGISTRATIONPAGE_HPP
#define REGISTRATIONPAGE_HPP

#include <memory>

#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

namespace Ui {
class RegistrationPage;
}

// Карточка назначенного мероприятия и ввод его результата.
//
// Данные приходят из VetMainWidget (адаптер Core -> UI): Core отдаёт их
// сигналами VetAccessView::animalLoaded() и assignedMedicalEventsLoaded().
// Сама страница ничего не записывает — она только сообщает о действиях.
class RegistrationPage : public TrWidget
{
    Q_OBJECT

public:
    explicit RegistrationPage(QWidget *parent = nullptr);
    ~RegistrationPage() override;

    void setEvent(const VetData::MedicalEventInfo &event);
    void setAnimal(const VetData::AnimalInfo &animal);
    void setUnavailable();

signals:
    void resultSubmitted(int eventId, const QString &result);
    void historyRequested(int animalId);

protected:
    void showEvent(QShowEvent *event) override;
    void retranslateUi() override;

private slots:
    void onSaveClicked();
    void onHistoryClicked();

private:
    void rebuild();

    std::unique_ptr<Ui::RegistrationPage> ui;
    VetData::MedicalEventInfo m_event;
    VetData::AnimalInfo m_animal;
};

#endif // REGISTRATIONPAGE_HPP

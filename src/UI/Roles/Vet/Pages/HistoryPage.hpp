#ifndef HISTORYPAGE_HPP
#define HISTORYPAGE_HPP

#include <QList>
#include <memory>

#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

namespace Ui {
class HistoryPage;
}

// История болезни выбранного животного.
//
// Данные приходят из VetMainWidget (адаптер Core -> UI): Core отдаёт их
// сигналом VetAccessView::medicalHistoryLoaded().
class HistoryPage : public TrWidget
{
    Q_OBJECT

public:
    explicit HistoryPage(QWidget *parent = nullptr);
    ~HistoryPage() override;

    void setAnimalName(const QString &nickname);
    void setHistory(const QList<VetData::MedicalHistoryEntry> &history);
    void setUnavailable();

protected:
    void retranslateUi() override;

private:
    void rebuild();

    std::unique_ptr<Ui::HistoryPage> ui;
    QString m_animalName;
    QList<VetData::MedicalHistoryEntry> m_history;
};

#endif // HISTORYPAGE_HPP

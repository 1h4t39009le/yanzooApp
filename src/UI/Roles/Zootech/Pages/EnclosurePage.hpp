#ifndef ZOOTECHENCLOSUREPAGE_HPP
#define ZOOTECHENCLOSUREPAGE_HPP

#include <QList>
#include <memory>

#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class QMenu;

namespace Ui {
class ZootechEnclosurePage;
}

// Список вольеров, закреплённых за текущим сотрудником.
// Данные странице передаёт MainWidget: сейчас это фейковый список из
// KeeperData, позже — результат запроса к БД через Core.
class ZootechEnclosurePage : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechEnclosurePage(QWidget *parent = nullptr);
    ~ZootechEnclosurePage() override;

    void setEnclosures(const QList<ZootechData::EnclosureInfo> &enclosures);
    void setUnavailable();

signals:
    void enclosureSelected(int enclosureId);
    void admissionRegistrationRequested();
    void enclosureRegistrationRequested();
    void rationRegistrationRequested();

protected:
    void showEvent(QShowEvent *event) override;
    void retranslateUi() override;

private:
    void rebuild();

    std::unique_ptr<Ui::ZootechEnclosurePage> ui;
    QMenu* m_actionsMenu{nullptr};
    QList<ZootechData::EnclosureInfo> m_enclosures;
};

#endif // ZOOTECHENCLOSUREPAGE_HPP

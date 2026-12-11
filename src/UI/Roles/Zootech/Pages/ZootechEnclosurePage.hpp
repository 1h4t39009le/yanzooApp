#pragma once

#include <QList>

#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class QAction;
class ListPageWidget;

class ZootechEnclosurePage : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechEnclosurePage(QWidget* parent = nullptr);
    ~ZootechEnclosurePage() override;

    void setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures);
    void setUnavailable();

    QList<QAction*> actions() const;

signals:
    void enclosureSelected(int enclosureId);
    void admissionRegistrationRequested();
    void enclosureRegistrationRequested();
    void rationRegistrationRequested();

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<ZootechData::EnclosureInfo> m_enclosures;

    QAction* m_registerAdmission{nullptr};
    QAction* m_registerEnclosure{nullptr};
    QAction* m_registerRation{nullptr};
};

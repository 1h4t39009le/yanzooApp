#ifndef ENCLOSUREPAGE_HPP
#define ENCLOSUREPAGE_HPP

#include <QList>

#include "KeeperData.hpp"
#include "Widgets/TrWidget.hpp"

class ListPageWidget;

class EnclosurePage : public TrWidget
{
    Q_OBJECT

public:
    explicit EnclosurePage(QWidget* parent = nullptr);
    ~EnclosurePage() override;

    void setEnclosures(const QList<KeeperData::EnclosureInfo>& enclosures);
    void setUnavailable();

signals:
    void enclosureSelected(int enclosureId);

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<KeeperData::EnclosureInfo> m_enclosures;
};

#endif // ENCLOSUREPAGE_HPP

#pragma once

#include "Core/Session/ZootechSession.hpp"
#include "Widgets/TrWidget.hpp"

// Временный стаб: реальный UI зоотехника переписывается заново.
class ZootechMainWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechMainWidget(ZootechSession* session, QWidget* parent = nullptr);
    ~ZootechMainWidget() override;

protected:
    void retranslateUi() override;

private:
    ZootechSession* m_session{nullptr};
};

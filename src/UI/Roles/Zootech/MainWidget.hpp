#pragma once

#include <QString>
#include <memory>
#include <variant>

#include "Core/Session/ZootechSession.hpp"
#include "Widgets/TrWidget.hpp"

namespace Ui {
class ZootechMainWidget;
}

class ZootechMainWidget : public TrWidget
{
public:
    explicit ZootechMainWidget(ZootechSession* session, QWidget* parent = nullptr);
    ~ZootechMainWidget() override;

protected:
    void retranslateUi() override;

private:
    template <typename State>
    void logLayer(const QString& name, const State& state)
    {
        if (std::holds_alternative<LayerLoading>(state)) {
            log(name + QStringLiteral(": Loading"));
        } else if (std::holds_alternative<LayerUnavailable>(state)) {
            log(name + QStringLiteral(": Unavailable"));
        } else {
            log(name + QStringLiteral(": Ready"));
        }
    }

    void log(const QString& text);

    std::unique_ptr<Ui::ZootechMainWidget> ui;
    ZootechSession* m_session;
};

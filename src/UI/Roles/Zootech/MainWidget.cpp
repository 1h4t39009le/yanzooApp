#include "MainWidget.hpp"

#include <QLabel>
#include <QVBoxLayout>

ZootechMainWidget::ZootechMainWidget(ZootechSession* session, QWidget* parent)
    : TrWidget(parent)
    , m_session(session)
{
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(tr("Zootech UI is being rewritten"), this));

    m_session->refreshGlobal();
}

ZootechMainWidget::~ZootechMainWidget() = default;

void ZootechMainWidget::retranslateUi()
{
    // Стаб: реальная локализация появится вместе с новым UI.
}

#ifndef KEEPERMAINWIDGET_HPP
#define KEEPERMAINWIDGET_HPP

#include <QWidget>
#include <memory>

#include "Core/Session/KeeperSession.hpp"
#include "Widgets/TrWidget.hpp"

class AnimalsPage;
class EnclosurePage;
class FeedingPage;

namespace Ui {
class KeeperMainWidget;
}

class KeeperMainWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit KeeperMainWidget(QWidget *parent = nullptr);
    ~KeeperMainWidget() override;

    // Сессия принадлежит Core (AuthSession): виджет только читает её
    // и подписывается на сигналы, но не удаляет.
    void setSession(KeeperSession *session);

private slots:
    void onEnclosureSelected(int enclosureId);
    void onAnimalSelected(int animalId);
    void onFeedingRequested(int animalId, const QString &notes);
    void onGlobalLayer(const KeeperSession::GlobalLayerState &state);
    void onEnclosureLayer(const KeeperSession::EnclosureLayerState &state);
    void onAnimalLayer(const KeeperSession::AnimalLayerState &state);

protected:
    void retranslateUi() override;

private:
    void setupPages();
    void goBack();
    void updateNavigation();

    std::unique_ptr<Ui::KeeperMainWidget> ui;
    EnclosurePage *m_enclosurePage = nullptr;
    AnimalsPage *m_animalsPage = nullptr;
    FeedingPage *m_feedingPage = nullptr;
    KeeperSession *m_session = nullptr;
};

#endif // KEEPERMAINWIDGET_HPP

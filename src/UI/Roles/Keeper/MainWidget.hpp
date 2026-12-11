#ifndef KEEPERMAINWIDGET_HPP
#define KEEPERMAINWIDGET_HPP

#include <QWidget>
#include <memory>

#include "Core/Session/KeeperSession.hpp"
#include "Widgets/TrWidget.hpp"

class EnclosurePage;
class AnimalsPage;
class FeedingPage;
class NavigationWidget;
class KeeperNavigableWidget;

namespace Ui {
class KeeperMainWidget;
}

class KeeperMainWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit KeeperMainWidget(KeeperSession *session, QWidget *parent = nullptr);
    ~KeeperMainWidget() override;

private slots:
//Session
    void onGlobalLayer(const KeeperSession::GlobalLoader::State &state);
    void onEnclosureLayer(const KeeperSession::EnclosureLoader::State &state);
    void onAnimalLayer(const KeeperSession::AnimalLoader::State &state);
//Page children
    void onEnclosureSelected(int enclosureId);
    void onAnimalSelected(int animalId);
    void onFeedingRequested(int animalId, const QString &notes);
//Navigation
    void onPageLoaded(int index);

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::KeeperMainWidget> ui;
    KeeperSession *m_session{nullptr};
    NavigationWidget *m_navigation{nullptr};
    KeeperNavigableWidget *m_navigable{nullptr};

    EnclosurePage *m_enclosurePage{nullptr};
    AnimalsPage *m_animalsPage{nullptr};
    FeedingPage *m_feedingPage{nullptr};
};

#endif // KEEPERMAINWIDGET_HPP

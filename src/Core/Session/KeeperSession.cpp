#include "KeeperSession.hpp"
#include <utility>
#include "Core/Repo/KeeperRepo.hpp"

KeeperSession::KeeperSession(Employee employee, KeeperRepo* repo, QObject* parent)
    : EmployeeSession(std::move(employee), parent)
    , m_repo(repo)
    , m_globalLoader([this](GlobalLoader::State state) {
        emit globalLayerChanged(std::move(state));
    })
    , m_enclosureLoader([this](EnclosureLoader::State state) {
        emit enclosureLayerChanged(std::move(state));
    })
    , m_animalLoader([this](AnimalLoader::State state) {
        emit animalLayerChanged(std::move(state));
    })
{
    m_repo->setParent(this);

    m_globalLoader.onReset([this] {
        m_reqs[Req::Global].reset();
        m_enclosureLoader.cancel();
    });

    // Enclosure: голова → хук подтягивает животных
    m_enclosureLoader.onPart<&EnclosureLayer::enclosure>([this](const Enclosure& enclosure) {
        m_repo->requestAnimalsInEnclosure(track(m_reqs[Req::EnclosureAnimals]), enclosure.id);
    });
    m_enclosureLoader.onReset([this] {
        m_reqs[Req::EnclosureHead].reset();
        m_reqs[Req::EnclosureAnimals].reset();
        m_animalLoader.cancel();
    });

    // Animal: голова → хук подтягивает рацион
    m_animalLoader.onPart<&AnimalLayer::animal>([this](const Animal& animal) {
        m_repo->requestRation(track(m_reqs[Req::Ration]), animal.rationId);
    });
    m_animalLoader.onReset([this] {
        m_reqs[Req::Animal].reset();
        m_reqs[Req::Ration].reset();
    });

    connect(m_repo, &Repo::errorOccurred,
            this, &KeeperSession::onRepoError);
    connect(m_repo, &KeeperRepo::assignedEnclosuresLoaded,
            this, &KeeperSession::onAssignedEnclosuresLoaded);
    connect(m_repo, &KeeperRepo::enclosureLoaded,
            this, &KeeperSession::onEnclosureLoaded);
    connect(m_repo, &KeeperRepo::animalsInEnclosureLoaded,
            this, &KeeperSession::onEnclosureAnimalsLoaded);
    connect(m_repo, &KeeperRepo::animalLoaded,
            this, &KeeperSession::onAnimalLoaded);
    connect(m_repo, &KeeperRepo::rationLoaded,
            this, &KeeperSession::onRationLoaded);
    connect(m_repo, &KeeperRepo::feedingRegistered,
            this, &KeeperSession::onFeedingRegistered);
}

void KeeperSession::refreshGlobal()
{
    if (m_reqs[Req::Global].inFlight) {
        return;
    }

    m_globalLoader.start([this] {
        m_repo->requestAssignedEnclosures(track(m_reqs[Req::Global]), employee().id());
    });
}

void KeeperSession::selectEnclosure(EnclosureId enclosureId)
{
    m_enclosureLoader.start([this, enclosureId] {
        m_repo->requestEnclosure(track(m_reqs[Req::EnclosureHead]), enclosureId);
    });
}

void KeeperSession::selectAnimal(AnimalId animalId)
{
    m_animalLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_reqs[Req::Animal]), animalId);
    });
}

void KeeperSession::registerFeeding(AnimalId animalId, const QString& notes)
{
    if (m_reqs[Req::Feeding].inFlight) {
        return;
    }

    m_repo->registerFeeding(track(m_reqs[Req::Feeding]), employee().id(), animalId, notes);
}

void KeeperSession::onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures)
{
    if (!m_reqs[Req::Global].accept(reqId)) {
        return;
    }

    m_globalLoader.set<&GlobalLayer::enclosures>(enclosures);
}

void KeeperSession::onEnclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure)
{
    if (!m_reqs[Req::EnclosureHead].accept(reqId)) {
        return;
    }

    if (!enclosure.has_value()) {
        m_enclosureLoader.cancel();
        emit errorOccurred(tr("Enclosure was not found."));
        return;
    }

    m_enclosureLoader.set<&EnclosureLayer::enclosure>(std::move(*enclosure));
}

void KeeperSession::onEnclosureAnimalsLoaded(RequestId reqId, EnclosureId, const QList<Animal>& animals)
{
    if (!m_reqs[Req::EnclosureAnimals].accept(reqId)) {
        return;
    }

    m_enclosureLoader.set<&EnclosureLayer::animals>(animals);
}

void KeeperSession::onAnimalLoaded(RequestId reqId, std::optional<Animal> animal)
{
    if (!m_reqs[Req::Animal].accept(reqId)) {
        return;
    }

    if (!animal.has_value()) {
        m_animalLoader.cancel();
        emit errorOccurred(tr("Animal was not found."));
        return;
    }

    m_animalLoader.set<&AnimalLayer::animal>(std::move(*animal));
}

void KeeperSession::onRationLoaded(RequestId reqId, std::optional<Ration> ration)
{
    if (!m_reqs[Req::Ration].accept(reqId)) {
        return;
    }

    if (!ration.has_value()) {
        m_animalLoader.cancel();
        emit errorOccurred(tr("Ration was not found."));
        return;
    }

    m_animalLoader.set<&AnimalLayer::ration>(std::move(*ration));
}

void KeeperSession::onFeedingRegistered(RequestId reqId)
{
    if (!m_reqs[Req::Feeding].accept(reqId)) {
        return;
    }

    emit feedingRegistered();

    reloadLoadedLayers();
}

void KeeperSession::onRepoError(RequestId reqId, const QString& message)
{
    const auto slot = m_reqs.acceptAny(reqId);
    if (!slot) {
        return;
    }

    switch (*slot) {
    case Req::Global:
        m_globalLoader.cancel();
        break;
    case Req::EnclosureHead:
    case Req::EnclosureAnimals:
        m_enclosureLoader.cancel();
        break;
    case Req::Animal:
    case Req::Ration:
        m_animalLoader.cancel();
        break;
    case Req::Feeding:
    case Req::Count:
        break;
    }

    emit errorOccurred(message);
}

void KeeperSession::reloadLoadedLayers()
{
    if (!m_reqs[Req::Global].inFlight) {
        m_globalLoader.reload();
    }

    m_enclosureLoader.reload();
    m_animalLoader.reload();
}

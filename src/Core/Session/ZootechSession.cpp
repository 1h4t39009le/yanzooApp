#include "ZootechSession.hpp"

#include <utility>

#include "Core/Repo/ZootechRepo.hpp"
#include "SessionHelpers.hpp"

ZootechSession::ZootechSession(LocalEmployee employee, ZootechRepo* repo, QObject* parent)
    : EmployeeSession(std::move(employee), parent)
    , m_repo(repo)
    , m_admissionLoader([this](RegAdmissionLoader::State state) {
        emit regAdmissionLayerChanged(std::move(state));
    })
    , m_globalLoader([this](GlobalLoader::State state) {
        emit globalLayerChanged(std::move(state));
    })
    , m_enclosureLoader([this](EnclosureLoader::State state) {
        emit enclosureLayerChanged(std::move(state));
    })
    , m_animalLoader([this](AnimalLoader::State state) {
        emit animalLayerChanged(std::move(state));
    })
    , m_rationAssignmentLoader([this](RationAssignmentLoader::State state) {
        emit animalRationAssignmentLayerChanged(std::move(state));
    })
    , m_medEventAssignmentLoader([this](MedEventAssignmentLoader::State state) {
        emit animalMedEventAssignmentLayerChanged(std::move(state));
    })
    , m_movementLoader([this](AnimalMovementLoader::State state) {
        emit animalMovementLayerChanged(std::move(state));
    })
{
    m_repo->setParent(this);

    m_admissionLoader.onReset([this] {
        m_admissionReqs.resetAll();
    });
    m_globalLoader.onReset([this] {
        m_globalReqs[GlobalReq::Global].reset();
        m_enclosureLoader.cancel();
    });
    m_enclosureLoader.onReset([this] {
        m_globalReqs[GlobalReq::EnclosureHead].reset();
        m_globalReqs[GlobalReq::EnclosureAnimals].reset();
        m_animalLoader.cancel();
    });
    m_animalLoader.onReset([this] {
        m_globalReqs[GlobalReq::Animal].reset();
        m_globalReqs[GlobalReq::Ration].reset();
        m_globalReqs[GlobalReq::FeedingHistory].reset();
        m_rationAssignmentLoader.cancel();
        m_medEventAssignmentLoader.cancel();
		m_movementLoader.cancel();
    });
    m_rationAssignmentLoader.onReset([this] {
        m_rationAssignmentReqs.resetAll();
    });
    m_medEventAssignmentLoader.onReset([this] {
        m_medEventAssignmentReqs.resetAll();
    });
    m_movementLoader.onReset([this] {
        m_movementReqs.resetAll();
    });

    m_enclosureLoader.onPart<&EnclosureLayer::enclosure>([this](const Enclosure& enclosure) {
        m_repo->requestAnimalsInEnclosure(
            track(m_globalReqs[GlobalReq::EnclosureAnimals]), enclosure.id);
    });

    m_animalLoader.onPart<&AnimalLayer::animal>([this](const Animal& animal) {
        m_repo->requestRation(track(m_globalReqs[GlobalReq::Ration]), animal.rationId);
        m_repo->requestFeedingHistory(
            track(m_globalReqs[GlobalReq::FeedingHistory]), animal.id);
    });

    connect(m_repo, &Repo::errorOccurred,
            this, &ZootechSession::onRepoError);

    connect(m_repo, &ZootechRepo::availableEnclosuresLoaded,
            this, &ZootechSession::onAvailableEnclosuresLoaded);
    connect(m_repo, &ZootechRepo::availableRationsLoaded,
            this, &ZootechSession::onAvailableRationsLoaded);
    connect(m_repo, &ZootechRepo::assignedEnclosuresLoaded,
            this, &ZootechSession::onAssignedEnclosuresLoaded);
    connect(m_repo, &ZootechRepo::enclosureLoaded,
            this, &ZootechSession::onEnclosureLoaded);
    connect(m_repo, &ZootechRepo::enclosureAnimalsLoaded,
            this, &ZootechSession::onEnclosureAnimalsLoaded);
    connect(m_repo, &ZootechRepo::animalLoaded,
            this, &ZootechSession::onAnimalLoaded);
    connect(m_repo, &ZootechRepo::rationLoaded,
            this, &ZootechSession::onRationLoaded);
    connect(m_repo, &ZootechRepo::feedingHistoryLoaded,
            this, &ZootechSession::onFeedingHistoryLoaded);
    connect(m_repo, &ZootechRepo::availableVetsLoaded,
            this, &ZootechSession::onAvailableVetsLoaded);

    connect(m_repo, &ZootechRepo::admissionRegistered,
            this, &ZootechSession::onAdmissionRegistered);
    connect(m_repo, &ZootechRepo::movementRegistered,
            this, &ZootechSession::onMovementRegistered);
    connect(m_repo, &ZootechRepo::exitRegistered,
            this, &ZootechSession::onExitRegistered);
    connect(m_repo, &ZootechRepo::enclosureRegistered,
            this, &ZootechSession::onEnclosureRegistered);
    connect(m_repo, &ZootechRepo::rationRegistered,
            this, &ZootechSession::onRationRegistered);
    connect(m_repo, &ZootechRepo::animalRationUpdated,
            this, &ZootechSession::onRationAssigned);
    connect(m_repo, &ZootechRepo::animalMedEventAssigned,
            this, &ZootechSession::onMedEventAssigned);
}

void ZootechSession::refreshRegAdmission()
{
    if (m_admissionReqs[AdmissionReq::AvailableEnclosures].inFlight) {return;}
    m_admissionLoader.start([this] {
        m_repo->requestAvailableEnclosures(track(m_admissionReqs[AdmissionReq::AvailableEnclosures]));
        m_repo->requestAvailableRations(track(m_admissionReqs[AdmissionReq::AvailableRations]));
    });
}

void ZootechSession::refreshGlobal()
{
    if (m_globalReqs[GlobalReq::Global].inFlight) {return;}
    m_globalLoader.start([this] {
        m_repo->requestAssignedEnclosures(track(m_globalReqs[GlobalReq::Global]), employee().id());
    });
}

void ZootechSession::selectEnclosure(EnclosureId enclosureId)
{
    m_enclosureLoader.start([this, enclosureId] {
        m_repo->requestEnclosure(track(m_globalReqs[GlobalReq::EnclosureHead]), enclosureId);
    });
}

void ZootechSession::selectAnimal(AnimalId animalId)
{
    m_animalLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_globalReqs[GlobalReq::Animal]), animalId);
    });
}

void ZootechSession::openRationAssignment(AnimalId animalId)
{
    m_rationAssignmentLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_rationAssignmentReqs[RationAssignmentReq::Animal]), animalId);
        m_repo->requestAvailableRations(track(m_rationAssignmentReqs[RationAssignmentReq::AvailableRations]));
    });
}

void ZootechSession::openMedEventAssignment(AnimalId animalId)
{
    m_medEventAssignmentLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_medEventAssignmentReqs[MedEventAssignmentReq::Animal]), animalId);
        m_repo->requestAvailableVets(track(m_medEventAssignmentReqs[MedEventAssignmentReq::AvailableVets]));
    });
}

void ZootechSession::openMovementAssignment(AnimalId animalId)
{
    m_movementLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_movementReqs[MovementReq::Animal]), animalId);
        m_repo->requestAvailableEnclosures(track(m_movementReqs[MovementReq::AvailableEnclosures]));
    });
}

void ZootechSession::assignRation(AnimalId animalId, RationId rationId)
{
    if (m_rationAssignmentReqs[RationAssignmentReq::Assign].inFlight) {return;}
    m_repo->updateAnimalRation(track(m_rationAssignmentReqs[RationAssignmentReq::Assign]), animalId, rationId);
}

void ZootechSession::assignMedEvent(AnimalId animalId, EmployeeId vetId, MedEventType type, const QDateTime& date)
{
    if (m_medEventAssignmentReqs[MedEventAssignmentReq::Assign].inFlight) {return;}
    m_repo->assignAnimalMedEvent(track(m_medEventAssignmentReqs[MedEventAssignmentReq::Assign]),vetId, animalId, type, date);
}

void ZootechSession::registerAdmission( const QString& nickname,
                                        const QString& species,
                                        const QString& gender,
                                        const QDate& birthDate,
                                        EnclosureId enclosureId,
                                        RationId rationId)
{
    if (m_admissionReqs[AdmissionReq::Register].inFlight) {return;}
    m_repo->registerAdmissionWithChecks(track(m_admissionReqs[AdmissionReq::Register]),employee().id(), nickname, species, gender, birthDate, enclosureId, rationId);
}

void ZootechSession::registerMovement(AnimalId animalId, EnclosureId toEnclosureId)
{
    if (m_movementReqs[MovementReq::Register].inFlight) {return;}
    m_repo->registerMovement(track(m_movementReqs[MovementReq::Register]), employee().id(), animalId, toEnclosureId);
}

void ZootechSession::registerExit(AnimalId animalId)
{
    if (m_exitReq.inFlight) {return;}
    m_repo->registerExit(track(m_exitReq), animalId);
}

void ZootechSession::registerEnclosure(const QString& name, const QString& type, int capacity)
{
    if (m_enclosureRegReq.inFlight) {return;}
    m_repo->registerEnclosureWithChecks(track(m_enclosureRegReq), name, type, capacity);
}

void ZootechSession::registerRation( const QString& name,
                                     const QString& frequency,
                                     const QList<RationIngredient>& ingredients)
{
    if (m_rationRegReq.inFlight) {return;}
    m_repo->registerRationWithChecks(track(m_rationRegReq), name, frequency, ingredients);
}
void ZootechSession::onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures)
{
    trySendToLoader<&GlobalLayer::enclosures>(
        m_globalLoader, enclosures, m_globalReqs[GlobalReq::Global], reqId);
}

void ZootechSession::onAvailableEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& availableEnclosures)
{
    if (trySendToLoader<&RegAdmissionLayer::availableEnclosures>(
            m_admissionLoader, availableEnclosures, m_admissionReqs[AdmissionReq::AvailableEnclosures], reqId)) {
        return;
    }

    trySendToLoader<&AnimalMovementLayer::availableEnclosures>(
        m_movementLoader, availableEnclosures, m_movementReqs[MovementReq::AvailableEnclosures], reqId);
}

void ZootechSession::onAvailableRationsLoaded(RequestId reqId, const QList<Ration>& availableRations)
{
    if (trySendToLoader<&RegAdmissionLayer::availableRations>(
            m_admissionLoader, availableRations, m_admissionReqs[AdmissionReq::AvailableRations], reqId)) {
        return;
    }

    trySendToLoader<&AnimalRationAssignmentLayer::availableRations>(
        m_rationAssignmentLoader, availableRations, m_rationAssignmentReqs[RationAssignmentReq::AvailableRations], reqId);
}

void ZootechSession::onEnclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure)
{
    trySendToLoader<&EnclosureLayer::enclosure>(
        this, m_enclosureLoader, enclosure, m_globalReqs[GlobalReq::EnclosureHead], reqId, tr("Enclosure was not found."));
}

void ZootechSession::onEnclosureAnimalsLoaded(RequestId reqId, EnclosureId, const QList<Animal>& animals)
{
    trySendToLoader<&EnclosureLayer::animals>(
        m_enclosureLoader, animals, m_globalReqs[GlobalReq::EnclosureAnimals], reqId);
}

void ZootechSession::onAnimalLoaded(RequestId reqId, std::optional<Animal> animal)
{
    const auto err = tr("Animal was not found.");

    if (trySendToLoader<&AnimalLayer::animal>(
            this, m_animalLoader, animal, m_globalReqs[GlobalReq::Animal], reqId, err)) return;

    if (trySendToLoader<&AnimalRationAssignmentLayer::animal>(
            this, m_rationAssignmentLoader, animal, m_rationAssignmentReqs[RationAssignmentReq::Animal], reqId, err)) return;

    if (trySendToLoader<&AnimalMedEventAssignmentLayer::animal>(
            this, m_medEventAssignmentLoader, animal, m_medEventAssignmentReqs[MedEventAssignmentReq::Animal], reqId, err)) return;

    trySendToLoader<&AnimalMovementLayer::animal>(
        this, m_movementLoader, animal, m_movementReqs[MovementReq::Animal], reqId, err);
}

void ZootechSession::onRationLoaded(RequestId reqId, std::optional<Ration> ration)
{
    trySendToLoader<&AnimalLayer::ration>(
        this, m_animalLoader, ration, m_globalReqs[GlobalReq::Ration], reqId, tr("Ration was not found."));
}

void ZootechSession::onFeedingHistoryLoaded(RequestId reqId, const FeedingHistory& history)
{
    trySendToLoader<&AnimalLayer::history>(
        m_animalLoader, history, m_globalReqs[GlobalReq::FeedingHistory], reqId);
}

void ZootechSession::onAvailableVetsLoaded(RequestId reqId, const QList<Employee>& availableVets)
{
    trySendToLoader<&AnimalMedEventAssignmentLayer::availableVets>(
        m_medEventAssignmentLoader, availableVets, m_medEventAssignmentReqs[MedEventAssignmentReq::AvailableVets], reqId);
}

void ZootechSession::onAdmissionRegistered(RequestId reqId)
{
    tryAccepted(m_admissionReqs[AdmissionReq::Register], reqId, [this] {
        emit admissionRegistered();
        reloadActiveLayers();
    });
}

void ZootechSession::onMovementRegistered(RequestId reqId)
{
    tryAccepted(m_movementReqs[MovementReq::Register], reqId, [this] {
        emit movementRegistered();
        reloadActiveLayers();
    });
}

void ZootechSession::onExitRegistered(RequestId reqId)
{
    tryAccepted(m_exitReq, reqId, [this] {
        emit exitRegistered();
        // Животное ушло из ActiveAnimal — повторный requestAnimal вернул бы
        // «Animal was not found». Закрываем слой и не перезагружаем его.
        m_animalLoader.cancel();
        reloadActiveLayers();
    });
}

void ZootechSession::onEnclosureRegistered(RequestId reqId)
{
    tryAccepted(m_enclosureRegReq, reqId, [this] {
        emit enclosureRegistered();
        reloadActiveLayers();
    });
}

void ZootechSession::onRationRegistered(RequestId reqId)
{
    tryAccepted(m_rationRegReq, reqId, [this] {
        emit rationRegistered();
        reloadActiveLayers();
    });
}

void ZootechSession::onRationAssigned(RequestId reqId)
{
    tryAccepted(m_rationAssignmentReqs[RationAssignmentReq::Assign], reqId, [this] {
        emit rationAssigned();
        reloadActiveLayers();
    });
}

void ZootechSession::onMedEventAssigned(RequestId reqId)
{
    tryAccepted(m_medEventAssignmentReqs[MedEventAssignmentReq::Assign], reqId, [this] {
        emit medEventAssigned();
        reloadActiveLayers();
    });
}

void ZootechSession::onRepoError(RequestId reqId, const QString& message)
{
    bool commandError = false;

    if (const auto slot = m_admissionReqs.acceptAny(reqId)) {
        commandError |= isCommandError(slot, AdmissionReq::Register);
        m_admissionLoader.cancel();
    }
    if (const auto slot = m_movementReqs.acceptAny(reqId)) {
        commandError |= isCommandError(slot, MovementReq::Register);
        m_movementLoader.cancel();
    }
    if (const auto slot = m_globalReqs.acceptAny(reqId)) {
        switch (*slot) {
        case GlobalReq::Global:
            m_globalLoader.cancel();
            break;
        case GlobalReq::EnclosureHead:
        case GlobalReq::EnclosureAnimals:
            m_enclosureLoader.cancel();
            break;
        case GlobalReq::Animal:
        case GlobalReq::Ration:
        case GlobalReq::FeedingHistory:
            m_animalLoader.cancel();
            break;
        case GlobalReq::Count:
            break;
        }
    }
    if (const auto slot = m_rationAssignmentReqs.acceptAny(reqId)) {
        commandError |= isCommandError(slot, RationAssignmentReq::Assign);
        m_rationAssignmentLoader.cancel();
    }
    if (const auto slot = m_medEventAssignmentReqs.acceptAny(reqId)) {
        commandError |= isCommandError(slot, MedEventAssignmentReq::Assign);
        m_medEventAssignmentLoader.cancel();
    }
    if (m_exitReq.accept(reqId) || m_enclosureRegReq.accept(reqId) || m_rationRegReq.accept(reqId)) {
        commandError = true;
    }

    emit errorOccurred(message);
    if (commandError) {
        reloadActiveLayers();
    }
}

void ZootechSession::reloadActiveLayers()
{
    m_admissionLoader.cancel();
    m_rationAssignmentLoader.cancel();
    m_medEventAssignmentLoader.cancel();
    m_movementLoader.cancel();

    if (!m_globalReqs[GlobalReq::Global].inFlight) {
        m_globalLoader.reload();
    }
    m_enclosureLoader.reload();
    m_animalLoader.reload();
}

#include "ZootechSession.hpp"

#include <utility>

#include "Core/Repo/ZootechRepo.hpp"

ZootechSession::ZootechSession(Employee employee, ZootechRepo* repo, QObject* parent)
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
        m_globalReqs.resetAll();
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

    // Enclosure: голова → животные в вольере
    m_enclosureLoader.onPart<&EnclosureLayer::enclosure>([this](const Enclosure& enclosure) {
        m_repo->requestAnimalsInEnclosure(
            track(m_globalReqs[GlobalReq::EnclosureAnimals]), enclosure.id);
    });

    // Animal: голова → рацион и история кормлений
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
    if (m_admissionReqs[AdmissionReq::AvailableEnclosures].inFlight) {
        return;
    }

    m_admissionLoader.start([this] {
        m_repo->requestAvailableEnclosures(
            track(m_admissionReqs[AdmissionReq::AvailableEnclosures]));
        m_repo->requestAvailableRations(
            track(m_admissionReqs[AdmissionReq::AvailableRations]));
    });
}

void ZootechSession::refreshGlobal()
{
    if (m_globalReqs[GlobalReq::Global].inFlight) {
        return;
    }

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
        m_repo->requestAvailableRations(
            track(m_rationAssignmentReqs[RationAssignmentReq::AvailableRations]));
    });
}

void ZootechSession::openMedEventAssignment(AnimalId animalId)
{
    m_medEventAssignmentLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_medEventAssignmentReqs[MedEventAssignmentReq::Animal]), animalId);
        m_repo->requestAvailableVets(
            track(m_medEventAssignmentReqs[MedEventAssignmentReq::AvailableVets]));
    });
}

void ZootechSession::openMovementAssignment(AnimalId animalId)
{
    m_movementLoader.start([this, animalId] {
        m_repo->requestAnimal(track(m_movementReqs[MovementReq::Animal]), animalId);
        m_repo->requestAvailableEnclosures(
            track(m_movementReqs[MovementReq::AvailableEnclosures]));
    });
}

void ZootechSession::assignRation(AnimalId animalId, RationId rationId)
{
    if (m_rationAssignmentReqs[RationAssignmentReq::Assign].inFlight) {
        return;
    }

    m_repo->updateAnimalRation(
        track(m_rationAssignmentReqs[RationAssignmentReq::Assign]), animalId, rationId);
}

void ZootechSession::assignMedEvent(AnimalId animalId, EmployeeId vetId,
                                     MedEventType type, const QDateTime& date)
{
    if (m_medEventAssignmentReqs[MedEventAssignmentReq::Assign].inFlight) {
        return;
    }

    m_repo->assignAnimalMedEvent(
        track(m_medEventAssignmentReqs[MedEventAssignmentReq::Assign]),
        vetId, animalId, type, date);
}

void ZootechSession::registerAdmission(const QString& nickname,
                                        const QString& species,
                                        const QString& gender,
                                        const QDate& birthDate,
                                        EnclosureId enclosureId,
                                        RationId rationId,
                                        const QDate& admissionDate)
{
    if (m_admissionReqs[AdmissionReq::Register].inFlight) {
        return;
    }

    m_repo->registerAdmission(track(m_admissionReqs[AdmissionReq::Register]),
                              employee().id(), nickname, species, gender, birthDate,
                              enclosureId, rationId, admissionDate);
}

void ZootechSession::registerMovement(AnimalId animalId,
                                       EnclosureId fromEnclosureId,
                                       EnclosureId toEnclosureId,
                                       const QDateTime& date)
{
    if (m_movementReqs[MovementReq::Register].inFlight) {
        return;
    }

    m_repo->registerMovement(track(m_movementReqs[MovementReq::Register]),
                             employee().id(), animalId, fromEnclosureId, toEnclosureId, date);
}

void ZootechSession::registerExit(AnimalId animalId, const QDate& exitDate)
{
    if (m_exitReq.inFlight) {
        return;
    }

    m_repo->registerExit(track(m_exitReq), animalId, exitDate);
}

void ZootechSession::registerEnclosure(const QString& name, const QString& type, int capacity)
{
    if (m_enclosureRegReq.inFlight) {
        return;
    }

    m_repo->registerEnclosure(track(m_enclosureRegReq), name, type, capacity);
}

void ZootechSession::registerRation(const QString& name,
                                     const QString& frequency,
                                     const QList<RationIngredient>& ingredients)
{
    if (m_rationRegReq.inFlight) {
        return;
    }

    m_repo->registerRation(track(m_rationRegReq), name, frequency, ingredients);
}

void ZootechSession::onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures)
{
    if (!m_globalReqs[GlobalReq::Global].accept(reqId)) {
        return;
    }

    m_globalLoader.set<&GlobalLayer::enclosures>(enclosures);
}

void ZootechSession::onAvailableEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& availableEnclosures)
{
    if (m_admissionReqs[AdmissionReq::AvailableEnclosures].accept(reqId)) {
        m_admissionLoader.set<&RegAdmissionLayer::availableEnclosures>(availableEnclosures);
    } else if (m_movementReqs[MovementReq::AvailableEnclosures].accept(reqId)) {
        m_movementLoader.set<&AnimalMovementLayer::availableEnclosures>(availableEnclosures);
    }
}

void ZootechSession::onAvailableRationsLoaded(RequestId reqId, const QList<Ration>& availableRations)
{
    if (m_admissionReqs[AdmissionReq::AvailableRations].accept(reqId)) {
        m_admissionLoader.set<&RegAdmissionLayer::availableRations>(availableRations);
    } else if (m_rationAssignmentReqs[RationAssignmentReq::AvailableRations].accept(reqId)) {
        m_rationAssignmentLoader.set<&AnimalRationAssignmentLayer::availableRations>(availableRations);
    }
}

void ZootechSession::onEnclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure)
{
    if (!m_globalReqs[GlobalReq::EnclosureHead].accept(reqId)) {
        return;
    }

    if (!enclosure.has_value()) {
        m_enclosureLoader.cancel();
        emit errorOccurred(tr("Enclosure was not found."));
        return;
    }

    m_enclosureLoader.set<&EnclosureLayer::enclosure>(std::move(*enclosure));
}

void ZootechSession::onEnclosureAnimalsLoaded(RequestId reqId, EnclosureId, const QList<Animal>& animals)
{
    if (!m_globalReqs[GlobalReq::EnclosureAnimals].accept(reqId)) {
        return;
    }

    m_enclosureLoader.set<&EnclosureLayer::animals>(animals);
}

void ZootechSession::onAnimalLoaded(RequestId reqId, std::optional<Animal> animal)
{
    if (m_globalReqs[GlobalReq::Animal].accept(reqId)) {
        if (!animal.has_value()) {
            m_animalLoader.cancel();
            emit errorOccurred(tr("Animal was not found."));
            return;
        }
        m_animalLoader.set<&AnimalLayer::animal>(std::move(*animal));
        return;
    }

    if (m_rationAssignmentReqs[RationAssignmentReq::Animal].accept(reqId)) {
        if (!animal.has_value()) {
            m_rationAssignmentLoader.cancel();
            emit errorOccurred(tr("Animal was not found."));
            return;
        }
        m_rationAssignmentLoader.set<&AnimalRationAssignmentLayer::animal>(std::move(*animal));
        return;
    }

    if (m_medEventAssignmentReqs[MedEventAssignmentReq::Animal].accept(reqId)) {
        if (!animal.has_value()) {
            m_medEventAssignmentLoader.cancel();
            emit errorOccurred(tr("Animal was not found."));
            return;
        }
        m_medEventAssignmentLoader.set<&AnimalMedEventAssignmentLayer::animal>(std::move(*animal));
        return;
    }

    if (m_movementReqs[MovementReq::Animal].accept(reqId)) {
        if (!animal.has_value()) {
            m_movementLoader.cancel();
            emit errorOccurred(tr("Animal was not found."));
            return;
        }
        m_movementLoader.set<&AnimalMovementLayer::animal>(std::move(*animal));
    }
}

void ZootechSession::onRationLoaded(RequestId reqId, std::optional<Ration> ration)
{
    if (!m_globalReqs[GlobalReq::Ration].accept(reqId)) {
        return;
    }

    if (!ration.has_value()) {
        m_animalLoader.cancel();
        emit errorOccurred(tr("Ration was not found."));
        return;
    }

    m_animalLoader.set<&AnimalLayer::ration>(std::move(*ration));
}

void ZootechSession::onFeedingHistoryLoaded(RequestId reqId, const FeedingHistory& history)
{
    if (!m_globalReqs[GlobalReq::FeedingHistory].accept(reqId)) {
        return;
    }

    m_animalLoader.set<&AnimalLayer::history>(history);
}

void ZootechSession::onAvailableVetsLoaded(RequestId reqId, const QList<Employee>& availableVets)
{
    if (!m_medEventAssignmentReqs[MedEventAssignmentReq::AvailableVets].accept(reqId)) {
        return;
    }

    m_medEventAssignmentLoader.set<&AnimalMedEventAssignmentLayer::availableVets>(availableVets);
}

void ZootechSession::onAdmissionRegistered(RequestId reqId)
{
    if (!m_admissionReqs[AdmissionReq::Register].accept(reqId)) {
        return;
    }

    emit admissionRegistered();
    reloadActiveLayers();
}

void ZootechSession::onMovementRegistered(RequestId reqId)
{
    if (!m_movementReqs[MovementReq::Register].accept(reqId)) {
        return;
    }

    emit movementRegistered();
    reloadActiveLayers();
}

void ZootechSession::onExitRegistered(RequestId reqId)
{
    if (!m_exitReq.accept(reqId)) {
        return;
    }

    emit exitRegistered();
    reloadActiveLayers();
}

void ZootechSession::onEnclosureRegistered(RequestId reqId)
{
    if (!m_enclosureRegReq.accept(reqId)) {
        return;
    }

    emit enclosureRegistered();
    reloadActiveLayers();
}

void ZootechSession::onRationRegistered(RequestId reqId)
{
    if (!m_rationRegReq.accept(reqId)) {
        return;
    }

    emit rationRegistered();
    reloadActiveLayers();
}

void ZootechSession::onRationAssigned(RequestId reqId)
{
    if (!m_rationAssignmentReqs[RationAssignmentReq::Assign].accept(reqId)) {
        return;
    }

    emit rationAssigned();
    reloadActiveLayers();
}

void ZootechSession::onMedEventAssigned(RequestId reqId)
{
    if (!m_medEventAssignmentReqs[MedEventAssignmentReq::Assign].accept(reqId)) {
        return;
    }

    emit medEventAssigned();
    reloadActiveLayers();
}

void ZootechSession::onRepoError(RequestId reqId, const QString& message)
{
    if (m_admissionReqs.acceptAny(reqId)) {
        m_admissionLoader.cancel();
        emit errorOccurred(message);
        return;
    }
    if (m_movementReqs.acceptAny(reqId)) {
        m_movementLoader.cancel();
        emit errorOccurred(message);
        return;
    }
    const auto globalSlot = m_globalReqs.acceptAny(reqId);
    if (globalSlot) {
        switch (*globalSlot) {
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
        emit errorOccurred(message);
        return;
    }
    if (m_rationAssignmentReqs.acceptAny(reqId)) {
        m_rationAssignmentLoader.cancel();
        emit errorOccurred(message);
        return;
    }
    if (m_medEventAssignmentReqs.acceptAny(reqId)) {
        m_medEventAssignmentLoader.cancel();
        emit errorOccurred(message);
        return;
    }
    if (m_exitReq.accept(reqId) || m_enclosureRegReq.accept(reqId) || m_rationRegReq.accept(reqId)) {
        emit errorOccurred(message);
    }
}

void ZootechSession::reloadActiveLayers()
{
    // Одноразовые формы: после команды их данные устарели, их нужно закрыть.
    m_admissionLoader.cancel();
    m_rationAssignmentLoader.cancel();
    m_medEventAssignmentLoader.cancel();
    m_movementLoader.cancel();

    // Представления обновляем на месте.
    if (!m_globalReqs[GlobalReq::Global].inFlight) {
        m_globalLoader.reload();
    }
    m_enclosureLoader.reload();
    m_animalLoader.reload();
}

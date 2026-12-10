#include "VetSession.hpp"
#include <utility>
#include "Core/Repo/VetRepo.hpp"
#include "SessionHelpers.hpp"

VetSession::VetSession(LocalEmployee employee, VetRepo* repo, QObject* parent)
    : EmployeeSession(std::move(employee), parent)
    , m_repo(repo)
    , m_globalLoader([this](GlobalLoader::State state) {
        emit globalLayerChanged(std::move(state));
    })
    , m_medEventLoader([this](MedEventLoader::State state) {
        emit medEventLayerChanged(std::move(state));
    })
{
    m_repo->setParent(this);
	
	
	//Global
	m_globalLoader.onReset([this] {
        m_reqs[Req::Global].reset();
        m_medEventLoader.cancel();
    });
	
	//MedEvent
	m_medEventLoader.onPart<&MedEventLayer::event>([this](const MedEvent& medEvent) {
        m_repo->requestAnimal(track(m_reqs[Req::MedEventAnimal]), medEvent.animalId);
		m_repo->requestMedHistory(track(m_reqs[Req::MedHistory]), medEvent.animalId);
    });
	m_medEventLoader.onReset([this]{
		m_reqs[Req::MedEventHead].reset();
		m_reqs[Req::MedEventAnimal].reset();
		m_reqs[Req::MedHistory].reset();
	});
	
	//Repo signals
	connect(m_repo, &Repo::errorOccurred,
            this, &VetSession::onRepoError);
			
    connect(m_repo, &VetRepo::assignedMedEventsLoaded,
            this, &VetSession::onAssignedMedEventsLoaded);
			
    connect(m_repo, &VetRepo::medEventLoaded,
            this, &VetSession::onMedEventLoaded);
			
    connect(m_repo, &VetRepo::animalLoaded,
            this, &VetSession::onAnimalLoaded);
			
    connect(m_repo, &VetRepo::medHistoryLoaded,
            this, &VetSession::onMedHistoryLoaded);
		
    connect(m_repo, &VetRepo::medEventRecorded,
            this, &VetSession::onMedEventRecorded);
}

void VetSession::refreshGlobal() {
	if(m_reqs[Req::Global].inFlight) {
		return;
	}
	m_globalLoader.start([this]{
		m_repo->requestAssignedMedEvents(track(m_reqs[Req::Global]), employee().id());
	});
}

void VetSession::selectMedEvent(MedEventId medEventId) {
	m_medEventLoader.start([this, medEventId]{
		m_repo->requestMedEvent(track(m_reqs[Req::MedEventHead]), medEventId);
	});
}
void VetSession::recordMedEvent(MedEventId medEventId, const QString &result) {
	if(m_reqs[Req::MedEventRecording].inFlight){
		return;
	}
	m_repo->recordMedEventWithChecks(track(m_reqs[Req::MedEventRecording]), medEventId, result);
}

void VetSession::onAssignedMedEventsLoaded(RequestId reqId, const QList<MedEvent> &medEvents) {
	trySendToLoader<&GlobalLayer::events>(
		m_globalLoader, medEvents, m_reqs[Req::Global], reqId);
}

void VetSession::onMedEventLoaded(RequestId reqId, std::optional<MedEvent> medEvent)
{
	trySendToLoader<&MedEventLayer::event>(
		this, m_medEventLoader, medEvent, m_reqs[Req::MedEventHead], reqId,
		tr("Med event was not found."));
}

void VetSession::onAnimalLoaded(RequestId reqId, std::optional<Animal> animal)
{
	trySendToLoader<&MedEventLayer::animal>(
		this, m_medEventLoader, animal, m_reqs[Req::MedEventAnimal], reqId,
		tr("Animal was not found."));
}

void VetSession::onMedHistoryLoaded(RequestId reqId, std::optional<MedHistory> medHistory)
{
	trySendToLoader<&MedEventLayer::history>(
		this, m_medEventLoader, medHistory, m_reqs[Req::MedHistory], reqId,
		tr("Med history was not found."));
}

void VetSession::onMedEventRecorded(RequestId reqId)
{
	tryAccepted(m_reqs[Req::MedEventRecording], reqId, [this] {
		emit medEventRecorded();
		reloadActiveLayers();
	});
}

void VetSession::onRepoError(RequestId reqId, const QString& message)
{
    const auto slot = m_reqs.acceptAny(reqId);
    if (!slot) {
        return;
    }

    switch (*slot) {
    case Req::Global:
        m_globalLoader.cancel();
        break;
    case Req::MedEventHead:
    case Req::MedEventAnimal:
    case Req::MedHistory:
        m_medEventLoader.cancel();
        break;
    case Req::MedEventRecording:
    case Req::Count:
        break;
    }

    const bool commandError = isCommandError(slot, Req::MedEventRecording);

    emit errorOccurred(message);
    if (commandError) {
        reloadActiveLayers();
    }
}

void VetSession::reloadActiveLayers()
{
    // Записанное мероприятие уходит из списка назначенных — закрываем его слой.
    m_medEventLoader.cancel();

    if (!m_reqs[Req::Global].inFlight) {
        m_globalLoader.reload();
    }
}

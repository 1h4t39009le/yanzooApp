#include "VetSession.hpp"
#include <utility>
#include "Core/Repo/VetRepo.hpp"

VetSession::VetSession(Employee employee, VetRepo* repo, QObject* parent)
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
	if(!m_reqs[Req::Global].accept(reqId)){
		return;
	}
	m_globalLoader.set<&GlobalLayer::events>(medEvents);
}

void VetSession::onMedEventLoaded(RequestId reqId, std::optional<MedEvent> medEvent)
{
    if (!m_reqs[Req::MedEventHead].accept(reqId)) {
        return;
    }

    if (!medEvent.has_value()) {
        m_medEventLoader.cancel();
        emit errorOccurred(tr("Med event was not found."));
        return;
    }

    m_medEventLoader.set<&MedEventLayer::event>(std::move(*medEvent));
}

void VetSession::onAnimalLoaded(RequestId reqId, std::optional<Animal> animal)
{
    if (!m_reqs[Req::MedEventAnimal].accept(reqId)) {
        return;
    }

    if (!animal.has_value()) {
        m_medEventLoader.cancel();
        emit errorOccurred(tr("Animal was not found."));
        return;
    }

    m_medEventLoader.set<&MedEventLayer::animal>(std::move(*animal));
}

void VetSession::onMedHistoryLoaded(RequestId reqId, std::optional<MedHistory> medHistory)
{
    if (!m_reqs[Req::MedHistory].accept(reqId)) {
        return;
    }

    if (!medHistory.has_value()) {
        m_medEventLoader.cancel();
        emit errorOccurred(tr("Med history was not found."));
        return;
    }

    m_medEventLoader.set<&MedEventLayer::history>(std::move(*medHistory));
}

void VetSession::onMedEventRecorded(RequestId reqId)
{
    if (!m_reqs[Req::MedEventRecording].accept(reqId)) {
        return;
    }

    emit medEventRecorded();

    reloadActiveLayers();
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

    emit errorOccurred(message);
}

void VetSession::reloadActiveLayers()
{
    // Записанное мероприятие уходит из списка назначенных — закрываем его слой.
    m_medEventLoader.cancel();

    if (!m_reqs[Req::Global].inFlight) {
        m_globalLoader.reload();
    }
}

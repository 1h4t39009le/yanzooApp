#pragma once
#include <QList>
#include <QString>
#include <optional>
#include <variant>
#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEvent.hpp"
#include "Core/Entities/MedHistory.hpp"
#include "LayerLoader.hpp"
#include "EmployeeSession.hpp"

class VetRepo;

class VetSession : public EmployeeSession {
    Q_OBJECT
public:
    struct GlobalLayer {
        QList<MedEvent> events;
    };

    struct MedEventLayer {
		MedEvent event;
		Animal animal;
		MedHistory history;
    };

    using GlobalLayerState     = LayerState<GlobalLayer>;
    using MedEventLayerState   = LayerState<MedEventLayer>;

    explicit VetSession(Employee employee, VetRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
    void refreshGlobal();
    void selectMedEvent(MedEventId medEventId);
    void recordMedEvent(MedEventId medEventId, const QString& result);

signals:
	// UI API
    void globalLayerChanged(VetSession::GlobalLayerState state);
    void medEventLayerChanged(VetSession::MedEventLayerState state);
    void medEventRecorded();

private slots:
	// Repo API
	void onAssignedMedEventsLoaded(RequestId reqId, const QList<MedEvent>& medEvents);
    void onMedEventLoaded(RequestId reqId, std::optional<MedEvent> medEvent);
    void onAnimalLoaded(RequestId reqId, std::optional<Animal> animal);
	void onMedHistoryLoaded(RequestId reqId, std::optional<MedHistory> medHistory);
    void onMedEventRecorded(RequestId reqId);
    void onRepoError(RequestId reqId, const QString& message);

private:
    VetRepo* m_repo;

    LayerLoader<GlobalLayer, &GlobalLayer::events> m_globalLoader;
    LayerLoader<MedEventLayer, &MedEventLayer::event, &MedEventLayer::animal, &MedEventLayer::history> m_medEventLoader;

	//For private slots
	REQUEST_GROUP(Req, m_reqs,
        Global,
        MedEventHead,
        MedEventAnimal,
        MedHistory,
        MedEventRecording
    )
};

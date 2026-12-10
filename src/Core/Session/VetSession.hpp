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

    using GlobalLoader   = LayerLoader<GlobalLayer, &GlobalLayer::events>;
    using MedEventLoader = LayerLoader<MedEventLayer, &MedEventLayer::event,
                                       &MedEventLayer::animal, &MedEventLayer::history>;

    explicit VetSession(LocalEmployee employee, VetRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
    void refreshGlobal();
    void selectMedEvent(MedEventId medEventId);
    void recordMedEvent(MedEventId medEventId, const QString& result);

signals:
	// UI API
    void globalLayerChanged(GlobalLoader::State state);
    void medEventLayerChanged(MedEventLoader::State state);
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
    void reloadActiveLayers();

    VetRepo* m_repo;

    GlobalLoader m_globalLoader;
    MedEventLoader m_medEventLoader;

	//For private slots
	REQUEST_GROUP(Req, m_reqs,
        Global,
        MedEventHead,
        MedEventAnimal,
        MedHistory,
        MedEventRecording
    )
};

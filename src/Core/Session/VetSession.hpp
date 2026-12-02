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
    enum class LayerStep { Head, Details };
	
	enum class MedEventStep { Animal = static_cast<int>(LayerStep::Details), History };

    void reloadLoadedLayers();

    VetRepo* m_repo;

    LayerLoader<GlobalLayer,  QList<MedEvent>> m_globalLoader;
    LayerLoader<MedEventLayer, MedEvent, Animal, MedHistory> m_medEventLoader;

	//For private slots
	enum class Req {
        Global,
        MedEventHead,
        MedEventAnimal,
        MedHistory,
        MedEventRecording,
        Count
    };
    RequestGroup<Req> m_reqs;
};

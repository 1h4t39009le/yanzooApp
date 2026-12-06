#pragma once

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QString>
#include <optional>

#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/Employee.hpp"
#include "Core/Entities/FeedingHistory.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "Core/Entities/Ration.hpp"
#include "EmployeeSession.hpp"
#include "LayerLoader.hpp"

class ZootechRepo;

class ZootechSession : public EmployeeSession {
    Q_OBJECT

public:

	//Layers
	struct RegAdmissionLayer {
		/* root */ QList<Enclosure> availableEnclosures;
		/* root */ QList<Ration> availableRations;
	};

	struct RegMovementLayer {
		/* root */ QList<Enclosure> availableEnclosures;
		/* root */ QList<Animal> availableAnimals;
	};

	struct RegExitLayer {
		/* root */ QList<Animal> availableAnimals;
	};

	//Global layer region
    struct GlobalLayer {
        /* root */ QList<Enclosure> enclosures;
    };
    struct EnclosureLayer {
		/* root */ Enclosure enclosure;
        /*^ needs Enclosure */ QList<Animal> animals;
    };
    struct AnimalLayer {
        /* root */ Animal animal;
        /*^ needs Animal */ Ration ration;
		/*^ needs Animal */ FeedingHistory history;
		
		//Assignments details
		/* root */ QList<Ration> availableRations; //Doesn't need animal for get request but logically for assignment we need animal
		/* root */ QList<Employee> availableVets;
    };

	using RegAdmissionLayerState = LayerState<RegAdmissionLayer>;

	using RegMovementLayerState = LayerState<RegMovementLayer>;

	using RegExitLayerState = LayerState<RegExitLayer>;

    using GlobalLayerState    = LayerState<GlobalLayer>;
    using EnclosureLayerState = LayerState<EnclosureLayer>;
    using AnimalLayerState    = LayerState<AnimalLayer>;

    explicit ZootechSession(Employee employee, ZootechRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
	void refreshRegAdmission();

	void refreshRegMovement();

	void refreshRegExit();

    void refreshGlobal();
    void selectEnclosure(EnclosureId enclosureId);
    void selectAnimal(AnimalId animalId);
	void assignRation(AnimalId animalId, RationId rationId);
    void assignMedEvent(AnimalId animalId, MedEventType type, const QDateTime& date);

	// UI API: commands
	void registerAdmission(const QString& nickname,
                           const QString& species,
                           const QString& gender,
                           const QDate& birthDate,
                           EnclosureId enclosureId,
                           RationId rationId,
                           const QDate& admissionDate);
	void registerMovement(AnimalId animalId,
                          EnclosureId fromEnclosureId,
                          EnclosureId toEnclosureId,
                          const QDateTime& date);
	void registerExit(AnimalId animalId, const QDate& exitDate);
	void registerEnclosure(const QString& name, const QString& type, int capacity);
	void registerRation(const QString& name,
                        const QString& frequency,
                        const QList<RationIngredient>& ingredients);

signals:
	// UI API: layers
	void regAdmissionLayerChanged(RegAdmissionLayerState state);
	void regMovementLayerChanged(RegMovementLayerState state);
	void regExitLayerChanged(RegExitLayerState state);
    void globalLayerChanged(ZootechSession::GlobalLayerState state);
    void enclosureLayerChanged(ZootechSession::EnclosureLayerState state);
    void animalLayerChanged(ZootechSession::AnimalLayerState state);

	// UI API: commands
	void admissionRegistered();
	void movementRegistered();
	void exitRegistered();
	void enclosureRegistered();
	void rationRegistered();
	void rationAssigned();
	void medEventAssigned();

private slots:
	// Repo API: lists
    void onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
	void onAvailableEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& availableEnclosures);
	void onAvailableAnimalsLoaded(RequestId reqId, const QList<Animal>& availableAnimals);
	void onAvailableRationsLoaded(RequestId reqId, const QList<Ration>& availableRations);
    void onEnclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure);
    void onEnclosureAnimalsLoaded(RequestId reqId, EnclosureId, const QList<Animal>& animals);
    void onAnimalLoaded(RequestId reqId, std::optional<Animal> animal);
    void onRationLoaded(RequestId reqId, std::optional<Ration> ration);
	void onFeedingHistoryLoaded(RequestId reqId, const FeedingHistory& history);
	void onAvailableVetsLoaded(RequestId reqId, const QList<Employee>& availableVets);

	// Repo API: commands
	void onAdmissionRegistered(RequestId reqId);
	void onMovementRegistered(RequestId reqId);
	void onExitRegistered(RequestId reqId);
	void onEnclosureRegistered(RequestId reqId);
	void onRationRegistered(RequestId reqId);
	void onRationAssigned(RequestId reqId);
	void onMedEventAssigned(RequestId reqId);
    void onRepoError(RequestId reqId, const QString& message);

private:
    enum class LayerStep { Head, Details };
	// Порядок элементов должен совпадать с порядком типов в m_animalLoader.
	enum class AnimalLayerStep { Animal = 0, Ration = 1, History = 2, AvailableRations = 3, AvailableVets = 4 };

    void reloadLoadedLayers();

    ZootechRepo* m_repo;

	LayerLoader<RegAdmissionLayer, QList<Enclosure>, QList<Ration>> m_admissionLoader;
	LayerLoader<RegMovementLayer, QList<Enclosure>, QList<Animal>> m_movementLoader;
	LayerLoader<RegExitLayer, QList<Animal>> m_exitLoader;

    LayerLoader<GlobalLayer, QList<Enclosure>> m_globalLoader;
    LayerLoader<EnclosureLayer, Enclosure, QList<Animal>> m_enclosureLoader;
    LayerLoader<AnimalLayer, Animal, Ration, FeedingHistory, QList<Ration>, QList<Employee>> m_animalLoader;

	//For private slots
	//Global region
	enum class GlobalReq {
		Global,
		EnclosureHead,
		EnclosureAnimals,
		Animal,
		Ration,
		FeedingHistory,
		AnimalAvailableRations,
		AvailableVets,
		AssignRation,
		AssignMedEvent,
		Count
	};
	RequestGroup<GlobalReq> m_globalReqs;

	//Registration regions
	enum class AdmissionReq {
		AvailableEnclosures,
		AvailableRations,
		Register,
		Count
	};
	RequestGroup<AdmissionReq> m_admissionReqs;

	enum class MovementReq {
		AvailableEnclosures,
		AvailableAnimals,
		Register,
		Count
	};
	RequestGroup<MovementReq> m_movementReqs;

	enum class ExitReq {
		AvailableAnimals,
		Register,
		Count
	};
	RequestGroup<ExitReq> m_exitReqs;

	enum class EnclosureRegReq {
		Register,
		Count
	};
	RequestGroup<EnclosureRegReq> m_enclosureRegReqs;

	enum class RationRegReq {
		Register,
		Count
	};
	RequestGroup<RationRegReq> m_rationRegReqs;
};

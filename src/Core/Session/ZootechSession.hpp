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
    };

	struct AnimalRationAssignmentLayer {
		/* root */ Animal animal;
		/* root */ QList<Ration> availableRations;
	};
	struct AnimalMedEventAssignmentLayer {
		/* root */ Animal animal;
		/* root */ QList<Employee> availableVets;
	};
	
	//States
	using RegAdmissionLayerState = LayerState<RegAdmissionLayer>;

	using RegMovementLayerState = LayerState<RegMovementLayer>;

	using RegExitLayerState = LayerState<RegExitLayer>;

    using GlobalLayerState    = LayerState<GlobalLayer>;
    using EnclosureLayerState = LayerState<EnclosureLayer>;
    using AnimalLayerState    = LayerState<AnimalLayer>;
	using AnimalRationAssignmentLayerState = LayerState<AnimalRationAssignmentLayer>;
	using AnimalMedEventAssignmentLayerState = LayerState<AnimalMedEventAssignmentLayer>;

    explicit ZootechSession(Employee employee, ZootechRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
	void refreshRegAdmission();

	void refreshRegMovement();

	void refreshRegExit();

    void refreshGlobal();
    void selectEnclosure(EnclosureId enclosureId);
    void selectAnimal(AnimalId animalId);
	void openRationAssignment(AnimalId animalId);
	void openMedEventAssignment(AnimalId animalId);
	void assignRation(AnimalId animalId, RationId rationId);
    void assignMedEvent(AnimalId animalId, EmployeeId vetId, MedEventType type, const QDateTime& date);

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
	void animalRationAssignmentLayerChanged(AnimalRationAssignmentLayerState state);
	void animalMedEventAssignmentLayerChanged(AnimalMedEventAssignmentLayerState state);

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
    void reloadLoadedLayers();

    ZootechRepo* m_repo;

	//Loaders
	LayerLoader<RegAdmissionLayer,
		&RegAdmissionLayer::availableEnclosures,
		&RegAdmissionLayer::availableRations> m_admissionLoader;
	LayerLoader<RegMovementLayer,
		&RegMovementLayer::availableEnclosures,
		&RegMovementLayer::availableAnimals> m_movementLoader;
	LayerLoader<RegExitLayer, &RegExitLayer::availableAnimals> m_exitLoader;

    LayerLoader<GlobalLayer, &GlobalLayer::enclosures> m_globalLoader;
    LayerLoader<EnclosureLayer,
		&EnclosureLayer::enclosure,
		&EnclosureLayer::animals> m_enclosureLoader;
    LayerLoader<AnimalLayer,
		&AnimalLayer::animal,
		&AnimalLayer::ration,
		&AnimalLayer::history> m_animalLoader;

	LayerLoader<AnimalRationAssignmentLayer,
		&AnimalRationAssignmentLayer::animal,
		&AnimalRationAssignmentLayer::availableRations> m_rationAssignmentLoader;
	LayerLoader<AnimalMedEventAssignmentLayer,
		&AnimalMedEventAssignmentLayer::animal,
		&AnimalMedEventAssignmentLayer::availableVets> m_medEventAssignmentLoader;

	//For private slots
	//Global region
	REQUEST_GROUP(GlobalReq, m_globalReqs,
		Global,
		EnclosureHead,
		EnclosureAnimals,
		Animal,
		Ration,
		FeedingHistory
	)

	//Assignment regions
	REQUEST_GROUP(RationAssignmentReq, m_rationAssignmentReqs,
		Animal,
		AvailableRations,
		Assign
	)

	REQUEST_GROUP(MedEventAssignmentReq, m_medEventAssignmentReqs,
		Animal,
		AvailableVets,
		Assign
	)

	//Registration regions
	REQUEST_GROUP(AdmissionReq, m_admissionReqs,
		AvailableEnclosures,
		AvailableRations,
		Register
	)

	REQUEST_GROUP(MovementReq, m_movementReqs,
		AvailableEnclosures,
		AvailableAnimals,
		Register
	)

	REQUEST_GROUP(ExitReq, m_exitReqs,
		AvailableAnimals,
		Register
	)

	RequestSlot m_enclosureRegReq;
	RequestSlot m_rationRegReq;
};

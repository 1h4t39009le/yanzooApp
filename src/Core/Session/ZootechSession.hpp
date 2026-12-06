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
	struct AnimalMovementLayer {
		/* root */ Animal animal;
		/* root */ QList<Enclosure> availableEnclosures;
	};
	//Loaders
	using RegAdmissionLoader = LayerLoader<RegAdmissionLayer,
		&RegAdmissionLayer::availableEnclosures,
		&RegAdmissionLayer::availableRations>;
	using GlobalLoader = LayerLoader<GlobalLayer, &GlobalLayer::enclosures>;
	using EnclosureLoader = LayerLoader<EnclosureLayer,
		&EnclosureLayer::enclosure,
		&EnclosureLayer::animals>;
	using AnimalLoader = LayerLoader<AnimalLayer,
		&AnimalLayer::animal,
		&AnimalLayer::ration,
		&AnimalLayer::history>;
	using RationAssignmentLoader = LayerLoader<AnimalRationAssignmentLayer,
		&AnimalRationAssignmentLayer::animal,
		&AnimalRationAssignmentLayer::availableRations>;
	using MedEventAssignmentLoader = LayerLoader<AnimalMedEventAssignmentLayer,
		&AnimalMedEventAssignmentLayer::animal,
		&AnimalMedEventAssignmentLayer::availableVets>;
	using AnimalMovementLoader = LayerLoader<AnimalMovementLayer,
		&AnimalMovementLayer::animal,
		&AnimalMovementLayer::availableEnclosures>;

    explicit ZootechSession(Employee employee, ZootechRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
	void refreshRegAdmission();

    void refreshGlobal();
    void selectEnclosure(EnclosureId enclosureId);
    void selectAnimal(AnimalId animalId);
	void openRationAssignment(AnimalId animalId);
	void openMedEventAssignment(AnimalId animalId);
	void openMovementAssignment(AnimalId animalId);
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
	void regAdmissionLayerChanged(RegAdmissionLoader::State state);
    void globalLayerChanged(GlobalLoader::State state);
    void enclosureLayerChanged(EnclosureLoader::State state);
    void animalLayerChanged(AnimalLoader::State state);
	void animalRationAssignmentLayerChanged(RationAssignmentLoader::State state);
	void animalMedEventAssignmentLayerChanged(MedEventAssignmentLoader::State state);
	void animalMovementLayerChanged(AnimalMovementLoader::State state);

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
    void reloadActiveLayers();

    ZootechRepo* m_repo;

	RegAdmissionLoader m_admissionLoader;
	GlobalLoader m_globalLoader;
	EnclosureLoader m_enclosureLoader;
	AnimalLoader m_animalLoader;
	RationAssignmentLoader m_rationAssignmentLoader;
	MedEventAssignmentLoader m_medEventAssignmentLoader;
	AnimalMovementLoader m_movementLoader;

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
		Animal,
		AvailableEnclosures,
		Register
	)

	RequestSlot m_exitReq;
	RequestSlot m_enclosureRegReq;
	RequestSlot m_rationRegReq;
};

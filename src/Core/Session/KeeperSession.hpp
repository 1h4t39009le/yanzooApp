#pragma once
#include <QList>
#include <QString>
#include <optional>
#include <variant>
#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/Ration.hpp"
#include "LayerLoader.hpp"
#include "EmployeeSession.hpp"

class KeeperRepo;

class KeeperSession : public EmployeeSession {
    Q_OBJECT
public:
    struct GlobalLayer {
        QList<Enclosure> enclosures;
    };

    struct EnclosureLayer {
		Enclosure enclosure;
        QList<Animal> animals;
    };

    struct AnimalLayer {
        Animal animal;
        Ration ration;
    };

    using GlobalLayerState    = LayerState<GlobalLayer>;
    using EnclosureLayerState = LayerState<EnclosureLayer>;
    using AnimalLayerState    = LayerState<AnimalLayer>;

    explicit KeeperSession(Employee employee, KeeperRepo* repo, QObject* parent = nullptr);

public slots:
	// UI API
    void refreshGlobal();
    void selectEnclosure(EnclosureId enclosureId);
    void selectAnimal(AnimalId animalId);
    void registerFeeding(AnimalId animalId, const QString& notes = {});

signals:
	// UI API
    void globalLayerChanged(KeeperSession::GlobalLayerState state);
    void enclosureLayerChanged(KeeperSession::EnclosureLayerState state);
    void animalLayerChanged(KeeperSession::AnimalLayerState state);
    void feedingRegistered();

private slots:
	// Repo API
    void onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void onEnclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure);
    void onEnclosureAnimalsLoaded(RequestId reqId, EnclosureId, const QList<Animal>& animals);
    void onAnimalLoaded(RequestId reqId, std::optional<Animal> animal);
    void onRationLoaded(RequestId reqId, std::optional<Ration> ration);
    void onFeedingRegistered(RequestId reqId);
    void onRepoError(RequestId reqId, const QString& message);

private:
    void reloadLoadedLayers();

    KeeperRepo* m_repo;

    LayerLoader<GlobalLayer, &GlobalLayer::enclosures> m_globalLoader;
    LayerLoader<EnclosureLayer, &EnclosureLayer::enclosure, &EnclosureLayer::animals> m_enclosureLoader;
    LayerLoader<AnimalLayer, &AnimalLayer::animal, &AnimalLayer::ration> m_animalLoader;

	//For private slots
	REQUEST_GROUP(Req, m_reqs,
        Global,
        EnclosureHead,
        EnclosureAnimals,
        Animal,
        Ration,
        Feeding
    )
};

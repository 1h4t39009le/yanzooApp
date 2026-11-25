#pragma once
#include <QList>
#include <QString>
#include <optional>
#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/Ration.hpp"
#include "EmployeeSession.hpp"

class KeeperRepo;

class KeeperSession : public EmployeeSession {
    Q_OBJECT
public:
    struct GlobalLayer {
        QList<Enclosure> enclosures;
    };

    struct EnclosureLayer {
        EnclosureId enclosureId;
        QList<Animal> animals;
    };

    struct AnimalLayer {
        Animal animal;
        Ration ration;
    };

    explicit KeeperSession(Employee employee, KeeperRepo* repo, QObject* parent = nullptr);

    const GlobalLayer& globalLayer() const { return m_globalLayer; }
    const std::optional<EnclosureLayer>& enclosureLayer() const { return m_enclosureLayer; }
    const std::optional<AnimalLayer>& animalLayer() const { return m_animalLayer; }

public slots:
	// UI API
    void refreshGlobal();
    void selectEnclosure(EnclosureId enclosureId);
    void selectAnimal(AnimalId animalId);
    void registerFeeding(AnimalId animalId, const QString& notes = {});

signals:
	// UI API
    void globalLayerChanged(const KeeperSession::GlobalLayer& layer);
    void enclosureLayerChanged(const std::optional<KeeperSession::EnclosureLayer>& layer);
    void animalLayerChanged(const std::optional<KeeperSession::AnimalLayer>& layer);
    void feedingRegistered();

protected:
    void onSigningOut() override {
        m_reqs.resetAll();
    }

private slots:
	// Repo API
    void onAssignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void onAnimalsInEnclosureLoaded(RequestId reqId, EnclosureId enclosureId, const QList<Animal>& animals);
    void onAnimalLoaded(RequestId reqId, std::optional<Animal> animal);
    void onRationLoaded(RequestId reqId, std::optional<Ration> ration);
    void onFeedingRegistered(RequestId reqId);
    void onRepoError(RequestId reqId, const QString& message);

private:
    void resetGlobalLayer();
    void resetEnclosureLayer();
    void resetAnimalLayer();

    KeeperRepo* m_repo;

    GlobalLayer m_globalLayer;
    std::optional<EnclosureLayer> m_enclosureLayer;
    std::optional<AnimalLayer> m_animalLayer;

	//For private slots
	enum class Req {
        Global,
        Enclosure,
        Animal,
        Ration,
        Feeding,
        Count
    };
    RequestGroup<Req> m_reqs;
};

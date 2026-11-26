#pragma once
#include <QList>
#include <QString>
#include <optional>
#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/Ration.hpp"
#include "Repo.hpp"

class KeeperRepo : public Repo {
    Q_OBJECT
public:
    ~KeeperRepo() override = default;

public slots:
    virtual void requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId) = 0;
    virtual void requestEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
    virtual void requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
    virtual void requestAnimal(RequestId reqId, AnimalId animalId) = 0;
    virtual void requestRation(RequestId reqId, RationId rationId) = 0;
    virtual void registerFeeding(RequestId reqId, EmployeeId employeeId, AnimalId animalId, const QString& notes) = 0;

signals:
    void assignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void enclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure);
    void animalsInEnclosureLoaded(RequestId reqId, EnclosureId enclosureId, const QList<Animal>& animals);
    void animalLoaded(RequestId reqId, std::optional<Animal> animal);
    void rationLoaded(RequestId reqId, std::optional<Ration> ration);
    void feedingRegistered(RequestId reqId);

protected:
    explicit KeeperRepo(QObject* parent = nullptr) : Repo(parent) {}
};

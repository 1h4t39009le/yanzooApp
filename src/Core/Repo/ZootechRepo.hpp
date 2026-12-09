#pragma once

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QString>
#include <QStringList>
#include <optional>

#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Employee.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/FeedingHistory.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "Core/Entities/Ration.hpp"
#include "Repo.hpp"

class ZootechRepo : public Repo {
    Q_OBJECT
public:
    ~ZootechRepo() override = default;

    // Проверки, повторяющие CHECK-ограничения таблиц БД.
    void registerAdmissionWithChecks(RequestId reqId,
                                     EmployeeId employeeId,
                                     const QString& nickname,
                                     const QString& species,
                                     const QString& gender,
                                     const QDate& birthDate,
                                     EnclosureId enclosureId,
                                     RationId rationId)
    {
        if (nickname.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Nickname cannot be empty."));
            return;
        }
        if (species.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Species cannot be empty."));
            return;
        }

        const QString normalizedGender = gender.trimmed();
        if (normalizedGender != QStringLiteral("Самец") &&
            normalizedGender != QStringLiteral("Самка")) {
            emit errorOccurred(reqId, tr("Invalid gender."));
            return;
        }
        // admission_date в процедуре = GETDATE(), поэтому birth_date не может быть в будущем.
        if (birthDate > QDate::currentDate()) {
            emit errorOccurred(reqId, tr("Birth date cannot be in the future."));
            return;
        }

        registerAdmission(reqId, employeeId, nickname, species, gender,
                          birthDate, enclosureId, rationId);
    }

    void registerEnclosureWithChecks(RequestId reqId,
                                     const QString& name,
                                     const QString& type,
                                     int capacity)
    {
        if (name.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Enclosure name cannot be empty."));
            return;
        }

        const QString normalizedType = type.trimmed();
        if (normalizedType != QStringLiteral("Вольер") &&
            normalizedType != QStringLiteral("Аквариум")) {
            emit errorOccurred(reqId, tr("Invalid enclosure type."));
            return;
        }
        if (capacity <= 0) {
            emit errorOccurred(reqId, tr("Capacity must be greater than zero."));
            return;
        }

        registerEnclosure(reqId, name, type, capacity);
    }

    void registerRationWithChecks(RequestId reqId,
                                  const QString& name,
                                  const QString& frequency,
                                  const QList<RationIngredient>& ingredients)
    {
        if (name.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Ration name cannot be empty."));
            return;
        }
        if (frequency.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Ration frequency cannot be empty."));
            return;
        }

        const QStringList validUnits{QStringLiteral("кг"), QStringLiteral("г"),
                                     QStringLiteral("л"), QStringLiteral("мл"),
                                     QStringLiteral("шт")};
        for (const RationIngredient& item : ingredients) {
            if (item.name.trimmed().isEmpty()) {
                emit errorOccurred(reqId, tr("Ingredient name cannot be empty."));
                return;
            }
            if (item.amount <= 0) {
                emit errorOccurred(reqId, tr("Ingredient amount must be greater than zero."));
                return;
            }
            if (!validUnits.contains(item.unit.trimmed())) {
                emit errorOccurred(reqId, tr("Invalid ingredient unit."));
                return;
            }
        }

        registerRation(reqId, name, frequency, ingredients);
    }

public slots:
    virtual void requestAvailableEnclosures(RequestId reqId) = 0;
    virtual void requestAvailableRations(RequestId reqId) = 0;
	virtual void requestAvailableVets(RequestId reqId) = 0;
	
    virtual void requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId) = 0;
	
    virtual void requestEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
    virtual void requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
	
    virtual void requestAnimal(RequestId reqId, AnimalId animalId) = 0;
     virtual void requestRation(RequestId reqId, RationId rationId) = 0;
    virtual void requestFeedingHistory(RequestId reqId, AnimalId animalId) = 0;
    

    virtual void registerAdmission(RequestId reqId,
                                    EmployeeId employeeId,
                                    const QString& nickname,
                                    const QString& species,
                                    const QString& gender,
                                    const QDate& birthDate,
                                    EnclosureId enclosureId,
                                    RationId rationId) = 0;
    virtual void registerMovement(RequestId reqId,
                                   EmployeeId employeeId,
                                   AnimalId animalId,
                                   EnclosureId toEnclosureId) = 0;
    virtual void registerExit(RequestId reqId, AnimalId animalId) = 0;
    virtual void registerEnclosure(RequestId reqId,
                                    const QString& name,
                                    const QString& type,
                                    int capacity) = 0;
    virtual void registerRation(RequestId reqId,
                                 const QString& name,
                                 const QString& frequency,
                                 const QList<RationIngredient>& ingredients) = 0;
    virtual void updateAnimalRation(RequestId reqId, AnimalId animalId, RationId rationId) = 0;
    virtual void assignAnimalMedEvent(RequestId reqId,
                                       EmployeeId vetId,
                                       AnimalId animalId,
                                       MedEventType type,
                                       const QDateTime& date) = 0;

signals:
    void availableEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void availableRationsLoaded(RequestId reqId, const QList<Ration>& rations);
	void availableVetsLoaded(RequestId reqId, const QList<Employee>& vets);
	
    void assignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    
	void enclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure);
    void enclosureAnimalsLoaded(RequestId reqId, EnclosureId enclosureId, const QList<Animal>& animals);
    
	void animalLoaded(RequestId reqId, std::optional<Animal> animal);
    void rationLoaded(RequestId reqId, std::optional<Ration> ration);
    void feedingHistoryLoaded(RequestId reqId, const FeedingHistory& history);
    

    void admissionRegistered(RequestId reqId);
    void movementRegistered(RequestId reqId);
    void exitRegistered(RequestId reqId);
    void enclosureRegistered(RequestId reqId);
    void rationRegistered(RequestId reqId);
    void animalRationUpdated(RequestId reqId);
    void animalMedEventAssigned(RequestId reqId);

protected:
    explicit ZootechRepo(QObject* parent = nullptr) : Repo(parent) {}
};

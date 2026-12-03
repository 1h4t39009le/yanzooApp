#pragma once
#include <QList>
#include <QString>
#include <optional>
#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEvent.hpp"
#include "Core/Entities/MedHistory.hpp"
#include "Repo.hpp"

class VetRepo : public Repo {
    Q_OBJECT
public:
    ~VetRepo() override = default;

    void recordMedEventWithChecks(RequestId reqId, MedEventId medEventId, const QString& result)
    {
        if (result.trimmed().isEmpty()) {
            emit errorOccurred(reqId, tr("Medical event result cannot be empty."));
            return;
        }
        recordMedEvent(reqId, medEventId, result);
    }

public slots:
    virtual void requestAssignedMedEvents(RequestId reqId, EmployeeId employeeId) = 0;
    virtual void requestMedEvent(RequestId reqId, MedEventId medEventId) = 0;
    virtual void requestAnimal(RequestId reqId, AnimalId animalId) = 0;
    virtual void requestMedHistory(RequestId reqId, AnimalId animalId) = 0;
    virtual void recordMedEvent(RequestId reqId, MedEventId medEventId, const QString& result) = 0;

signals:
    void assignedMedEventsLoaded(RequestId reqId, const QList<MedEvent>& medEvents);
    void medEventLoaded(RequestId reqId, std::optional<MedEvent> medEvent);
    void animalLoaded(RequestId reqId, std::optional<Animal> animal);
    void medHistoryLoaded(RequestId reqId, std::optional<MedHistory> medHistory);
    void medEventRecorded(RequestId reqId);

protected:
    explicit VetRepo(QObject* parent = nullptr) : Repo(parent) {}
};

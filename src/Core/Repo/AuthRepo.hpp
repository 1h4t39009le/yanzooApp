#pragma once
#include <QString>
#include <optional>
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/EmployeeRole.hpp"
#include "Repo.hpp"

class AuthRepo : public Repo {
    Q_OBJECT
public:
    struct EmployeeInfo {
        EmployeeId id;
        EmployeeRole role;
    };

    ~AuthRepo() override = default;

public slots:
    virtual void searchEmployee(RequestId reqId, const QString& login) = 0;

signals:
    void searchFinished(RequestId reqId, std::optional<EmployeeInfo> info);

protected:
    explicit AuthRepo(QObject* parent = nullptr) : Repo(parent) {}
};

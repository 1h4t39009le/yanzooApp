#pragma once
#include <QObject>
#include <QString>
#include "Core/Entities/Ids.hpp"

class Repo : public QObject {
    Q_OBJECT
public:
    ~Repo() override = default;

signals:
    void errorOccurred(RequestId reqId, const QString& message);

protected:
    explicit Repo(QObject* parent = nullptr) : QObject(parent) {}
};

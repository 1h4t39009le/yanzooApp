#pragma once
#include <QString>
#include <optional>

enum class EmployeeRole {
    Keeper,
    Vet,
    Zootech,
    Manager
};

inline std::optional<EmployeeRole> parseEmployeeRole(const QString& roleStr)
{
    const QString normalized = roleStr.trimmed().toLower();
    if (normalized == u8"кипер") {
        return EmployeeRole::Keeper;
    }
    if (normalized == u8"ветеринарный врач") {
        return EmployeeRole::Vet;
    }
    if (normalized == u8"зоотехник") {
        return EmployeeRole::Zootech;
    }
    if (normalized == u8"заведующий зоологическим отделом") {
        return EmployeeRole::Manager;
    }
    return std::nullopt;
}
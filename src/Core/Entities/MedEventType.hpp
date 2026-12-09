#pragma once
#include <QString>
#include <optional>

enum class MedEventType{
	CheckUp,
	Vaccination,
	Treatment
};

inline std::optional<MedEventType> parseMedEventType(const QString& roleStr)
{
    const QString normalized = roleStr.trimmed().toLower();
    if (normalized == u8"осмотр") {
        return MedEventType::CheckUp;
    }
    if (normalized == u8"вакцинация") {
        return MedEventType::Vaccination;
    }
    if (normalized == u8"лечение") {
        return MedEventType::Treatment;
    }
    return std::nullopt;
}

#pragma once
#include <concepts>
#include <utility>

#include "Session.hpp"
template <auto MemberPtr, typename Loader, typename T, typename ReqSlot>
bool trySendToLoader(
	Session *session,
	Loader& loader,
	std::optional<T>& value,
	ReqSlot& req,
	RequestId reqId,		
	const QString& notFoundError)
{
	if (!req.accept(reqId)) {
		return false;
	}
	if (!value) {
		loader.cancel();
		emit session->errorOccurred(notFoundError);
	} else {
		loader.template set<MemberPtr>(std::move(*value));
	}
	return true;
}
template <auto MemberPtr, typename Loader, typename T, typename ReqSlot>
bool trySendToLoader(
	Loader& loader,
	T&& value,
	ReqSlot& req,
	RequestId reqId)
{
	if (!req.accept(reqId)) {
		return false;
	}
	loader.template set<MemberPtr>(std::forward<T>(value));
	return true;
}

// Для ответов-команд: принять reqId и выполнить действие только если он наш.
template <typename ReqSlot, typename Fn>
bool tryAccepted(ReqSlot& req, RequestId reqId, Fn&& onAccepted)
{
	if (!req.accept(reqId)) {
		return false;
	}
	std::forward<Fn>(onAccepted)();
	return true;
}

template <typename SlotEnum, typename... Targets>
	requires (sizeof...(Targets) > 0) && (std::same_as<SlotEnum, Targets> && ...)
bool isCommandError(const std::optional<SlotEnum>& accepted, Targets... targets)
{
	if (!accepted.has_value()) {
		return false;
	}
	return ((*accepted == targets) || ...);
}

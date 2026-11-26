#pragma once
#include <QString>
#include <optional>
#include "Core/Entities/Ids.hpp"
#include "Core/Repo/AuthRepo.hpp"
#include "Session.hpp"

class EmployeeSession;
class SessionFactory;

class AuthSession : public Session {
    Q_OBJECT
public:
    explicit AuthSession(AuthRepo* repo,
                         SessionFactory* sessionFactory,
                         QObject* parent = nullptr);

public slots:
    void signIn(const QString& login);

signals:
    void signedIn(EmployeeSession* session);

private slots:
    void onSearchFinished(RequestId reqId, std::optional<AuthRepo::EmployeeInfo> info);
    void onRepoError(RequestId reqId, const QString& message);

private:
    AuthRepo* m_repo;
    SessionFactory* m_sessionFactory;
    RequestSlot m_loginReq;
};

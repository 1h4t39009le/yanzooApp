#include "AuthSession.hpp"
#include <utility>
#include "Core/Entities/Employee.hpp"
#include "Core/Repo/AuthRepo.hpp"
#include "Core/Session/EmployeeSession.hpp"
#include "Core/Session/SessionFactory.hpp"

AuthSession::AuthSession(AuthRepo* repo,
                         SessionFactory* sessionFactory,
                         QObject* parent)
    : Session(parent)
    , m_repo(repo)
    , m_sessionFactory(sessionFactory)
{
    m_repo->setParent(this);

    connect(m_repo, &AuthRepo::searchFinished,
            this, &AuthSession::onSearchFinished);
    connect(m_repo, &Repo::errorOccurred,
            this, &AuthSession::onRepoError);
}

void AuthSession::signIn(const QString& login)
{
    if (m_loginReq.inFlight) {
        return;
    }

    const QString trimmed = login.trimmed();
    if (trimmed.isEmpty()) {
        emit errorOccurred(tr("Login cannot be empty."));
        return;
    }

    m_repo->searchEmployee(track(m_loginReq), trimmed);
}

void AuthSession::onSearchFinished(RequestId reqId, std::optional<AuthRepo::EmployeeInfo> info)
{
    if (!m_loginReq.accept(reqId)) {
        return;
    }

    if (!info.has_value()) {
        emit errorOccurred(tr("Employee not found."));
        return;
    }

    Employee employee(info->id, info->role);
    EmployeeSession* session = m_sessionFactory->createSession(std::move(employee), this);
    if (!session) {
        emit errorOccurred(tr("This role is not supported yet."));
        return;
    }

    emit signedIn(session);
}

void AuthSession::onRepoError(RequestId reqId, const QString& message)
{
    if (!m_loginReq.accept(reqId)) {
        return;
    }
	emit errorOccurred(message);
}

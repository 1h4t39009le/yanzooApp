#include "SqlSessionFactory.hpp"
#include "Core/Session/KeeperSession.hpp"
#include "Core/Session/VetSession.hpp"
#include "Core/Session/ZootechSession.hpp"
#include "Core/Sql/Repo/SqlKeeperRepo.hpp"
#include "Core/Sql/Repo/SqlVetRepo.hpp"
#include "Core/Sql/Repo/SqlZootechRepo.hpp"
#include <utility>

SqlSessionFactory::SqlSessionFactory(DbConnection* db)
	: m_db{std::move(db)}
{}

EmployeeSession* SqlSessionFactory::createSession(LocalEmployee employee, QObject* parent){
	switch(employee.role()){
		case EmployeeRole::Keeper: {
			auto *repo = new SqlKeeperRepo(m_db);
			return new KeeperSession(std::move(employee), repo, parent);
		}
		case EmployeeRole::Vet: {
			auto *repo = new SqlVetRepo(m_db);
			return new VetSession(std::move(employee), repo, parent);
		}
		case EmployeeRole::Zootech: {
			auto *repo = new SqlZootechRepo(m_db);
			return new ZootechSession(std::move(employee), repo, parent);
		}
		default:
			return nullptr;
	}
}

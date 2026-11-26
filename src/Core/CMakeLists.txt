add_subdirectory(v1)

add_library(coreV2Lib STATIC
    Session/AuthSession.cpp
    Session/AuthSession.hpp
    Session/EmployeeSession.hpp
    Session/KeeperSession.cpp
    Session/KeeperSession.hpp
    Session/LayerAssembler.hpp
    Session/Session.hpp
    Session/SessionFactory.hpp
    Sql/DbConnection.cpp
    Sql/DbConnection.hpp
    Sql/SqlSessionFactory.cpp
    Sql/SqlSessionFactory.hpp
    Sql/Repo/SqlAuthRepo.cpp
    Sql/Repo/SqlAuthRepo.hpp
    Sql/Repo/SqlHelpers.hpp
    Sql/Repo/SqlKeeperRepo.cpp
    Sql/Repo/SqlKeeperRepo.hpp
    Repo/AuthRepo.hpp
    Repo/KeeperRepo.hpp
    Repo/Repo.hpp
    Entities/Animal.hpp
    Entities/Employee.hpp
    Entities/EmployeeRole.hpp
    Entities/Enclosure.hpp
    Entities/Ids.hpp
    Entities/Ration.hpp
)

target_include_directories(coreV2Lib PUBLIC ${SRC_DIR})
target_link_libraries(coreV2Lib PUBLIC Qt6::Core Qt6::Sql)
# Страницы роли подключают друг друга короткими путями ("Pages/...").
target_include_directories(${LIBRARY_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/Keeper
	${CMAKE_CURRENT_SOURCE_DIR}/Vet
	${CMAKE_CURRENT_SOURCE_DIR}/Zootech
)

target_sources(${LIBRARY_NAME} PRIVATE
##Keeper
	#MainWidget
	Keeper/MainWidget.hpp
	Keeper/MainWidget.cpp
	Keeper/MainWidget.ui
	#KeeperData (UI-представление данных роли)
	Keeper/KeeperData.hpp
	#Pages/EnclosurePage
	Keeper/Pages/EnclosurePage.hpp
	Keeper/Pages/EnclosurePage.cpp
	Keeper/Pages/EnclosurePage.ui
	#Pages/AnimalsPage
	Keeper/Pages/AnimalsPage.hpp
	Keeper/Pages/AnimalsPage.cpp
	Keeper/Pages/AnimalsPage.ui
	#Pages/FeedingPage
	Keeper/Pages/FeedingPage.hpp
	Keeper/Pages/FeedingPage.cpp
	Keeper/Pages/FeedingPage.ui
	Keeper/Pages/RationRow.hpp
	Keeper/Pages/RationRow.cpp
	Keeper/Pages/RationRow.ui
##Vet
	#MainWidget
	Vet/MainWidget.hpp
	Vet/MainWidget.cpp
	Vet/VetMainWidget.ui
	#VetData (UI-представление данных роли)
	Vet/VetData.hpp
	#Pages/EventsPage
	Vet/Pages/EventsPage.hpp
	Vet/Pages/EventsPage.cpp
	Vet/Pages/EventsPage.ui
	#Pages/RegistrationPage
	Vet/Pages/RegistrationPage.hpp
	Vet/Pages/RegistrationPage.cpp
	Vet/Pages/RegistrationPage.ui
	#Pages/HistoryPage
	Vet/Pages/HistoryPage.hpp
	Vet/Pages/HistoryPage.cpp
	Vet/Pages/HistoryPage.ui
##Zootech
	#MainWidget (check widget)
	Zootech/MainWidget.hpp
	Zootech/MainWidget.cpp
	Zootech/ZootechMainWidget.ui
)

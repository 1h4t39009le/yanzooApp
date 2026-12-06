# Спека: роль Zootech

Только роль **Zootech**. Manager — отдельная роль, список действий пока не задан.

## Допущения — подтвердить перед стартом

1. Слой **№4 = `RationAssignmentLayer`** (дыра в нумерации объясняется назначением рациона).
2. Назначение рациона — комбобокс + кнопка **на `AnimalDetailPage`**, отдельной страницы нет.
3. `assignAnimalMedEvent` — на `MedEventPage`: животное приходит из карточки, выбираем тип + дату.
4. `getAssignedEnclosures` для зоотехника — своя вьюха по образцу `KeeperToEnclView`, а не та же самая (там жёстко `position = N'Кипер'`).

## 1. Область

| Половина | Страницы | Слои |
|---|---|---|
| Registration (5) | Admission, Movement, Exit, Enclosure, Ration | 1 `AdmissionRegistration`, 2 `MovementRegistration`, 3 `ExitRegistration`, 4 `RationAssignment` |
| View (5) | `EnclosuresPage`, `AnimalsPage`, `AnimalDetailPage`, `FeedingHistoryPage`, `MedEventPage` | 5 `Global`, 6 `Enclosure`, 7 `Animal`, 8 `MedEvent` |

Итого: **10 страниц, 7 слоёв, 13 методов репо**.

## 2. Сущности и данные UI

- New: `Core/Entities/FeedingHistory.hpp` — `FeedingEntry { id, animalId, employeeId, QDateTime date, QString notes }` + `FeedingHistory { QList<FeedingEntry> }` (по образцу `MedHistory.hpp`). Без неё журнал кормлений нечем вернуть.
- New: `UI/Roles/Zootech/ZootechData.hpp` — `*Info`-структуры для списков/карточек (как `KeeperData` / `VetData`), чтобы страницы не зависели от Core.
- Парсеры (`parseAnimal`, `parseEnclosure`, `parseRation`, `parseFeedingEntry`) — в безымянном `namespace` в `SqlZootechRepo.cpp` и в `ZootechMainWidget.cpp`.

## 3. `ZootechRepo : Repo`

Чтения:

```cpp
requestAnimals(reqId)
requestEnclosures(reqId)
requestRations(reqId)
requestAssignedEnclosures(reqId, EmployeeId)
requestAnimalsInEnclosure(reqId, EnclosureId)
requestAnimal(reqId, AnimalId)
requestFeedingHistory(reqId, AnimalId)
```

Записи:

```cpp
registerAdmission(reqId, EmployeeId, nickname, species, gender, birthDate, EnclosureId, RationId, admissionDate)
registerMovement(reqId, EmployeeId, AnimalId, fromEnclosure, toEnclosure, QDateTime)
registerExit(reqId, AnimalId, QDate)
registerEnclosure(reqId, name, type, capacity)
registerRation(reqId, name, frequency, QList<RationIngredient>)
updateAnimalRation(reqId, AnimalId, RationId)
assignAnimalMedEvent(reqId, EmployeeId, AnimalId, MedEventType, QDateTime)
```

Сигналы: `...Loaded(reqId, ...)` / `...Loaded(reqId, std::optional<...>)` и `...Registered(reqId)`.

Проверки полей форм **не делаем** — CHECK/триггеры БД уже есть; придёт общий fallback. `WithChecks`-обёртки добавим отдельно, если понадобятся понятные тексты.

## 4. `ZootechSession` — слои

| Слой | Части | Recipe |
|---|---|---|
| 1 AdmissionRegistration | `QList<Enclosure> availableEnclosures`, `QList<Ration> availableRations` | `requestAvailableEnclosures` + `requestAvailableRations` |
| 2 MovementRegistration | `QList<Animal> availableAnimals`, `QList<Enclosure> availableEnclosures` | `requestAvailableAnimals` + `requestAvailableEnclosures` |
| 3 ExitRegistration | `QList<Animal> availableAnimals` | `requestAvailableAnimals` |
| 4 RationAssignment | `Animal`, `QList<Ration> availableRations` | `requestAnimal` + `requestAvailableRations` |
| 5 Global | `QList<Enclosure>` | `requestAssignedEnclosures` |
| 6 Enclosure | `Enclosure`, `QList<Animal>` | `requestEnclosure`-аналог + `requestAnimalsInEnclosure` |
| 7 Animal | `Animal`, `Ration`, `FeedingHistory` | `requestAnimal` + `requestRation` + `requestFeedingHistory` |
| 8 MedEvent | `Animal` | `requestAnimal` |

**Правило после записи (урок с Vet):** не перезагружать слой, источник которого исчез. После `registerExit` не трогаем `AnimalLayer`; после `registerMovement` не дёргаем слой вольера — уходим назад и обновляем только `Global`/каталоги. После `updateAnimalRation` и `assignAnimalMedEvent` перезагрузка безопасна.

## 5. SQL

Новые процедуры в `06_Create_Procedures.sql`:

- `ZootechRegisterAdmission`
- `ZootechRegisterMovement`
- `ZootechRegisterExit`
- `ZootechRegisterEnclosure`
- `ZootechRegisterRation`
- `ZootechUpdateAnimalRation`
- `ZootechAssignAnimalMedEvent`

`ZootechRegisterRation` — один вызов с `@ingredients NVARCHAR(MAX)` (JSON) + `OPENJSON`, иначе C++-цикл в транзакции.

Вьюхи/правки:

- `UserEnclosureView` заменить `JOIN` на `LEFT JOIN` или сделать `ZootechEnclosureView` — иначе пустые вольеры не видны при поступлении.
- `UserAnimView` добавить `exit_date`, `admission_date`, `birth_date` и фильтр `exit_date IS NULL` для списков движения/выбытия (там уже `TODO`).
- Новая `ZootechToEnclView` по образцу `KeeperToEnclView` с `position = N'Зоотехник'`.
- `ZootechFeedingHistoryView` не нужна — читаем `Feeding` напрямую.

## 6. UI

`ZootechMainWidget.ui`: `topBar`, `backButton`, `menuPage` (кнопки «Регистрация» / «Просмотр») и `pageStack` со всеми 10 promoted-страницами. Секции в коде: `//Session`, `//Page children`, `//Ui elements`; `goPage()` / `goBack()` как в Keeper.

| Страница | Контролы |
|---|---|
| AdmissionRegistration | nickname / species / gender / birthDate / admissionDate, combo вольеров, combo рационов, Register |
| MovementRegistration | combo животных, from (read-only), combo to, дата, Register |
| ExitRegistration | combo животных, дата выбытия, Register |
| EnclosureRegistration | name, combo type, capacity, Register |
| RationRegistration | name, frequency, dynamic ingredient rows, Register |
| EnclosuresPage | список закреплённых вольеров → `GlobalLayer` → список животных |
| AnimalsPage | список животных в вольере → `AnimalLayer` |
| AnimalDetailPage | карточка, combo рационов + «Assign ration», «Feeding history», «Assign med event» |
| FeedingHistoryPage | список кормлений |
| MedEventPage | combo типа, дата, Assign |

## 7. Точки подключения

- `SqlSessionFactory.cpp`: `case EmployeeRole::Zootech` → `SqlZootechRepo` + `ZootechSession`.
- `MainPage::onSignedIn`: `qobject_cast<ZootechSession*>` → `new ZootechMainWidget`.
- CMake (явные списки!): `Core/Entities`, `Core/Repo`, `Core/Session`, `Core/Sql`, `UI/Roles`.
- `lupdate` для новых строк.

## 8. План на 2 вечера

**Вечер 1 — registration**

- 30 мин: допущения, `FeedingHistory.hpp`, `ZootechData.hpp`, CMake.
- 1.5 ч: `ZootechRepo` + `SqlZootechRepo` (каталоги + 5 записей + парсеры).
- 1.5 ч: `ZootechSession`, слои 1–4, сигналы.
- 2 ч: 5 страниц регистрации + `ZootechMainWidget`.
- 1 ч: SQL-процедуры registration, сборка, коммит.

**Вечер 2 — view + записи**

- 1 ч: 4 чтения + слои 5–8.
- 2.5 ч: 5 view-страниц + кнопки рациона/мероприятия.
- 1 ч: `ZootechUpdateAnimalRation`, `ZootechAssignAnimalMedEvent`, вьюхи.
- 1 ч: factory + MainPage + i18n + тест, коммит.

**Готово, когда:** вход под зоотехником открывает меню; все 10 страниц открываются; комбобоксы заполнены; 7 команд записи работают; одна ошибка на экран; тема/язык не сломаны; сборка `exit=0`.

## 9. Открытые вопросы

1. Слой №4 — действительно `RationAssignmentLayer`?
2. Назначение рациона на `AnimalDetailPage` или всё-таки отдельная страница?
3. Что именно делает `assignAnimalMedEvent`: только тип + дата или ещё что-то?
4. `getAssignedEnclosures` — своя вьюха для зоотехника или та же логика распределения, что у кипера?

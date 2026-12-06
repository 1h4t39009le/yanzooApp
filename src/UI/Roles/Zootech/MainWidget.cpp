#include "MainWidget.hpp"
#include "ui_ZootechMainWidget.h"

#include <QDate>
#include <QDateTime>

ZootechMainWidget::ZootechMainWidget(ZootechSession* session, QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ZootechMainWidget>())
    , m_session(session)
{
    ui->setupUi(this);

    connect(m_session, &ZootechSession::regAdmissionLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("RegAdmission"), state); });
    connect(m_session, &ZootechSession::regMovementLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("RegMovement"), state); });
    connect(m_session, &ZootechSession::regExitLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("RegExit"), state); });
    connect(m_session, &ZootechSession::globalLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("Global"), state); });
    connect(m_session, &ZootechSession::enclosureLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("Enclosure"), state); });
    connect(m_session, &ZootechSession::animalLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("Animal"), state); });
    connect(m_session, &ZootechSession::animalRationAssignmentLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("RationAssignment"), state); });
    connect(m_session, &ZootechSession::animalMedEventAssignmentLayerChanged,
            this, [this](auto state) { logLayer(QStringLiteral("MedEventAssignment"), state); });

    connect(m_session, &ZootechSession::admissionRegistered,
            this, [this] { log(QStringLiteral("admissionRegistered")); });
    connect(m_session, &ZootechSession::movementRegistered,
            this, [this] { log(QStringLiteral("movementRegistered")); });
    connect(m_session, &ZootechSession::exitRegistered,
            this, [this] { log(QStringLiteral("exitRegistered")); });
    connect(m_session, &ZootechSession::enclosureRegistered,
            this, [this] { log(QStringLiteral("enclosureRegistered")); });
    connect(m_session, &ZootechSession::rationRegistered,
            this, [this] { log(QStringLiteral("rationRegistered")); });
    connect(m_session, &ZootechSession::rationAssigned,
            this, [this] { log(QStringLiteral("rationAssigned")); });
    connect(m_session, &ZootechSession::medEventAssigned,
            this, [this] { log(QStringLiteral("medEventAssigned")); });
    connect(m_session, &ZootechSession::errorOccurred,
            this, [this](const QString& message) { log(QStringLiteral("ERROR: ") + message); });

    connect(ui->refreshAdmissionButton, &QPushButton::clicked,
            m_session, &ZootechSession::refreshRegAdmission);
    connect(ui->refreshMovementButton, &QPushButton::clicked,
            m_session, &ZootechSession::refreshRegMovement);
    connect(ui->refreshExitButton, &QPushButton::clicked,
            m_session, &ZootechSession::refreshRegExit);
    connect(ui->refreshGlobalButton, &QPushButton::clicked,
            m_session, &ZootechSession::refreshGlobal);

    connect(ui->selectEnclosureButton, &QPushButton::clicked,
            this, [this] { m_session->selectEnclosure(EnclosureId{1}); });
    connect(ui->selectAnimalButton, &QPushButton::clicked,
            this, [this] { m_session->selectAnimal(AnimalId{1}); });
    connect(ui->rationAssignmentButton, &QPushButton::clicked,
            this, [this] { m_session->openRationAssignment(AnimalId{1}); });
    connect(ui->medEventAssignmentButton, &QPushButton::clicked,
            this, [this] { m_session->openMedEventAssignment(AnimalId{1}); });

    connect(ui->registerAdmissionButton, &QPushButton::clicked, this, [this] {
        m_session->registerAdmission(QStringLiteral("Тест"), QStringLiteral("Лев"),
                                     QStringLiteral("Самец"), QDate::currentDate(),
                                     EnclosureId{1}, RationId{1}, QDate::currentDate());
    });
    connect(ui->registerMovementButton, &QPushButton::clicked, this, [this] {
        m_session->registerMovement(AnimalId{1}, EnclosureId{1}, EnclosureId{2},
                                    QDateTime::currentDateTime());
    });
    connect(ui->registerExitButton, &QPushButton::clicked, this, [this] {
        m_session->registerExit(AnimalId{2}, QDate::currentDate());
    });
    connect(ui->registerEnclosureButton, &QPushButton::clicked, this, [this] {
        m_session->registerEnclosure(QStringLiteral("Новый вольер"),
                                     QStringLiteral("Вольер"), 10);
    });
    connect(ui->registerRationButton, &QPushButton::clicked, this, [this] {
        m_session->registerRation(QStringLiteral("Новый рацион"),
                                  QStringLiteral("1 раз в день"),
                                  {{QStringLiteral("Сено"), 1, QStringLiteral("кг")}});
    });
    connect(ui->assignRationButton, &QPushButton::clicked, this, [this] {
        m_session->assignRation(AnimalId{1}, RationId{2});
    });
    connect(ui->assignMedEventButton, &QPushButton::clicked, this, [this] {
        m_session->assignMedEvent(AnimalId{1}, EmployeeId{3}, MedEventType::CheckUp,
                                  QDateTime::currentDateTime());
    });

    m_session->refreshGlobal();
}

ZootechMainWidget::~ZootechMainWidget() = default;

void ZootechMainWidget::log(const QString& text)
{
    ui->logEdit->appendPlainText(text);
}

void ZootechMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
